Viz.define({
    inputHelp: '1 行目に「頂点数 辺数」、続けて辺「u v」を 1 行ずつ (0-indexed、無向)。',
    presets: [
        {
            name: '塗り分けられる',
            text: '8 9\n0 1\n0 3\n1 2\n2 3\n2 5\n3 4\n4 5\n5 6\n6 7',
        },
        {
            name: '奇閉路がある',
            text: '6 6\n0 1\n1 2\n2 3\n3 4\n4 0\n4 5',
        },
        {
            name: '2 つの部分',
            text: '8 7\n0 1\n1 2\n2 3\n3 0\n4 5\n5 6\n6 7',
        },
    ],
    random() {
        const n = 8;
        const m = Viz.rand(8, 9);
        return Viz.randomGraph({ n, m, weighted: false, simple: true });
    },
    parse(text) {
        return Viz.parseGraph(text, { maxN: 12, maxM: 24 });
    },
    run({ n, edges }, step) {
        const adj = Array.from({ length: n }, () => []);
        edges.forEach((e, id) => {
            adj[e.u].push({ to: e.v, id });
            adj[e.v].push({ to: e.u, id });
        });

        const color = Array(n).fill(null);          // 0 or 1, null = 未塗色
        const edgeState = Array(edges.length).fill(''); // '', 'use', 'alt'
        const Q = [];                                 // front queue
        const parentEdge = Array(n).fill(-1);          // edge by which vertex got colored
        let cur = -1;
        let nowEdge = -1;
        let bad = false;

        function views() {
            const graph = {
                type: 'graph',
                name: 'グラフ',
                directed: false,
                nodes: [],
                edges: edges.map((e, i) => ({
                    u: e.u,
                    v: e.v,
                    state: edgeState[i] + (i === nowEdge ? ' now' : ''),
                })),
            };
            for (let v = 0; v < n; ++v) {
                const node = { label: `${v}` };
                if (color[v] !== null) {
                    node.state = 'done';
                    node.group = color[v];
                }
                if (v === cur) {
                    node.state = (node.state ? node.state : '') + ' cur';
                }
                graph.nodes.push(node);
            }

            const table = {
                type: 'table',
                name: '色',
                head: Array.from({ length: n }, (_, i) => i),
                rows: [{ name: '色', cells: color }],
            };

            const queueView = {
                type: 'list',
                name: 'Q (左が先頭)',
                items: [...Q],
            };

            return [graph, table, queueView];
        }

        // 初期状態
        step([], 'どの頂点にも色がない。', views());

        for (let s = 0; s < n; ++s) {
            if (color[s] !== null) continue;

            // 新しい成分の開始
            color[s] = 0;
            Q.push(s);
            step(['each'], `頂点 ${s} を色 0 で塗り、Q に入れる。`, views());

            while (Q.length > 0) {
                const v = Q.shift();
                cur = v;
                step(['pop'], `Q から ${v} を取り出す。色は ${color[v]}。`, views());
                for (const { to: u, id } of adj[v]) {
                    // Skip the edge that painted v
                    if (id === parentEdge[v]) continue;
                    nowEdge = id;
                    if (color[u] === null) {
                        color[u] = 1 - color[v];
                        Q.push(u);
                        parentEdge[u] = id;
                        edgeState[id] = 'use';
                        step(['edge', 'paint'], `隣の ${u} は色がないので、色 ${color[u]} で塗る。`, views());
                    } else if (color[u] !== color[v]) {
                        step(['edge', 'same'], `隣の ${u} は色 ${color[u]} で、${v} と違う。問題ない。`, views());
                    } else {
                        edgeState[id] = 'alt';
                        step(['edge', 'bad'], `隣の ${u} も色 ${color[u]} で、${v} と同じ。二部グラフではない。`, views());
                        bad = true;
                        break;
                    }
                }
                if (bad) break;
                nowEdge = -1;
                cur = -1;
            }

            if (bad) break;
        }

        // 終了ステップ
        cur = -1;
        nowEdge = -1;
        if (!bad) {
            step(['end'], '全部の頂点を塗れた。二部グラフである。', views());
        }

        return bad ? null : color;
    },
});
