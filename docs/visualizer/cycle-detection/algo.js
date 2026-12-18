Viz.define({
    inputHelp: '1 行目に「頂点数 辺数」、続けて辺「u v」を 1 行ずつ (0-indexed、有向)。',
    presets: [
        {
            name: '閉路がある',
            text: '8 9\n0 1\n1 2\n2 3\n1 4\n4 3\n4 5\n5 6\n6 4\n6 7',
        },
        {
            name: '閉路がない',
            text: '7 8\n0 1\n0 2\n1 3\n2 3\n3 4\n2 5\n5 4\n5 6',
        },
        {
            name: '別の部分にある',
            text: '7 7\n0 1\n1 2\n0 2\n3 4\n4 5\n5 3\n2 6',
        },
    ],
    random() {
        const n = Viz.rand(7, 12);
        const m = Viz.rand(n + 1, Math.min(n + 10, 24));
        return Viz.randomGraph({ n, m, loops: true });
    },
    parse(text) {
        return Viz.parseGraph(text, { maxN: 12, maxM: 24, loops: true });
    },
    run({ n, edges }, step) {
        const adj = Array.from({ length: n }, () => []);
        edges.forEach((e, id) => adj[e.u].push({ to: e.v, id }));

        const state = Array(n).fill(0); // 0 unvisited, 1 active, 2 finished
        const cycleEdges = { list: null };
        const isCycleVertex = Array(n).fill(false);
        const edgeState = Array(edges.length).fill('');
        const stackVertices = [];
        const stackEdges = [];

        let cur = -1;
        let nowEdge = -1;

        function views() {
            const nodes = [];
            for (let v = 0; v < n; v++) {
                let st = '';
                if (isCycleVertex[v]) st += 'done';
                else if (state[v] === 1) st += 'active';
                else if (state[v] === 2) st += 'off';
                if (v === cur && !isCycleVertex[v]) st += ' cur';
                nodes.push({ label: v, state: st });
            }
            const edgesView = edges.map((e, i) => ({
                u: e.u,
                v: e.v,
                state: edgeState[i] + (i === nowEdge ? ' now' : ''),
            }));
            return [
                {
                    type: 'graph',
                    name: 'グラフ',
                    directed: true,
                    nodes,
                    edges: edgesView,
                },
                {
                    type: 'list',
                    name: '道 (右が今)',
                    items: stackVertices.map(v => ({ v })),
                    vertical: true,
                },
            ];
        }

        step([], '全部の頂点が未訪問。', views());

        function dfs(v, pEdge) {
            for (const { to: u, id } of adj[v]) {
                if (cycleEdges.list !== null) return;
                nowEdge = id;
                if (state[u] === 0) {
                    edgeState[id] = 'use';
                    // push before recursion
                    state[u] = 1;
                    cur = u;
                    stackVertices.push(u);
                    stackEdges.push(id);
                    step(['edge', 'go'], `辺 ${v} → ${u}: ${u} は未訪問なので進む。`, views());
                    dfs(u, id);
                    if (cycleEdges.list !== null) return;
                } else if (state[u] === 1) {
                    const idxU = stackVertices.indexOf(u);
                    const cycleIdx = stackEdges.slice(idxU, stackVertices.length - 1).concat([id]);
                    const cycleVerts = stackVertices.slice(idxU);
                    cycleVerts.push(u);
                    cycleIdx.forEach(eid => (edgeState[eid] = 'done'));
                    cycleEdges.list = cycleIdx;
                    for (const vv of cycleVerts) isCycleVertex[vv] = true;
                    step(['edge', 'found'], `辺 ${v} → ${u}: ${u} は道の上にある。閉路 ${cycleVerts.join(' → ')} が見つかった。`, views());
                    return;
                } else {
                    edgeState[id] = 'skip';
                    step(['edge', 'skip'], `辺 ${v} → ${u}: ${u} は調べ終わりなので無視する。`, views());
                }
            }
            nowEdge = -1;
            state[v] = 2;
            stackVertices.pop();
            if (pEdge >= 0) stackEdges.pop();
            step(['leave'], `${v} から出る辺を全部見た。調べ終わりにする。`, views());
        }

        for (let s = 0; s < n; s++) {
            if (state[s] !== 0) continue;
            state[s] = 1;
            cur = s;
            stackVertices.push(s);
            step(['each', 'enter'], `頂点 ${s} から DFS を始める。`, views());
            dfs(s, -1);
            if (cycleEdges.list !== null) break;
        }

        cur = -1;
        nowEdge = -1;
        stackVertices.length = 0;
        stackEdges.length = 0;

        if (cycleEdges.list === null) {
            step(['end'], '全部の頂点を調べた。閉路はない。', views());
            return null;
        } else {
            step([], '閉路が見つかったので終了。', views());
            return cycleEdges.list;
        }
    },
});
