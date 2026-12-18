Viz.define({
    inputHelp: '1 行目に「頂点数 辺数」、続けて無向辺「u v」を 1 行ずつ (0-indexed、9 頂点、16 辺まで、多重辺も可)。',
    presets: [
        { name: '基本の例', text: '8 13\n0 1\n0 2\n0 3\n1 2\n1 3\n2 3\n3 4\n2 5\n4 5\n4 6\n5 6\n4 7\n5 7', pos: [[60, 250], [200, 80], [200, 350], [330, 250], [470, 130], [470, 320], [640, 375], [640, 60]] },
        { name: '閉路', text: '5 5\n0 1\n1 2\n2 3\n3 4\n4 0' },
        { name: '橋がある', text: '6 8\n0 1\n0 1\n0 1\n1 2\n2 3\n3 4\n4 2\n4 5', pos: [[80, 220], [220, 220], [360, 220], [500, 90], [500, 330], [640, 330]] },
    ],
    random() {
        return Viz.randomGraph({ n: 7, m: 12, connected: true, simple: true });
    },
    parse(text) {
        return Viz.parseGraph(text, { maxN: 9, maxM: 16 });
    },
    run({ n, edges }, step) {
        const ids = Array.from({ length: n }, (_, v) => v);
        const up = Array(n).fill(-1), seen = Array(n).fill(false);      // up[v]: 親へ向かう木の辺
        const kind = edges.map(() => ''), marks = edges.map(() => ''), back = [];
        const other = (i, v) => edges[i].u === v ? edges[i].v : edges[i].u;
        const dfs = v => {
            seen[v] = true;
            edges.forEach((e, i) => {
                if (kind[i] || (e.u !== v && e.v !== v)) return;
                const w = other(i, v);
                if (seen[w]) {
                    kind[i] = 'alt';
                    back.push({ i, from: v, to: w });
                } else {
                    kind[i] = 'use';
                    up[w] = i;
                    dfs(w);
                }
            });
        };
        for (const v of ids) if (!seen[v]) dfs(v);

        // removed の辺を除いたグラフで、v から行ける頂点
        const reach = (v, removed) => {
            const set = new Set([v]);
            for (const x of set) edges.forEach((e, i) => {
                if (!removed.includes(i) && (e.u === x || e.v === x)) set.add(other(i, x));
            });
            return set;
        };
        let comp = ids.map(v => Math.min(...reach(v, []))), changed = [], now = [], colored = false;
        const log = [];
        const views = () => {
            const reps = [...new Set(comp)].sort((a, b) => a - b);
            return [
                {
                    type: 'graph', name: 'グラフ', directed: false,
                    nodes: comp.map(c => colored ? { state: 'done', group: reps.indexOf(c) } : { state: '' }),
                    edges: edges.map(({ u, v }, i) => ({ u, v, label: marks[i] || null, state: `${kind[i]}${now.includes(i) ? ' now' : ''}` })),
                },
                { type: 'table', name: '成分の代表', head: ids.map(v => `${v}`), rows: [{ name: '代表', cells: comp.map((c, v) => ({ v: c, state: changed.includes(v) ? 'active' : '' })) }] },
                { type: 'list', name: '一緒に消した辺', vertical: true, items: log.map((s, k) => ({ v: s, state: now.length && k === log.length - 1 ? 'active' : '' })) },
            ];
        };
        const name = i => `${edges[i].u}-${edges[i].v}`;

        back.forEach(({ i }, k) => { marks[i] = String.fromCharCode(97 + k); });
        step(['dfs'], `DFS 木を作る。木にない辺${back.length ? ` ${back.length} 本に、違う印を付ける。` : 'はない。'}`, views());
        back.forEach(({ i, from, to }) => {
            const path = [];
            for (let v = from; v !== to; v = other(up[v], v)) path.push(up[v]);
            for (const e of path) marks[e] += marks[i];
            now = [i, ...path];
            step(['cover'], `印 ${marks[i]} (辺 ${name(i)}): 木の道にある ${path.length} 本の辺に付ける。`, views());
        });

        // 辺の組を消して、離れる頂点を分ける
        const split = removed => {
            const old = comp, r = ids.map(v => reach(v, removed));
            comp = ids.map(v => ids.find(w => old[w] === old[v] && r[v].has(w)));
            changed = ids.filter(v => comp[v] !== old[v]);
            now = removed;
            colored = true;
        };
        marks.forEach((m, i) => {
            if (m) return;
            split([i]);
            log.push(`橋: ${name(i)}`);
            step(['bridge'], `辺 ${name(i)} には印がないので橋。消して、離れる頂点を分ける。`, views());
        });
        for (const m of new Set(marks)) {
            const set = edges.map((_, i) => i).filter(i => marks[i] === m);
            if (!m || set.length < 2) continue;
            split(set);
            log.push(`${m}: ${set.map(name).join(', ')}`);
            step(['pair'], `印が ${m} の辺は ${set.map(name).join(', ')}。全部消して、離れる頂点を分ける。`, views());
        }
        now = [];
        changed = [];
        colored = true;
        const groups = [...new Set(comp)].sort((a, b) => a - b).map(c => `{${ids.filter(v => comp[v] === c).join(', ')}}`);
        step(['end'], `三重辺連結成分は ${groups.length} 個: ${groups.join(' ')}。`, views());
        return comp;
    },
});
