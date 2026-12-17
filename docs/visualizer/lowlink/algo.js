Viz.define({
    inputHelp: '1 行目に「頂点数 辺数」、続けて辺「u v」を 1 行ずつ (0-indexed、辺の重複は可)。',
    presets: [
        {
            name: '基本の例',
            text: '8 9\n0 1\n1 2\n2 0\n2 3\n3 4\n4 5\n5 3\n4 6\n6 7',
            pos: [[80,120],[80,320],[220,220],[360,220],[480,120],[480,330],[600,120],[650,300]],
        },
        {
            name: '木',
            text: '7 6\n0 1\n0 2\n1 3\n1 4\n2 5\n5 6',
            pos: [[130,120],[320,140],[320,320],[450,260],[520,260],[500,480],[710,480]],
        },
        {
            name: '橋がない',
            text: '6 8\n0 1\n1 2\n2 3\n3 4\n4 5\n5 0\n1 4\n2 5',
            pos: [[90,120],[280,140],[460,140],[650,140],[760,260],[760,440]],
        },
    ],
    random() {
        const n = Viz.rand(7, 9);
        return Viz.randomGraph({ n, m: Viz.rand(n + 2, n + 5), connected: true });
    },
    parse(text) {
        return Viz.parseGraph(text, { maxN: 14, maxM: 30, weighted: false, loops: false });
    },
    run({ n, edges }, step) {
        const adj = Array.from({ length: n }, () => []);
        edges.forEach((e, id) => {
            adj[e.u].push({ to: e.v, id });
            adj[e.v].push({ to: e.u, id });
        });

        const ord = Array(n).fill(null);
        const low = Array(n).fill(null);
        const isArt = Array(n).fill(false);
        const rootChild = Array(n).fill(0);
        const bridges = [];
        const edgeState = Array(edges.length).fill('');
        let cur = -1;
        let nowEdge = -1;
        let time = 0;

        function enter(v) {
            ord[v] = low[v] = time++;
            cur = v;
        }

        function dfs(v, parentEdge) {
            for (const { to: u, id } of adj[v]) {
                if (id === parentEdge) continue;
                if (edgeState[id] !== '') continue;
                nowEdge = id;
                cur = v;
                if (ord[u] === null) {
                    // tree edge
                    edgeState[id] = 'use';
                    rootChild[v]++; // for root
                    enter(u);
                    step(['tree', 'enter'],
                        `辺 ${v} - ${u}: ${u} は未訪問なので進む。ord = low = ${ord[u]}。`,
                        views()
                    );
                    dfs(u, id);
                    const oldLow = low[v];
                    low[v] = Math.min(oldLow, low[u]);
                    cur = v;
                    step(['back'],
                        `${u} から ${v} に戻る。low[${v}] = min(${oldLow}, low[${u}] = ${low[u]}) = ${low[v]}。`,
                        views()
                    );
                    // bridge
                    if (low[u] > ord[v]) {
                        edgeState[id] = 'done';
                        bridges.push(id);
                        step(['bridge'],
                            `low[${u}] = ${low[u]} > ord[${v}] = ${ord[v]} なので、辺 ${v} - ${u} は橋。`,
                            views()
                        );
                    }
                    // articulation (non-root)
                    if (parentEdge !== -1 && low[u] >= ord[v]) {
                        if (!isArt[v]) {
                            isArt[v] = true;
                            step(['art'],
                                `low[${u}] = ${low[u]} ≧ ord[${v}] = ${ord[v]} なので、${v} は関節点。`,
                                views()
                            );
                        }
                    }
                } else if (ord[u] < ord[v]) {
                    // back edge
                    const old = low[v];
                    edgeState[id] = 'alt';
                    low[v] = Math.min(old, ord[u]);
                    step(['low'],
                        `辺 ${v} - ${u}: ${u} は訪問済み。low[${v}] = min(${old}, ord[${u}] = ${ord[u]}) = ${low[v]}。`,
                        views()
                    );
                } else {
                    // edge already processed, skip silently
                }
            }
            nowEdge = -1;
            cur = v;
        }

        function views() {
            const nodes = [];
            for (let i = 0; i < n; i++) {
                let sub = ord[i] !== null ? `${ord[i]}/${low[i]}` : '';
                let state = '';
                if (isArt[i]) state = 'done';
                else if (ord[i] !== null) state = 'active';
                if (i === cur) state += ' cur';
                nodes.push({ label: i, sub, state: state.trim(), group: 0 });
            }
            const graph = {
                type: 'graph',
                name: 'グラフ',
                directed: false,
                nodes,
                edges: edges.map((e, i) => ({
                    u: e.u,
                    v: e.v,
                    state: edgeState[i] + (i === nowEdge ? ' now' : ''),
                })),
            };
            const table = {
                type: 'table',
                name: '配列',
                head: Array.from({ length: n }, (_, v) => v),
                rows: [
                    { name: 'ord', cells: ord },
                    { name: 'low', cells: low },
                ],
            };
            const bridgeItems = bridges.map(id => ({
                v: `${edges[id].u}-${edges[id].v}`,
                state: 'done',
                group: 0,
            }));
            const bridgeView = { type: 'list', name: '橋', items: bridgeItems, vertical: true };
            const artItems = [];
            isArt.forEach((b, i) => { if (b) artItems.push({ v: i, state: 'done', group: 0 }); });
            const artView = { type: 'list', name: '関節点', items: artItems, vertical: true };
            return [graph, table, bridgeView, artView];
        }

        step([], '全頂点が未訪問。', views());

        for (let s = 0; s < n; s++) {
            if (ord[s] !== null) continue;
            enter(s);
            step(['root', 'enter'],
                `頂点 ${s} から DFS を始める。ord = low = ${ord[s]}。`,
                views()
            );
            dfs(s, -1);
            // root articulation check
            if (rootChild[s] >= 2 && !isArt[s]) {
                isArt[s] = true;
                step(['rootart'],
                    `根 ${s} の子は ${rootChild[s]} 個あるので、${s} は関節点。`,
                    views()
                );
            }
        }

        const articulation = [];
        isArt.forEach((b, i) => { if (b) articulation.push(i); });

        cur = -1; // no current node in final view
        step([],
            `橋は ${bridges.length} 本、関節点は ${articulation.length} 個。`,
            views()
        );
        return { bridges: bridges.slice().sort((a, b) => a - b), articulation: articulation.sort((a, b) => a - b) };
    },
});
