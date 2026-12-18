Viz.define({
    inputHelp:
        '1 行目に「頂点数 辺数」、続けて無向辺「u v」を 1 行ずつ (0-indexed、頂点は 5 個まで)。',
    presets: [
        {
            name: '基本の例',
            text:
                '5 6\n0 1\n1 2\n2 3\n3 4\n4 0\n0 2',
            pos: [
                [360, 70],
                [530, 190],
                [465, 360],
                [255, 360],
                [190, 190],
            ],
        },
        {
            name: '二部グラフ',
            text: '4 4\n0 1\n1 2\n2 3\n3 0',
            pos: [
                [240, 100],
                [480, 100],
                [480, 340],
                [240, 340],
            ],
        },
        {
            name: '完全グラフ',
            text:
                '4 6\n0 1\n0 2\n0 3\n1 2\n1 3\n2 3',
            pos: [
                [240, 100],
                [480, 100],
                [480, 340],
                [240, 340],
            ],
        },
    ],
    random() {
        return Viz.randomGraph({ n: 5, m: Viz.rand(3, 8) });
    },
    parse(text) {
        const { n, edges } = Viz.parseGraph(text, {
            maxN: 5,
            maxM: 10,
            loops: false,
        });
        // Consolidate duplicate edges (ignore them)
        const seen = new Set();
        const uniqueEdges = [];
        for (const e of edges) {
            const key =
                e.u < e.v ? `${e.u},${e.v}` : `${e.v},${e.u}`;
            if (!seen.has(key)) {
                seen.add(key);
                uniqueEdges.push(e);
            }
        }
        return { n, edges: uniqueEdges };
    },
    run({ n, edges }, step) {
        const totalMasks = 1 << n;
        const adjMask = Array(n).fill(0);
        edges.forEach((e) => {
            adjMask[e.u] |= 1 << e.v;
            adjMask[e.v] |= 1 << e.u;
        });

        // indep[S]
        const ind = Array(totalMasks).fill(undefined);
        ind[0] = 1;

        const fList = [];
        let curMask = -1;
        let curVertex = -1;

        const views = () => {
            const nodes = Array.from({ length: n }, (_, v) => ({
                label: v,
                sub: '',
                state:
                    curMask >= 0 && ((curMask >> v) & 1)
                        ? v === curVertex
                            ? 'range cur'
                            : 'range'
                        : '',
            }));
            const graph = {
                type: 'graph',
                name: 'グラフ',
                directed: false,
                nodes,
                edges: edges.map((e) => ({ u: e.u, v: e.v, state: '' })),
            };

            const head = Array.from(
                { length: Math.min(8, totalMasks) },
                (_, i) => `+${i}`
            );
            const rows = [];
            const rowCount = Math.ceil(totalMasks / 8);
            for (let r = 0; r < rowCount; r++) {
                const cells = [];
                for (let j = 0; j < 8; j++) {
                    const mask = 8 * r + j;
                    if (mask >= totalMasks) {
                        cells.push(null);
                        continue;
                    }
                    if (mask === curMask) {
                        cells.push({ v: ind[mask], state: 'active' });
                    } else if (ind[mask] !== undefined) {
                        cells.push(ind[mask]);
                    } else {
                        cells.push(null);
                    }
                }
                rows.push({ name: `${8 * r}〜`, cells });
            }
            const table = {
                type: 'table',
                name: 'ind[S] (S はビットの集合)',
                head,
                rows,
            };

            const list = {
                type: 'list',
                name: 'f(k)',
                items: fList.map((f, idx) => ({
                    v: `k = ${idx + 1}: ${f}`,
                    state: '',
                })),
                vertical: true,
            };
            return [graph, table, list];
        };

        // 初期状態：ind[空集合] = 1
        step(['ind'], 'ind[空集合] = 1。', views());

        // DP for all non-empty subsets
        for (let mask = 1; mask < totalMasks; mask++) {
            curMask = mask;
            let v = 0;
            while (((mask >> v) & 1) === 0) v++;
            curVertex = v;
            const maskWithoutV = mask & ~(1 << v);
            const maskWithoutVNeighbors = maskWithoutV & ~adjMask[v];
            const a = ind[maskWithoutV];
            const b = ind[maskWithoutVNeighbors];
            const val = a + b;
            ind[mask] = val;

            const verts = [];
            for (let i = 0; i < n; i++)
                if ((mask >> i) & 1) verts.push(i);
            const msg = `S = {${verts.join(', ')}}: ${v} を使わない ${a} 個 + 使う ${b} 個 = ${val}。`;
            step(['ind'], msg, views());
        }

        // DP finished, clear current view variables for the counting phase
        curMask = -1;
        curVertex = -1;

        // Prepare signs and powers for inclusion–exclusion
        const signs = new Array(totalMasks);
        for (let m = 0; m < totalMasks; m++) {
            const pc = m
                .toString(2)
                .split('0')
                .join('')
                .length;
            signs[m] = ((n - pc) % 2 === 0) ? 1 : -1;
        }
        const pow = new Array(totalMasks).fill(1);

        // Count k until found
        for (let k = 1; ; k++) {
            for (let m = 0; m < totalMasks; m++) pow[m] *= ind[m];
            let f = 0;
            for (let m = 0; m < totalMasks; m++) f += signs[m] * pow[m];
            fList.push(f);

            const msg =
                f <= 0
                    ? `k = ${k}: f(${k}) = ${f}。0 なので ${k} 色では塗れない。`
                    : `k = ${k}: f(${k}) = ${f} > 0 なので ${k} 色で塗れる。彩色数は ${k}。`;
            const keys = f <= 0 ? ['count'] : ['found'];
            step(keys, msg, views());
            if (f > 0) return k;
        }
    },
});
