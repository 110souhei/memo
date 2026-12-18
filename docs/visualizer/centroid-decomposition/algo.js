Viz.define({
    inputHelp: '1 行目に「頂点数 辺数」、続けて辺「u v」を 1 行ずつ (0-indexed)。木だけを受け付ける。',
    presets: [
        {
            name: '基本の例',
            text: '10 9\n0 1\n0 2\n1 3\n1 4\n4 5\n4 6\n6 7\n2 8\n8 9',
        },
        {
            name: '一本道',
            text: '7 6\n0 1\n1 2\n2 3\n3 4\n4 5\n5 6',
        },
        {
            name: '星形',
            text: '7 6\n0 1\n0 2\n0 3\n0 4\n0 5\n0 6',
        },
    ],
    random() {
        const n = Viz.rand(10, 12);
        return Viz.randomGraph({ n, m: n - 1, weighted: false, loops: false, connected: true, simple: true });
    },
    parse(text) {
        const { n, edges } = Viz.parseGraph(text, { maxN: 15, maxM: 14, weighted: false, loops: false });
        if (edges.length !== n - 1) Viz.fail('木にしてください (辺は頂点数 - 1 本で、全部つながっていること)');
        const seen = new Set();
        for (const e of edges) {
            if (e.u === e.v) Viz.fail('木にしてください (自ループは許可されていない)');
            const key = e.u < e.v ? `${e.u},${e.v}` : `${e.v},${e.u}`;
            if (seen.has(key)) Viz.fail('木にしてください (同じ辺が複数ある)');
            seen.add(key);
        }
        const visited = Array(n).fill(false);
        const stack = [0];
        visited[0] = true;
        while (stack.length) {
            const v = stack.pop();
            for (const e of edges) {
                if (e.u === v && !visited[e.v]) {
                    visited[e.v] = true;
                    stack.push(e.v);
                }
                if (e.v === v && !visited[e.u]) {
                    visited[e.u] = true;
                    stack.push(e.u);
                }
            }
        }
        if (!visited.every(b => b))
            Viz.fail('木にしてください (辺は頂点数 - 1 本で、全部つながっていること)');
        return { n, edges };
    },
    run({ n, edges }, step) {
        const adj = Array.from({ length: n }, () => []);
        edges.forEach(e => {
            adj[e.u].push(e.v);
            adj[e.v].push(e.u);
        });

        // 頂点 0 を根にしたときの親 (表示用)
        const up = Array(n).fill(-1);
        for (const order = [0], seen = new Set(order); order.length;) {
            const v = order.shift();
            for (const u of adj[v]) if (!seen.has(u)) { seen.add(u); up[u] = v; order.push(u); }
        }
        const removed = Array(n).fill(false);
        const depth = Array(n).fill(0);
        const centroidNodes = []; // { parent, label, group }
        const parent = Array(n).fill(-1); // parent in centroid tree

        let currentSizes = Array(n).fill(undefined);
        let curNode = null;

        function fmtSet(arr) {
            return `{${arr.slice().sort((a, b) => a - b).join(', ')}}`;
        }

        function views() {
            const nodes = Array.from({ length: n }, (_, v) => {
                const isRemoved = removed[v];
                const inComponent = !isRemoved && currentSizes[v] !== undefined;
                const isCur = curNode === v;
                const base = isRemoved ? 'done' : (inComponent ? 'range' : '');
                const sub = isRemoved ? '' : (currentSizes[v] !== undefined ? currentSizes[v] : '');
                return { parent: up[v], label: v, sub, edgeState: up[v] >= 0 && (isRemoved || removed[up[v]]) ? 'skip' : '', state: base + (isCur ? ' cur' : ''), group: isRemoved ? depth[v] : 0 };
            });

            let centNodes;
            if (centroidNodes.length === 0) {
                centNodes = [{ parent: -1, label: '?', state: '' }];
            } else {
                const idxMap = new Map();
                centroidNodes.forEach((node, i) => idxMap.set(node.label, i));
                centNodes = centroidNodes.map(node => ({
                    parent: node.parent === -1 ? -1 : idxMap.get(node.parent),
                    label: node.label,
                    state: 'done',
                    group: node.group,
                }));
            }

            return [
                { type: 'tree', name: '元の木', nodes },
                { type: 'tree', name: '重心木', nodes: centNodes },
            ];
        }

        step(['start'], '木全体を分解する。', views());

        function componentNodes(start) {
            const comp = [];
            const stack = [start];
            const seen = new Set();
            seen.add(start);
            while (stack.length) {
                const v = stack.pop();
                comp.push(v);
                for (const u of adj[v]) {
                    if (!removed[u] && !seen.has(u)) {
                        seen.add(u);
                        stack.push(u);
                    }
                }
            }
            return comp;
        }

        function decompose(start, centroidParent, d) {
            const comp = componentNodes(start);
            const total = comp.length;

            const sizes = Array(n).fill(undefined);
            const parents = Array(n).fill(undefined);
            function dfs(v, p) {
                parents[v] = p;
                let s = 1;
                for (const u of adj[v]) {
                    if (u !== p && !removed[u]) s += dfs(u, v);
                }
                sizes[v] = s;
                return s;
            }
            dfs(start, -1);

            currentSizes = sizes;
            curNode = start;
            step(['size'], `頂点 ${fmtSet(comp)} の部分 (${total} 個) で、頂点 ${start} から見た部分木の大きさを求める。`, views());

            let v = start;
            while (true) {
                let moved = false;
                for (const u of adj[v]) {
                    if (!removed[u] && u !== parents[v] && sizes[u] > total / 2) {
                        curNode = v;
                        const x = sizes[u];
                        const y = Math.floor(total / 2);
                        step(['walk'], `頂点 ${v} の子 ${u} の大きさ ${x} は ${total}/2 = ${y} より大きいので、${u} へ進む。`, views());
                        v = u;
                        moved = true;
                        break;
                    }
                }
                if (!moved) break;
            }

            removed[v] = true;
            depth[v] = d;
            parent[v] = centroidParent;
            centroidNodes.push({ parent: centroidParent, label: v, group: d });

            curNode = v;
            const y = Math.floor(total / 2);
            step(['walk', 'cut'], `頂点 ${v} のどの方向も ${total}/2 = ${y} 以下なので、${v} が重心。取り除く。`, views());

            curNode = null;
            const childNeighbors = adj[v].filter(u => !removed[u]);

            if (childNeighbors.length > 0) {
                step(['rec'], `残りは ${childNeighbors.length} 個の部分に分かれた。それぞれを分解する。`, views());
            }

            for (const u of childNeighbors) {
                decompose(u, v, d + 1);
            }
        }

        decompose(0, -1, 1);

        curNode = null;
        const maxDepth = Math.max(...depth);
        step(['end'], `全部の頂点が重心木に入った。重心木の深さは ${maxDepth}。`, views());

        return parent;
    },
});
