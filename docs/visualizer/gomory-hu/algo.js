Viz.define({
    inputHelp: '1 行目に「頂点数 辺数」、続けて無向辺「u v 重み」を 1 行ずつ (0-indexed、重みは 1〜9)。',
    presets: [
        {
            name: '基本の例',
            text: '6 8\n0 1 3\n0 2 2\n1 2 1\n1 3 4\n2 4 3\n3 4 1\n3 5 2\n4 5 5',
            pos: [[90, 215], [220, 340], [220, 90], [390, 170], [590, 80], [520, 270]],
        },
        {
            name: '一本道',
            text: '4 3\n0 1 5\n1 2 2\n2 3 7',
            pos: [[130, 120], [330, 120], [500, 320], [130, 320]],
        },
        {
            name: '2 つに分かれている',
            text: '4 2\n0 1 3\n2 3 4',
        },
    ],
    random() {
        return Viz.randomGraph({ n: 6, m: 8, weighted: true, minW: 1, maxW: 9, connected: true });
    },
    parse(text) {
        return Viz.parseGraph(text, { maxN: 7, maxM: 12, weighted: true, minW: 1, maxW: 9, loops: false });
    },
    run({ n, edges }, step) {
        // build residual directed graph (each undirected edge becomes two arcs)
        const arc = [];
        const adj = Array.from({ length: n }, () => []);
        for (const e of edges) {
            const idx1 = arc.length;
            arc.push({ u: e.u, v: e.v, cap: e.w });
            const idx2 = arc.length;
            arc.push({ u: e.v, v: e.u, cap: e.w });
            arc[idx1].rev = idx2;
            arc[idx2].rev = idx1;
            adj[e.u].push(idx1);
            adj[e.v].push(idx2);
        }

        const par = Array(n).fill(0);          // parent in the Gomory–Hu tree
        par[0] = -1;                            // root has no parent
        const treeWeight = Array(n).fill(null); // weight of edge (v,par[v])

        // Edmonds–Karp with reachable set X
        function maxFlow(s, t) {
            const cap = arc.map(a => a.cap);
            let f = 0;
            while (true) {
                const q = [s];
                const parent = Array(n).fill(-1);
                const parentEdge = Array(n).fill(-1);
                while (q.length && parent[t] === -1) {
                    const v = q.shift();
                    for (const ei of adj[v]) {
                        if (cap[ei] > 0 && parent[arc[ei].v] === -1 && arc[ei].v !== s) {
                            parent[arc[ei].v] = v;
                            parentEdge[arc[ei].v] = ei;
                            q.push(arc[ei].v);
                        }
                    }
                }
                if (parent[t] === -1) break;
                let aug = Infinity;
                for (let v = t; v !== s; v = parent[v]) {
                    const ei = parentEdge[v];
                    aug = Math.min(aug, cap[ei]);
                }
                for (let v = t; v !== s; v = parent[v]) {
                    const ei = parentEdge[v];
                    cap[ei] -= aug;
                    cap[arc[ei].rev] += aug;
                }
                f += aug;
            }
            // reachable set X
            const Xbool = Array(n).fill(false);
            const q = [s];
            Xbool[s] = true;
            while (q.length) {
                const v = q.shift();
                for (const ei of adj[v]) {
                    if (cap[ei] > 0 && !Xbool[arc[ei].v]) {
                        Xbool[arc[ei].v] = true;
                        q.push(arc[ei].v);
                    }
                }
            }
            const Xset = new Set();
            for (let v = 0; v < n; v++) if (Xbool[v]) Xset.add(v);
            return { flow: f, X: Xset };
        }

        let minCutMatrix = null; // computed after tree is ready

        // build views
        function views(s, t, X) {
            // Graph view
            const graphNodes = Array.from({ length: n }, (_, v) => {
                let state = '';
                if (X && X.has(v)) state += 'active';
                if (v === s) state += ' cur';
                if (v === t) state += ' range';
                return { label: `${v}`, sub: '', state: state.trim() };
            });
            const graphEdges = edges.map(e => {
                const inX = X ? (X.has(e.u) !== X.has(e.v)) : false;
                return { u: e.u, v: e.v, label: `${e.w}`, state: inX ? 'now' : '' };
            });

            // Tree view
            const treeNodes = Array.from({ length: n }, (_, v) => ({
                parent: par[v],
                label: `${v}`,
                sub: '',
                state: treeWeight[v] != null ? 'done' : '',
                edgeLabel: treeWeight[v] != null ? `${treeWeight[v]}` : null,
                edgeState: treeWeight[v] != null ? 'done' : '',
            }));

            // Table view
            const rows = [];
            if (minCutMatrix) {
                for (let u = 0; u < n; u++) {
                    rows.push({ name: `${u}`, cells: minCutMatrix[u] });
                }
            }

            return [
                { type: 'graph', name: 'グラフ', directed: false, nodes: graphNodes, edges: graphEdges },
                { type: 'tree', name: 'Gomory–Hu 木', nodes: treeNodes },
                { type: 'table', name: '最小カット', head: Array.from({ length: n }, (_, i) => i), rows },
            ];
        }

        // initial state
        step(['init'], '全頂点の親を 0 にする。', views());

        for (let s = 1; s < n; s++) {
            const t = par[s];
            const { flow, X } = maxFlow(s, t);
            const Xsorted = Array.from(X).sort((a, b) => a - b).map(v => `${v}`).join(', ');
            treeWeight[s] = flow;
            step(['flow', 'side'],
                `頂点 ${s} と ${t} の最小カットは ${flow}。${s} の側は ${Xsorted}。木の辺 (${s}, ${t}) の重みを ${flow} にする。`,
                views(s, t, X)
            );

            const moved = [];
            for (let v = s + 1; v < n; v++) {
                if (par[v] === t && X.has(v)) {
                    par[v] = s;
                    moved.push(v);
                }
            }
            if (moved.length) {
                step(['move'],
                    `${moved.join(', ')} は ${s} の側にあるので、親を ${t} から ${s} に付け替える。`,
                    views(s, t, X)
                );
            }
        }

        // compute all pairs min-cut from Gomory–Hu tree
        const treeAdj = Array.from({ length: n }, () => []);
        for (let v = 1; v < n; v++) {
            const p = par[v];
            const w = treeWeight[v];
            treeAdj[v].push({ to: p, w });
            treeAdj[p].push({ to: v, w });
        }
        const INF = 1e18;
        const computeMin = (i, j) => {
            const visited = Array(n).fill(false);
            function dfs(x, curMin) {
                if (x === j) return curMin;
                visited[x] = true;
                for (const e of treeAdj[x]) {
                    if (!visited[e.to]) {
                        const res = dfs(e.to, Math.min(curMin, e.w));
                        if (res !== -1) return res;
                    }
                }
                return -1;
            }
            return dfs(i, INF);
        };
        minCutMatrix = Array.from({ length: n }, (_, i) =>
            Array.from({ length: n }, (_, j) => (i === j ? 0 : computeMin(i, j)))
        );

        step(['end'],
            '木ができた。2 頂点の最小カットは、木の道にある辺の重みの最小値。',
            views()
        );
        return minCutMatrix;
    },
});
