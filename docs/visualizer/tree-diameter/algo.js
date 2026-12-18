Viz.define({
    inputHelp: '1 行目に「頂点数 辺数」、続けて辺「u v コスト」を 1 行ずつ (0-indexed)。木だけを受け付ける。',
    presets: [
        {
            name: '基本の例',
            text: '9 8\n0 1 2\n0 2 3\n1 3 4\n1 4 1\n4 5 6\n2 6 2\n6 7 3\n2 8 7',
        },
        {
            name: '一本道',
            text: '6 5\n0 1 3\n1 2 1\n2 3 4\n3 4 1\n4 5 5',
        },
        {
            name: '星形',
            text: '7 6\n0 1 4\n0 2 2\n0 3 7\n0 4 1\n0 5 5\n0 6 3',
        },
    ],
    random() {
        const n = Viz.rand(8, 9);
        return Viz.randomGraph({ n, m: n - 1, weighted: true, minW: 1, maxW: 30, connected: true, simple: true, loops: false });
    },
    parse(text) {
        const { n, edges } = Viz.parseGraph(text, { maxN: 12, maxM: 11, weighted: true, minW: 1, maxW: 30, loops: false });
        if (edges.length !== n - 1) Viz.fail('木にしてください (辺は頂点数 - 1 本で、全部つながっていること)');
        // assign ids for later lookup
        edges.forEach((e, id) => { e.id = id; });
        const adj = Array.from({ length: n }, () => []);
        edges.forEach((e, id) => {
            adj[e.u].push({ to: e.v, w: e.w, id });
            adj[e.v].push({ to: e.u, w: e.w, id });
        });
        const seen = Array(n).fill(false);
        function dfs(v) { seen[v] = true; for (const { to } of adj[v]) if (!seen[to]) dfs(to); }
        dfs(0);
        if (seen.some(x => !x)) Viz.fail('木にしてください (辺は頂点数 - 1 本で、全部つながっていること)');
        return { n, edges };
    },
    run({ n, edges }, step) {
        const adj = Array.from({ length: n }, () => []);
        const edgeIdMap = new Map();
        edges.forEach((e, id) => {
            adj[e.u].push({ to: e.v, w: e.w, id });
            adj[e.v].push({ to: e.u, w: e.w, id }); // undirected
            edgeIdMap.set(`${e.u},${e.v}`, id);
            edgeIdMap.set(`${e.v},${e.u}`, id);   // allow reverse access
        });

        const dist0 = Array(n).fill(null), pred0 = Array(n).fill(-1);
        const distA = Array(n).fill(null), predA = Array(n).fill(-1);
        const distB = Array(n).fill(null), predB = Array(n).fill(-1);
        let a = -1, d1 = 0, b = -1, d2 = 0;
        let pathV = null;
        let curVertex = -1, currentEdge = -1;
        let currentDistArray = dist0;
        const isPathEdge = Array(edges.length).fill(false);


        const upEdge = Array(n).fill(-1);
        {
            const seen = Array(n).fill(false), queue = [0];
            seen[0] = true;
            while (queue.length) {
                const x = queue.shift();
                for (const { to, id } of adj[x]) if (!seen[to]) { seen[to] = true; upEdge[to] = id; queue.push(to); }
            }
        }

        function views() {
            const graphNodes = [];
            for (let v = 0; v < n; v++) {
                const sub = currentDistArray[v] !== null ? String(currentDistArray[v]) : null;
                let state = '';
                if (pathV) state = pathV.includes(v) ? 'done' : '';
                else {
                    if (v === a || v === b) state += ' done';
                    else if (currentDistArray[v] !== null) state += ' active';
                    if (curVertex === v) state += ' cur';
                }
                graphNodes.push({ label: v, sub, state: state.trim() });
            }
            const edgeState = e => (isPathEdge[e.id] ? 'done' : currentEdge === e.id && !pathV ? 'now' : '');
            graphNodes.forEach((x, v) => {
                if (v === 0) { x.parent = -1; return; }
                const e = edges[upEdge[v]];
                x.parent = e.u === v ? e.v : e.u;
                x.edgeLabel = e.w;
                x.edgeState = edgeState(e);
            });
            return [
                { type: 'tree', name: '木', nodes: graphNodes },
                { type: 'table', name: '距離', head: [...Array(n).keys()], rows: [
                    { name: '0 から', cells: dist0 },
                    { name: 'a から', cells: distA },
                ] },
            ];
        }

        function bfs(start, distArr, predArr, label) {
            const visited = Array(n).fill(false);
            let farV = start;
            let farD = 0;
            currentDistArray = distArr;
            distArr[start] = 0;
            predArr[start] = -1;
            currentEdge = -1;
            curVertex = start;
            step([label], label === 'first' ? `頂点 ${start} から距離を求める。` : `今度は頂点 ${start} から距離を求める。`, views());
            function go(v) {
                visited[v] = true;
                for (const e of adj[v]) {
                    if (!visited[e.to]) {
                        currentEdge = e.id;
                        distArr[e.to] = distArr[v] + e.w;
                        predArr[e.to] = v;
                        curVertex = e.to;
                        if (distArr[e.to] > farD || (distArr[e.to] === farD && e.to < farV)) {
                            farV = e.to;
                            farD = distArr[e.to];
                        }
                        step([label], `辺 ${v} - ${e.to} (コスト ${e.w}) を通って、${e.to} までの距離は ${distArr[e.to]}。`, views());
                        go(e.to);
                    }
                }
            }
            go(start);
            curVertex = -1;
            currentEdge = -1;
            return { farV, farD };
        }

        const first = bfs(0, dist0, pred0, 'first');
        a = first.farV; d1 = first.farD;
        step(['a'], `いちばん遠いのは頂点 ${a} (距離 ${d1})。これを a とする。`, views());

        const second = bfs(a, distA, predA, 'second');
        b = second.farV; d2 = second.farD;
        step(['b'], `いちばん遠いのは頂点 ${b} (距離 ${d2})。これを b とする。`, views());

        const path = [];
        let cur = b;
        while (cur !== -1) {
            path.push(cur);
            cur = predA[cur];
        }
        path.reverse();
        for (let i = 0; i + 1 < path.length; i++) {
            const id = edgeIdMap.get(`${path[i]},${path[i + 1]}`);
            if (id !== undefined) isPathEdge[id] = true;
        }

        pathV = path;
        step(['end'], `直径は ${d2}。パスは ${path.join(' → ')}。`, views());
        return d2;
    },
});
