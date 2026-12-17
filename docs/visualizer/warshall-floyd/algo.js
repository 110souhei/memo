Viz.define({
    inputHelp: '1 行目に「頂点数 辺数」、続けて辺「u v コスト」を 1 行ずつ (0-indexed、有向、7 頂点・20 辺まで、コストは 1〜50 まで)。',
    presets: [
        {
            name: '基本の例',
            text:
                '5 8\n0 1 3\n0 2 8\n1 2 2\n1 3 7\n2 3 1\n3 4 2\n4 0 4\n2 4 9',
        },
        {
            name: '一本道の輪',
            text: '5 5\n0 1 1\n1 2 1\n2 3 1\n3 4 1\n4 0 1',
        },
        {
            name: '届かない組がある',
            text: '5 5\n0 1 4\n1 2 1\n0 2 9\n3 4 2\n4 3 5',
        },
    ],
    random() {
        const n = 5;
        return Viz.randomGraph({
            n,
            m: 8,
            weighted: true,
            minW: 1,
            maxW: 15,
            loops: true,
            simple: true,
        });
    },
    parse(text) {
        return Viz.parseGraph(text, {
            maxN: 7,
            maxM: 20,
            weighted: true,
            minW: 1,
            maxW: 50,
            loops: true,
        });
    },
    run({ n, edges }, step) {
        // Build distance matrix (null = ∞)
        const d = Array.from({ length: n }, () => Array(n).fill(null));
        edges.forEach(({ u, v, w }) => {
            if (d[u][v] === null || w < d[u][v]) d[u][v] = w;
        });
        for (let i = 0; i < n; i++) d[i][i] = 0;

        // Build graph edges for view (unique minimal edges)
        const graphEdges = [];
        for (let u = 0; u < n; u++) {
            for (let v = 0; v < n; v++) {
                if (u !== v && d[u][v] !== null) graphEdges.push({ u, v, w: d[u][v] });
            }
        }

        function buildViews(curK, ui = null, uj = null) {
            const nodes = Array.from({ length: n }, (_, v) => ({
                state: (v === curK ? 'cur' : '') + ((v === ui || v === uj) ? ' active' : ''),
            }));
            const edgesView = graphEdges.map((e) => ({
                u: e.u,
                v: e.v,
                label: e.w,
                state:
                    (e.u === ui && e.v === curK) || (e.u === curK && e.v === uj)
                        ? 'now'
                        : '',
            }));
            const viewGraph = {
                type: 'graph',
                name: 'グラフ',
                directed: true,
                nodes,
                edges: edgesView,
            };

            const rows = [];
            for (let i = 0; i < n; i++) {
                const cells = [];
                for (let j = 0; j < n; j++) {
                    const val = d[i][j];
                    let cell;
                    if (i === ui && j === uj) {
                        cell = val === null ? { v: '∞', state: 'cur' } : { v: val, state: 'cur' };
                    } else if (i === curK || j === curK) {
                        cell = val === null ? { v: '∞', state: 'range' } : { v: val, state: 'range' };
                    } else {
                        cell = val === null ? '∞' : val;
                    }
                    cells.push(cell);
                }
                rows.push({ name: i, cells });
            }

            const viewTable = {
                type: 'table',
                name: 'd[i][j] (行 i から列 j へ)',
                head: Array.from({ length: n }, (_, i) => i),
                rows,
            };

            return [viewTable, viewGraph];
        }

        step(['init'], '辺のコストを表に書く。辺がない組は ∞、自分自身は 0。', buildViews());

        for (let k = 0; k < n; k++) {
            step(['k'], `k = ${k}: 頂点 ${k} を経由してよいことにする。`, buildViews(k));

            let updatedThisRound = false;
            for (let i = 0; i < n; i++) {
                const dai = d[i][k];
                if (dai === null) continue;
                for (let j = 0; j < n; j++) {
                    const dkj = d[k][j];
                    if (dkj === null) continue;
                    const sum = dai + dkj;
                    const old = d[i][j];
                    if (old === null || sum < old) {
                        d[i][j] = sum;
                        updatedThisRound = true;
                        step(
                            ['upd'],
                            `${i} → ${k} → ${j}: ${dai} + ${dkj} = ${sum} < ${
                                old === null ? '∞' : old
                            } なので、d[${i}][${j}] を ${sum} にする。`,
                            buildViews(k, i, j)
                        );
                    }
                }
            }

            if (!updatedThisRound) {
                step(['ij'], `頂点 ${k} を経由しても、短くなる組はない。`, buildViews(k));
            }
        }

        step(['end'], '全部の頂点を経由できるようになった。表が最短距離。', buildViews());
        return d;
    },
});
