Viz.define({
    inputHelp: '点「x y」を 1 行ずつ (2〜10 個、0〜20)。',
    presets: [
        {
            name: '基本の例',
            text: '2 3\n6 1\n9 5\n4 8\n12 9\n15 2\n17 7\n8 14',
            pos: null,
        },
        {
            name: '一直線',
            text: '0 0\n4 0\n9 0\n15 0\n20 0',
            pos: null,
        },
        {
            name: '格子',
            text: '0 0\n5 0\n10 0\n0 5\n5 5\n10 5',
            pos: null,
        },
    ],
    random() {
        const n = 8;
        const set = new Set();
        while (set.size < n) {
            const x = Viz.rand(0, 20);
            const y = Viz.rand(0, 20);
            // Use space as separator instead of comma
            set.add(`${x} ${y}`);
        }
        return [...set].join('\n');
    },
    parse(text) {
        const pts = Viz.parsePoints(text, { min: 2, max: 10, lo: 0, hi: 20 });
        const seen = new Set();
        for (const [x, y] of pts) {
            const k = `${x},${y}`;
            if (seen.has(k)) Viz.fail('同じ点は 1 回だけ書いてください');
            seen.add(k);
        }
        return pts;
    },
    run(points, step) {
        const N = points.length;

        /* ---------- 1. prepare structures ---------- */
        const nearest = Array.from({ length: N }, () => Array(8).fill(null));
        for (let i = 0; i < N; ++i) {
            const [x1, y1] = points[i];
            for (let j = 0; j < N; ++j) if (i !== j) {
                const [x2, y2] = points[j];
                const dx = x2 - x1;
                const dy = y2 - y1;
                let ang = Math.atan2(dy, dx);
                if (ang < 0) ang += 2 * Math.PI;
                const k = Math.floor(ang / (Math.PI / 4));
                const dist = Math.abs(dx) + Math.abs(dy);
                const cur = nearest[i][k];
                if (!cur || dist < cur.dist || (dist === cur.dist && j < cur.idx)) {
                    nearest[i][k] = { dist, idx: j };
                }
            }
        }

        const edgesMap = new Map();
        const edgesList = [];

        const usedSet = new Set();
        const skipSet = new Set();

        let curNode = null;
        let nowEdgeIndices = null;
        let altLines = null;
        let totalWeight = 0;

        const views = () => {
            const stateOf = id => {
                const now = nowEdgeIndices && nowEdgeIndices.includes(id) ? ' now' : '';
                return usedSet.has(id) ? 'use' + now : skipSet.has(id) ? 'skip' + now : now ? 'now' : 'range';
            };
            const plane = {
                type: 'plane',
                name: '点と辺',
                points: points.map((p, i) => ({ x: p[0], y: p[1], label: `${i}`, state: curNode === i ? 'cur' : '' })),
                lines: [...(altLines || []), ...edgesList.map(e => ({ from: points[e.u], to: points[e.v], state: stateOf(e.id) }))],
            };

            /* list view */
            const list = {
                type: 'list',
                name: '最小全域木',
                items: [
                    { v: `辺 ${usedSet.size} 本`, state: '', group: 0 },
                    { v: `重み ${totalWeight}`, state: '', group: 0 },
                ],
                vertical: true,
            };

            return [plane, list];
        };

        /* ---------- 0. initial step ---------- */

        /* ---------- 1. find candidate edges by 8 sectors ---------- */
        for (let p = 0; p < N; ++p) {
            const newEdgeIds = [];
            const [x, y] = points[p];
            altLines = [
                { from: [x - 30, y], to: [x + 30, y], state: 'alt' },
                { from: [x, y - 30], to: [x, y + 30], state: 'alt' },
                { from: [x - 30, y - 30], to: [x + 30, y + 30], state: 'alt' },
                { from: [x - 30, y + 30], to: [x + 30, y - 30], state: 'alt' },
            ];
            const sectorIndices = [];
            for (let k = 0; k < 8; ++k) {
                const cand = nearest[p][k];
                if (!cand) continue;
                sectorIndices.push(cand.idx);
                const a = Math.min(p, cand.idx);
                const b = Math.max(p, cand.idx);
                const key = `${a}-${b}`;
                if (!edgesMap.has(key)) {
                    const dist = Math.abs(points[a][0] - points[b][0]) + Math.abs(points[a][1] - points[b][1]);
                    const id = edgesMap.size;
                    const edge = { u: a, v: b, w: dist, id };
                    edgesMap.set(key, edge);
                    edgesList.push(edge);
                }
                newEdgeIds.push(edgesMap.get(key).id);
            }
            const distinct = Array.from(new Set(sectorIndices)).sort((a, b) => a - b).join(', ');
            const msg = `点 ${p}: 扇形ごとに一番近い点は ${distinct}。候補の辺は ${edgesMap.size} 本になった。`;
            curNode = p;
            nowEdgeIndices = newEdgeIds;
            step(['near'], msg, views());
            curNode = null;
            nowEdgeIndices = null;
            altLines = null;
        }

        /* ---------- 2. sort edges by weight ---------- */
        edgesList.sort((a, b) => a.w === b.w ? (a.u === b.u ? a.v - b.v : a.u - b.u) : a.w - b.w);
        const msgSort = `候補の辺 ${edgesList.length} 本を重みの小さい順に並べる。全部の組なら ${N * (N - 1) / 2} 本。`;
        step(['sort'], msgSort, views());

        /* ---------- 3. Kruskal ---------- */
        const parent = Array(N).fill(0).map((_, i) => i);
        const rank = Array(N).fill(0);
        function find(x) {
            while (parent[x] !== x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        }
        function unite(a, b) {
            a = find(a); b = find(b);
            if (a === b) return false;
            if (rank[a] < rank[b]) [a, b] = [b, a];
            parent[b] = a;
            if (rank[a] === rank[b]) rank[a]++;
            return true;
        }

        for (let i = 0; i < edgesList.length && usedSet.size < N - 1; ++i) {
            const e = edgesList[i];
            nowEdgeIndices = [e.id];
            if (unite(e.u, e.v)) {
                usedSet.add(e.id);
                totalWeight += e.w;
                const msg = `辺 ${e.u} - ${e.v} (重み ${e.w}) を使う。`;
                step(['kruskal'], msg, views());
            } else {
                skipSet.add(e.id);
                const msg = `辺 ${e.u} - ${e.v} (重み ${e.w}) は、両端がもうつながっているので使わない。`;
                step(['kruskal', 'skip'], msg, views());
            }
            nowEdgeIndices = null;
        }

        /* ---------- 4. end ---------- */
        const msgEnd = `最小全域木の重みは ${totalWeight}。`;
        step(['end'], msgEnd, views());
        return totalWeight;
    },
});
