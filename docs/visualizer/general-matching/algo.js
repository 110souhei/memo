// docs/visualizer/general-matching/algo.js
Viz.define({
    inputHelp:
        '1 行目に「頂点数 辺数」、続けて無向辺「u v」を 1 行ずつ (0-indexed、自己ループは不可)。',
    presets: [
        {
            name: '基本の例',
            text: `8 9\n0 1\n1 2\n2 3\n3 4\n4 0\n0 5\n5 6\n6 7\n5 7`,
            pos: [
                [300, 220],
                [230, 100],
                [90, 140],
                [90, 300],
                [230, 340],
                [430, 220],
                [580, 110],
                [580, 330],
            ],
        },
        {
            name: '三角形が 2 つ',
            text: `6 7\n0 1\n0 2\n1 2\n2 3\n3 4\n3 5\n4 5`,
            pos: [
                [110, 110],
                [110, 330],
                [270, 220],
                [450, 220],
                [610, 110],
                [610, 330],
            ],
        },
        {
            name: '奇閉路だけ',
            text: `5 5\n0 1\n1 2\n2 3\n3 4\n4 0`,
        },
        {
            name: '二部グラフ',
            text: `6 5\n0 3\n0 4\n1 3\n2 4\n2 5`,
            pos: [
                [180, 80],
                [180, 220],
                [180, 360],
                [540, 80],
                [540, 220],
                [540, 360],
            ],
        },
    ],
    random() {
        return Viz.randomGraph({ n: 8, m: 11, simple: true });
    },
    parse(text) {
        return Viz.parseGraph(text, { maxN: 10, maxM: 16 });
    },
    run({ n, edges }, step) {
        const all = Array.from({ length: n }, (_, v) => v), adj = all.map(() => []);
        edges.forEach(({ u, v }) => {
            adj[u].push(v);
            adj[v].push(u);
        });
        const edge = (a, b) => edges.findIndex(e => e.u === a && e.v === b || e.u === b && e.v === a);
        const match = Array(n).fill(-1);
        let par, base, even, searching = false, size = 0, cur = [], now = [];
        const used = new Set();
        const clear = () => {
            par = Array(n).fill(-1);
            base = [...all];
            even = Array(n).fill(false);
            used.clear();
            cur = now = [];
        };
        const odd = v => par[v] >= 0 && !even[v];
        const views = () => [
            {
                type: 'graph', name: 'グラフ', directed: false,
                nodes: all.map(v => ({
                    state: [even[v] ? 'active' : odd(v) ? 'range' : '', cur.includes(v) ? 'cur' : ''].join(' ').trim(),
                    sub: all.some(w => w !== v && base[w] === base[v]) ? `花${base[v]}` : null,
                })),
                edges: edges.map(({ u, v }, i) => {
                    const first = edge(u, v) === i;
                    return { u, v, group: 0, state: [first && match[u] === v ? 'done' : used.has(i) ? 'use' : '', now.includes(i) ? 'now' : ''].join(' ').trim() };
                }),
            },
            {
                type: 'table', name: '頂点の状態', head: all,
                rows: [
                    { name: '相手', cells: match.map(m => m < 0 ? null : m) },
                    { name: '偶奇', cells: all.map(v => even[v] ? '偶' : odd(v) ? '奇' : null) },
                    { name: '花の根元', cells: all.map(v => searching ? base[v] : null) },
                ],
            },
            { type: 'list', name: 'マッチング', items: all.filter(v => match[v] > v).map(v => `${v}-${match[v]}`) },
        ];

        // 交互木で、a と b の花の根元どうしの、一番近い共通の先祖
        const lca = (a, b) => {
            const seen = new Set();
            for (;;) {
                a = base[a];
                seen.add(a);
                if (match[a] < 0) break;
                a = par[match[a]];
            }
            while (!seen.has(b = base[b])) b = par[match[b]];
            return b;
        };
        // v から花の根元 b まで、花の頂点に印を付けながら、逆向きの道を作る
        const markPath = (v, b, child, mark) => {
            while (base[v] !== b) {
                mark.add(base[v]).add(base[match[v]]);
                par[v] = child;
                child = match[v];
                v = par[match[v]];
            }
        };

        // 頂点 r から BFS をする。増加路が見つかれば入れ替えて true を返す
        const search = r => {
            const queue = [r];
            for (const v of queue) for (const u of adj[v]) {
                if (base[v] === base[u] || match[v] === u) continue;
                if (u === r || match[u] >= 0 && par[match[u]] >= 0) {
                    const b = lca(v, u), mark = new Set();
                    markPath(v, b, u, mark);
                    markPath(u, b, v, mark);
                    for (const i of all) {
                        if (!mark.has(base[i])) continue;
                        base[i] = b;
                        if (!even[i]) queue.push(i);
                        even[i] = true;
                    }
                    used.add(edge(v, u));
                    cur = [v, u];
                    now = [edge(v, u)];
                    step(['flower'], `辺 ${v}-${u} は偶どうし。花 ${all.filter(i => base[i] === b).join(', ')} を根元 ${b} に縮める。`, views());
                } else if (par[u] < 0) {
                    par[u] = v;
                    used.add(edge(v, u));
                    cur = [v, u];
                    if (match[u] < 0) {
                        const path = [u];
                        for (let w = u; par[w] !== r;) {
                            w = match[par[w]];
                            path.push(match[w], w);
                        }
                        path.push(r);
                        path.reverse();
                        for (let i = 0; i < path.length; i += 2) {
                            match[path[i]] = path[i + 1];
                            match[path[i + 1]] = path[i];
                        }
                        size++;
                        now = path.slice(1).map((w, i) => edge(path[i], w));
                        step(['augment'], `辺 ${v}-${u}: ${u} は相手がいない。増加路 ${path.join(' → ')} の辺を入れ替えて、マッチングは ${size} 本。`, views());
                        return true;
                    }
                    even[match[u]] = true;
                    queue.push(match[u]);
                    now = [edge(v, u)];
                    step(['grow'], `辺 ${v}-${u}: ${u} を奇、相手の ${match[u]} を偶にする。`, views());
                }
            }
            return false;
        };

        for (const r of all) {
            if (match[r] >= 0) continue;
            clear();
            searching = true;
            even[r] = true;
            cur = [r];
            step(['root'], `頂点 ${r} は相手がいない。ここから BFS を始める。`, views());
            if (!search(r)) {
                cur = [r];
                now = [];
                step(['fail'], `頂点 ${r} から始まる増加路はない。`, views());
            }
        }
        clear();
        searching = false;
        step(['end'], `最大マッチングは ${size} 本。`, views());
        return { size, match };
    },
});
