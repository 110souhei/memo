Viz.define({
    // Input description in Japanese
    inputHelp: '1 行目に「頂点数 辺数」、続けて辺「u v 重み」を 1 行ずつ (0-indexed、無向、9 頂点まで)。',
    // Presets described in documentation
    presets: [
        {
            name: '基本の例',
            text: '7 9\n0 1 4\n1 2 8\n0 2 6\n2 3 10\n3 4 3\n4 5 5\n3 5 7\n5 6 2\n2 4 12',
        },
        {
            name: 'つながっていない',
            text: '6 5\n0 1 3\n1 2 1\n0 2 5\n3 4 2\n4 5 4',
        },
        {
            name: '一本道',
            text: '5 4\n0 1 4\n1 2 3\n2 3 2\n3 4 1',
        },
    ],
    // Random graph generator for tests
    random() {
        const n = Viz.rand(6, 7);
        const m = Viz.rand(n + 1, n + 3);
        return Viz.randomGraph({
            n, m, weighted: true, minW: 1, maxW: 20, simple: true, connected: true,
        });
    },
    // Parsing using helper
    parse(text) {
        return Viz.parseGraph(text, { maxN: 12, maxM: 30, weighted: true, minW: 0, maxW: 99 });
    },
    // Core algorithm
    run({ n, edges }, step) {
        // Sort edges by weight, then index
        const sorted = edges
            .map((e, id) => ({ id, ...e }))
            .sort((a, b) => a.w - b.w || a.id - b.id)
            .map(e => e.id);

        // Data structures
        const nodes = []; // tree nodes
        const nodeParent = []; // DSU parent over tree node id
        const edgeState = Array(edges.length).fill('');
        let processed = 0; // number of edges processed so far
        let curNodeId = -1;
        let nowEdge = -1;

        // Initialize leaf nodes (leaves are graph vertices)
        for (let i = 0; i < n; i++) {
            nodes.push({ parent: -1, label: i.toString(), sub: '', state: '', edgeState: '' });
            nodeParent.push(i);
        }

        // DSU find with path compression
        const find = (x) => {
            if (nodeParent[x] !== x) nodeParent[x] = find(nodeParent[x]);
            return nodeParent[x];
        };

        // Helper to build views for current state
        function views() {
            const remaining = sorted.slice(processed).map(id => edges[id].w);
            return [
                {
                    type: 'graph', name: 'グラフ', directed: false,
                    nodes: Array.from({ length: n }, (_, i) => ({ label: i.toString() })),
                    edges: edges.map((e, i) => ({
                        u: e.u, v: e.v, label: e.w.toString(),
                        state: (edgeState[i] || '') + (i === nowEdge ? ' now' : ''),
                    })),
                },
                {
                    type: 'tree', name: '再構築木',
                    nodes: nodes.map((node, i) => ({
                        parent: node.parent,
                        label: node.label,
                        sub: node.sub,
                        state: (node.state || '') + (i === curNodeId ? ' cur' : ''),
                        edgeState: node.edgeState || '',
                    })),
                },
                {
                    type: 'list', name: '残りの辺 (小さい順)',
                    items: remaining.map(w => w.toString()),
                },
            ];
        }

        // Step 0: initial state
        step(['init'], '各頂点が、1 頂点だけの木。', views());

        // Process each edge
        for (const id of sorted) {
            const e = edges[id];
            const { u, v, w } = e;
            nowEdge = id;


            const rootU = find(u), rootV = find(v);
            if (rootU === rootV) {
                if (edgeState[id] === '') edgeState[id] = 'skip';
                step(['sort', 'same'],
                    `辺 ${u} - ${v} (重み ${w}): すでに同じ木にあるので使わない。`,
                    views());
            } else {
                if (edgeState[id] === '') edgeState[id] = 'use';
                // Create new vertex
                curNodeId = nodes.length;
                nodes.push({ parent: -1, label: w.toString(), sub: '', state: 'active', edgeState: '' });
                nodeParent.push(curNodeId);
                // Connect old roots as children
                nodes[rootU].parent = curNodeId;
                nodes[rootU].edgeState = 'use';
                nodes[rootV].parent = curNodeId;
                nodes[rootV].edgeState = 'use';
                // Update DSU parents
                nodeParent[rootU] = curNodeId;
                nodeParent[rootV] = curNodeId;
                step(['sort', 'join'],
                    `辺 ${u} - ${v} (重み ${w}): 別の木なので、重み ${w} の頂点を作って 2 つの根をつなぐ。`,
                    views());
            }
            // Reset temporary markers
            curNodeId = -1;
            nowEdge = -1;
            processed++;
        }

        // After processing all edges

        // Helper functions for LCA
        const getDepth = (x) => {
            let d = 0;
            while (nodes[x].parent !== -1) {
                x = nodes[x].parent;
                d++;
            }
            return d;
        };

        const lca = (a, b) => {
            let da = getDepth(a), db = getDepth(b);
            while (da > db) { a = nodes[a].parent; da--; }
            while (db > da) { b = nodes[b].parent; db--; }
            while (a !== b) {
                a = nodes[a].parent;
                b = nodes[b].parent;
            }
            return a;
        };

        // Build answer matrix
        const res = Array.from({ length: n }, () => Array(n).fill(null));
        for (let i = 0; i < n; i++) res[i][i] = 0;
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                if (find(i) !== find(j)) continue;
                const node = lca(i, j);
                const val = node < n ? 0 : Number(nodes[node].label);
                res[i][j] = res[j][i] = val;
            }
        }

        // If 0 and n-1 are connected output path weight
        let endMsg = '再構築木ができた。';
        if (n > 1 && find(0) === find(n - 1)) endMsg += `0 から ${n - 1} への道は、最大の辺が ${res[0][n - 1]} になるように選べる。`;
        step(['end'], endMsg, views());

        return res;
    },
});
