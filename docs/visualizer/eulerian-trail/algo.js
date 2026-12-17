Viz.define({
    inputHelp: '1 行目に「頂点数 辺数」、続けて辺「u v」を 1 行ずつ (0-indexed、無向)。',
    presets: [
        {
            name: '基本の例',
            text: '5 8\n0 1\n0 2\n0 3\n1 2\n1 3\n2 3\n2 4\n3 4',
            pos: [
                [230, 380], [490, 380], [230, 200], [490, 200], [360, 60]
            ],
        },
        {
            name: '閉路になる',
            text: '6 8\n0 1\n1 2\n2 0\n2 3\n3 4\n4 2\n4 5\n5 4',
        },
        {
            name: '存在しない',
            text: '4 6\n0 1\n0 2\n0 3\n1 2\n1 3\n2 3',
        },
    ],
    random() {
        const n = 6;
        let cur = Viz.rand(0, n - 1);
        const used = new Set();
        const edges = [];
        for (let k = 0; k < 9; ++k) {
            const candidates = [];
            for (let v = 0; v < n; ++v) if (v !== cur) {
                const key = cur < v ? `${cur}-${v}` : `${v}-${cur}`;
                if (!used.has(key)) candidates.push(v);
            }
            if (candidates.length === 0) break;
            const next = candidates[Viz.rand(0, candidates.length - 1)];
            const key = cur < next ? `${cur}-${next}` : `${next}-${cur}`;
            used.add(key);
            // random direction
            const [u, v] = Viz.rand(0, 1) ? [cur, next] : [next, cur];
            edges.push([u, v]);
            cur = next;
        }
        const m = edges.length;
        const lines = [`${n} ${m}`];
        // shuffle edges
        const idx = [...Array(m).keys()];
        Viz.shuffle(idx);
        for (const i of idx) lines.push(`${edges[i][0]} ${edges[i][1]}`);
        return lines.join('\n');
    },

    parse(text) {
        return Viz.parseGraph(text, { maxN: 10, maxM: 16, loops: false });
    },

    run({ n, edges }, step) {
        const adj = Array.from({ length: n }, () => []);
        edges.forEach((e, id) => {
            adj[e.u].push({ to: e.v, id });
            adj[e.v].push({ to: e.u, id });
        });

        const degree = adj.map(a => a.length);
        const odd = [];
        for (let v = 0; v < n; ++v) if (degree[v] % 2 === 1) odd.push(v);

        const usedEdge = Array(edges.length).fill(false);
        const edgeState = Array(edges.length).fill('');
        const usedCnt = Array(n).fill(0);

        const stackV = [];
        const stackE = [];
        const answer = [];
        let curV = -1;
        let nowEdge = -1;
        const inStack = Array(n).fill(false);

        function views() {
            return [
                {
                    type: 'graph', name: 'グラフ', directed: false,
                    nodes: adj.map((_, v) => ({
                        sub: `${adj[v].length - usedCnt[v]}`,
                        state: (inStack[v] ? 'active' : '') + (v === curV ? ' cur' : ''),
                        group: 0,
                    })),
                    edges: edges.map((e, i) => ({
                        u: e.u,
                        v: e.v,
                        state: edgeState[i] + (i === nowEdge ? ' now' : ''),
                        group: 0,
                    })),
                },
                {
                    type: 'list', name: 'S (右が上)', items: stackV,
                },
                {
                    type: 'list', name: '答え (取り出した順)', items: answer,
                },
            ];
        }

        // Check
        if (odd.length === 0) {
            step(['check'], '次数が奇数の頂点はない。オイラー閉路がありうる。', views());
        } else if (odd.length === 2) {
            step(['check'], `次数が奇数の頂点は ${odd[0]}, ${odd[1]} の 2 個。オイラー路がありうる。`, views());
        } else {
            step(['check'], `次数が奇数の頂点が ${odd.length} 個あるので、オイラー路は存在しない。`, views());
            return null;
        }

        // Start vertex
        const s = odd.length === 2 ? odd[0] :
            adj.findIndex(a => a.length > 0) !== -1 ? adj.findIndex(a => a.length > 0) : 0;
        stackV.push(s);
        stackE.push(-1);
        inStack[s] = true;
        curV = s;
        step(['start'], `頂点 ${s} から始める。`, views());

        while (stackV.length) {
            const v = stackV[stackV.length - 1];
            // find unused edge
            let found = null;
            for (const { to, id } of adj[v]) {
                if (!usedEdge[id]) {
                    found = { to, id };
                    break;
                }
            }

            if (found) { // go
                const { to: u, id } = found;
                usedEdge[id] = true;
                usedCnt[v]++; usedCnt[u]++;
                edgeState[id] = 'use';
                nowEdge = id;
                stackV.push(u);
                stackE.push(id);
                inStack[u] = true;
                curV = u;
                step(['top', 'go'], `辺 ${v} - ${u} を通って ${u} へ進む。`, views());
                nowEdge = -1;
            } else { // back
                const popV = stackV.pop();
                const popE = stackE.pop();
                inStack[popV] = false;
                answer.push(popV);
                if (popE !== -1) edgeState[popE] = 'done';
                curV = stackV[stackV.length - 1] ?? -1;
                step(['top', 'back'], `${popV} には使っていない辺がないので、答えに加えて戻る。`, views());
            }
        }

        // Check all edges used
        if (usedEdge.some(v => !v)) {
            step(['end'], '使っていない辺が残っている。辺がつながっていないので、オイラー路は存在しない。', views());
            return null;
        }

        const trail = answer.reverse();
        step(['end'], `全部の辺を使った。オイラー路は ${trail.join(' → ')}。`, views());
        return trail;
    },
});
