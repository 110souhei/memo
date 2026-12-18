Viz.define({
    inputHelp: '1 行目に「頂点数 辺数 s t K」、続けて有向辺「u v 重み」を 1 行ずつ (0-indexed、7 頂点、12 辺、K は 8 まで)。',
    presets: [
        { name: '基本の例', text: '5 8 0 4 6\n0 1 2\n0 2 5\n1 2 1\n1 3 4\n2 3 2\n2 4 6\n3 4 1\n3 1 3', pos: [[80, 220], [250, 90], [250, 350], [470, 90], [620, 300]] },
        { name: '閉路を回る', text: '3 3 0 2 5\n0 1 1\n1 2 2\n1 0 1', pos: [[120, 220], [360, 220], [600, 220]] },
        { name: '足りない', text: '4 4 0 3 5\n0 1 2\n0 2 3\n1 3 4\n2 3 1', pos: [[90, 220], [340, 90], [340, 350], [600, 220]] },
    ],
    random() {
        const lines = Viz.randomGraph({ n: 6, m: 10, weighted: true, minW: 1, maxW: 7 }).split('\n');
        return [`6 ${lines.length - 1} 0 5 6`, ...lines.slice(1)].join('\n');
    },
    parse(text) {
        const lines = text.split('\n').map(l => l.trim()).filter(l => l).map(l => l.split(/\s+/).map(x => /^\d+$/.test(x) ? +x : NaN));
        const [n, m, s, t, k] = lines[0] || [];
        if (!lines[0] || lines[0].length !== 5 || !(n >= 2 && n <= 7 && m >= 1 && m <= 12 && k >= 1 && k <= 8)) {
            Viz.fail('1 行目に「N M s t K」を書いてください (N は 2〜7、M は 1〜12、K は 1〜8)');
        }
        if (!(s < n && t < n)) Viz.fail(`s と t は 0〜${n - 1} にしてください`);
        const rest = lines.slice(1);
        if (rest.length !== m || rest.some(l => l.length !== 3)) Viz.fail(`辺は「u v 重み」の形で ${m} 行書いてください`);
        if (!rest.every(([u, v, w]) => u < n && v < n && u !== v && w >= 1 && w <= 9)) Viz.fail(`頂点は 0〜${n - 1}、自己ループはなし、重みは 1〜9 にしてください`);
        return { n, s, t, k, edges: rest.map(([u, v, w]) => ({ u, v, w })) };
    },
    run({ n, s, t, k, edges }, step) {
        // t への最短距離 (辺を逆にたどる Bellman–Ford) と最短路木
        const d = Array(n).fill(Infinity);
        d[t] = 0;
        for (let i = 0; i < n; i++) for (const { u, v, w } of edges) d[u] = Math.min(d[u], w + d[v]);
        const next = d.map((x, u) => u === t || x === Infinity ? -1 : edges.findIndex(e => e.u === u && e.w + d[e.v] === x));
        const delta = edges.map((e, i) => d[e.v] === Infinity || next[e.u] === i ? null : e.w + d[e.v] - d[e.u]);

        const name = i => `${edges[i].u}→${edges[i].v}`;
        const queue = [], found = [];
        let showDelta = false, fresh = [], walk = null;
        // 加えた辺の列を、頂点の列に戻す
        const restore = side => {
            const nodes = [s], tree = [];
            const go = goal => {
                while (nodes[nodes.length - 1] !== goal) {
                    const e = next[nodes[nodes.length - 1]];
                    tree.push(e);
                    nodes.push(edges[e].v);
                }
            };
            for (const e of side) {
                go(edges[e].u);
                nodes.push(edges[e].v);
            }
            go(t);
            return { nodes, tree, side };
        };
        const edgeState = i => {
            if (walk && walk.side.includes(i)) return 'alt now';
            if (next[edges[i].u] !== i) return '';
            return walk && walk.tree.includes(i) ? 'use now' : 'use';
        };
        const views = () => [
            {
                type: 'graph', name: 'グラフ', directed: true,
                nodes: d.map((x, v) => ({ sub: x === Infinity ? '∞' : `d${x}`, state: walk && walk.nodes.includes(v) ? 'active' : '' })),
                edges: edges.map(({ u, v, w }, i) => ({ u, v, label: `${w}`, state: edgeState(i) })),
            },
            {
                type: 'table', name: '木にない辺', head: edges.map((_, i) => name(i)),
                rows: [{ name: 'δ', cells: delta.map(x => showDelta ? x : null) }],
            },
            {
                type: 'list', name: 'キュー (長さ: 加えた辺)', vertical: true,
                items: queue.slice(0, 8).map(c => ({ v: `${c.len}: ${c.side.map(name).join(', ') || '最短路'}`, state: fresh.includes(c) ? 'active' : '' })),
            },
            { type: 'list', name: '短い順の長さ', items: [...found] },
        ];
        const push = c => {
            let i = queue.length;
            while (i && queue[i - 1].len > c.len) i--;
            queue.splice(i, 0, c);
            fresh.push(c);
        };

        if (d[s] === Infinity) {
            step(['dist'], `${s} から ${t} へは行けないので、歩道はない。`, views());
        } else {
            step(['dist'], `各頂点から ${t} への最短距離を求める。${s} からは ${d[s]}。`, views());
            showDelta = true;
            const first = delta.findIndex(x => x !== null), { u, v, w } = edges[Math.max(first, 0)];
            step(['delta'], first < 0 ? '木にない辺で、使えるものはない。' : `木にない辺を通ったときの遠回りの量 δ を求める。${name(first)} なら ${w} + ${d[v]} − ${d[u]} = ${delta[first]}。`, views());
            push({ len: d[s], side: [], last: s });
            step(['push0'], `最短路を長さ ${d[s]} でキューに入れる。`, views());
        }
        while (queue.length && found.length < k) {
            const c = queue.shift();
            fresh = [];
            found.push(c.len);
            walk = restore(c.side);
            step(['pop'], `${found.length} 番目に短い歩道は長さ ${c.len}: ${walk.nodes.join(' → ')}。`, views());
            if (found.length === k) break;
            for (let v = c.last; v !== -1; v = v === t ? -1 : edges[next[v]].v) {
                edges.forEach((e, i) => {
                    if (e.u === v && delta[i] !== null) push({ len: c.len + delta[i], side: [...c.side, i], last: e.v });
                });
            }
            step(['push'], fresh.length ? `木にない辺を 1 本加えた列を ${fresh.length} 個、キューに入れる。` : '加えられる、木にない辺はない。', views());
        }
        walk = null;
        fresh = [];
        step(['end'], found.length === k ? `K = ${k} 個見つかった。` : `キューが空になった。歩道は全部で ${found.length} 個。`, views());
        return found;
    },
});
