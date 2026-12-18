Viz.define({
    inputHelp: '1 行目に「頂点数 辺数」、続けて辺「u v」を 1 行ずつ (0-indexed、無向) で記述してください。重複辺を入れるとエラーになります。',
    presets: [
        {
            name: '基本の例',
            text: '6 9\n0 1\n0 2\n1 2\n1 3\n2 3\n3 4\n2 4\n4 5\n0 5',
            pos: [[90, 215], [220, 340], [220, 90], [390, 90], [590, 80], [500, 210]],
        },
        {
            name: '完全グラフ',
            text: '4 6\n0 1\n0 2\n0 3\n1 2\n1 3\n2 3',
        },
        {
            name: '三角形が無い',
            text: '6 6\n0 1\n1 2\n2 3\n3 4\n4 5\n5 0',
        },
    ],
    random() {
        const n = Viz.rand(5, 10);
        const maxEdges = Math.min(n * (n - 1) / 2, 30);
        const m = Viz.rand(n * (n - 1) / 2, maxEdges);
        return Viz.randomGraph({ n, m, simple: true });
    },
    parse(text) {
        const g = Viz.parseGraph(text, { maxN: 12, maxM: 50, loops: false });
        // check duplicate edges
        const seen = new Set();
        for (const e of g.edges) {
            const key = e.u < e.v ? `${e.u},${e.v}` : `${e.v},${e.u}`;
            if (seen.has(key))
                Viz.fail('同じ 2 頂点を結ぶ辺は 1 本にしてください');
            seen.add(key);
        }
        // parse vertex values if provided
        const lines = text.trim().split(/\n/);
        const remainingLines = lines.slice(1 + g.edges.length);
        let values;
        if (remainingLines.length > 0) {
            const arr = remainingLines.join(' ').trim().split(/\s+/).map(Number);
            if (arr.length !== g.n) Viz.fail('頂点数と値の数が一致しません');
            values = arr;
        } else {
            values = Array(g.n).fill(0);
        }
        return { n: g.n, edges: g.edges, values };
    },
    run({ n, edges, values }, step) {
        // degrees
        const deg = Array(n).fill(0);
        for (const e of edges) {
            deg[e.u]++; deg[e.v]++;
        }
        // orient edges
        const dirAdj = Array.from({ length: n }, () => []);
        const directedEdges = [];
        const edgeIdMap = new Map(); // key "u,v" -> index
        let idx = 0;
        for (const e of edges) {
            const a = e.u, b = e.v;
            let from, to;
            if (deg[a] < deg[b] || (deg[a] === deg[b] && a < b)) {
                from = a; to = b;
            } else {
                from = b; to = a;
            }
            dirAdj[from].push(to);
            directedEdges.push({ u: from, v: to });
            edgeIdMap.set(`${from},${to}`, idx);
            idx++;
        }

        // helpers
        const getEdgeId = (u, v) => {
            const k = `${u},${v}`;
            if (edgeIdMap.has(k)) return edgeIdMap.get(k);
            const k2 = `${v},${u}`;
            return edgeIdMap.get(k2);
        };

        // state holders
        const mark = Array(n).fill(false);
        let currentV = -1, currentU = -1;
        const triGroups = {}; // edge index -> group
        const trianglesFound = [];
        let triIndex = 0;

        // view builder
        const views = () => {
            const nodes = Array.from({ length: n }, (_, v) => {
                let state = '';
                if (mark[v]) state += ' active';
                if (v === currentV || v === currentU) state += ' cur';
                return { label: String(v), sub: String(deg[v]), state: state.trim() };
            });
            const edgesView = directedEdges.map((e, i) => {
                const parts = [];
                if (e.u === currentV) parts.push('use');
                if (e.u === currentU) parts.push('now');
                const g = triGroups[i];
                if (g !== undefined) parts.push('done');
                return {
                    u: e.u,
                    v: e.v,
                    state: parts.join(' '),
                    group: g,
                };
            });
            return [
                {
                    type: 'graph',
                    name: 'グラフ (向きは次数の小さい方から)',
                    directed: true,
                    nodes,
                    edges: edgesView,
                },
                {
                    type: 'list',
                    name: '三角形',
                    items: trianglesFound,
                    vertical: true,
                },
            ];
        };

        // orient step
        step(['orient'],
            '各辺を、次数が小さい方から大きい方へ向ける (同じなら番号の小さい方から)。',
            views()
        );

        // main loop
        for (let v = 0; v < n; v++) {
            if (dirAdj[v].length === 0) continue;
            // mark neighbors
            dirAdj[v].forEach(u => (mark[u] = true));
            currentV = v; currentU = -1;
            const list = dirAdj[v].slice().sort((a, b) => a - b).join(', ');
            step(['loop', 'mark'],
                `頂点 ${v}: 出る辺の先 ${list} に印をつける。`,
                views()
            );
            // iterate u
            for (const u of dirAdj[v].sort((a, b) => a - b)) {
                currentU = u;
                const ws = dirAdj[u].filter(w => mark[w]).sort((a, b) => a - b);
                let msg = ws.length ? `${v} → ${u}: ${u} から出る辺の先で印があるのは ${ws.join(', ')}。` : `${v} → ${u}: ${u} から出る辺の先に印のある頂点はない。`;
                if (ws.length) {
                    const triStrings = [];
                    for (const w of ws) {
                        const id1 = getEdgeId(v, u);
                        const id2 = getEdgeId(u, w);
                        const id3 = getEdgeId(v, w);
                        const group = triIndex % 8;
                        if (id1 !== undefined) triGroups[id1] = group;
                        if (id2 !== undefined) triGroups[id2] = group;
                        if (id3 !== undefined) triGroups[id3] = group;
                        triStrings.push(`${v}-${u}-${w}`);
                        triIndex++;
                    }
                    trianglesFound.push(...triStrings);
                    msg += `三角形 ${triStrings.join('、')} が見つかった。`;
                }
                step(['scan'], msg, views());
            }
            // unmark
            dirAdj[v].forEach(u => (mark[u] = false));
            currentU = -1;
            step(['unmark'],
                `頂点 ${v} の印を消す。`,
                views()
            );
            currentV = -1; currentU = -1;
        }

        // end
        step(['end'],
            `三角形は ${trianglesFound.length} 個。`,
            views()
        );
        return trianglesFound.length;
    },
});
