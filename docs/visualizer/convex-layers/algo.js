Viz.define({
    inputHelp: '点「x y」を 1 行ずつ (14 個まで、0〜20)。',
    presets: [
        {
            name: '基本の例',
            text: '1 1\n18 2\n19 15\n9 19\n2 14\n6 5\n14 6\n13 13\n7 12\n10 9\n9 7',
        },
        {
            name: '格子',
            text: '0 0\n5 0\n10 0\n0 5\n5 5\n10 5\n0 10\n5 10\n10 10',
        },
        {
            name: '辺の上の点',
            text: '0 0\n8 0\n4 0\n4 6\n4 2\n2 3',
        },
    ],
    random() {
        const n = Viz.rand(5, 10);
        let pts = [];
        const set = new Set();
        while (pts.length < n) {
            const x = Viz.rand(0, 20);
            const y = Viz.rand(0, 20);
            const key = `${x},${y}`;
            if (set.has(key)) continue;
            set.add(key);
            pts.push([x, y]);
        }
        return pts.map(p => `${p[0]} ${p[1]}`).join('\n');
    },
    parse(text) {
        const pts = Viz.parsePoints(text, { min: 1, max: 14, lo: 0, hi: 20 });
        if (new Set(pts.map(p => `${p[0]},${p[1]}`)).size !== pts.length)
            Viz.fail('同じ点は 1 回だけ書いてください');
        return pts;
    },
    run(points, step) {
        const n = points.length;
        const layers = Array(n).fill(null);
        const sortedIndices = [...Array(n).keys()].sort(
            (a, b) => points[a][0] - points[b][0] || points[a][1] - points[b][1]
        );
        const finishedHulls = [];
        let layerCnt = 0;

        const sortMsg = `点を x、y の小さい順に並べる: ${sortedIndices.join(', ')}。`;
        step(['sort'], sortMsg, this._views(null, layerCnt, layers, finishedHulls, points));

        const cross = (i, j, k) => {
            const [x1, y1] = points[i];
            const [x2, y2] = points[j];
            const [x3, y3] = points[k];
            return (x2 - x1) * (y3 - y1) - (y2 - y1) * (x3 - x1);
        };
        const onSeg = (i, j, k) => {
            if (cross(i, j, k) !== 0) return false;
            const [xi, yi] = points[i];
            const [xj, yj] = points[j];
            const [xk, yk] = points[k];
            return (xk - xi) * (xk - xj) <= 0 && (yk - yi) * (yk - yj) <= 0;
        };

        function hull(ptsIdx) {
            if (ptsIdx.length === 1) return [ptsIdx[0]];
            const res = [];
            for (const v of ptsIdx) {
                while (res.length >= 2 && cross(res[res.length - 2], res[res.length - 1], v) <= 0)
                    res.pop();
                res.push(v);
            }
            const upper = [];
            for (let t = ptsIdx.length - 1; t >= 0; t--) {
                const v = ptsIdx[t];
                while (upper.length >= 2 && cross(upper[upper.length - 2], upper[upper.length - 1], v) <= 0)
                    upper.pop();
                upper.push(v);
            }
            res.pop();
            upper.pop();
            return res.concat(upper);
        }

        while (true) {
            const remaining = sortedIndices.filter(i => layers[i] === null);
            if (remaining.length === 0) break;
            const hullIdx = hull(remaining);
            const hullMsg = `残り ${remaining.length} 点の凸包の頂点は ${hullIdx.join(' → ')}。`;
            step(['hull'], hullMsg, this._views(hullIdx, layerCnt, layers, finishedHulls, points));

            const onHullSet = new Set(hullIdx);
            if (hullIdx.length >= 2) {
                for (let i = 0; i < hullIdx.length; i++) {
                    const a = hullIdx[i], b = hullIdx[(i + 1) % hullIdx.length];
                    remaining.forEach(v => {
                        if (!onHullSet.has(v) && onSeg(a, b, v)) onHullSet.add(v);
                    });
                }
            }
            const onHullArr = Array.from(onHullSet).sort((a, b) => a - b);
            const nextLayer = layerCnt + 1;
            const remainingAfter = remaining.length - onHullArr.length;
            const peelMsg =
                remainingAfter === 0
                    ? `周の上の ${onHullArr.join(', ')} を第 ${nextLayer} 層として取り除く。点がなくなった。`
                    : `周の上の ${onHullArr.join(', ')} を第 ${nextLayer} 層として取り除く。残りは ${remainingAfter} 点。`;
            onHullArr.forEach(v => (layers[v] = nextLayer));
            finishedHulls.push(hullIdx);
            layerCnt++;
            const keys = remainingAfter === 0 ? ['peel'] : ['peel', 'next'];
            step(keys, peelMsg, this._views(null, layerCnt, layers, finishedHulls, points));
        }

        step(['end'], `層は ${layerCnt} 個。`, this._views(null, layerCnt, layers, finishedHulls, points));
        return layers;
    },
    // Helper to build consistent views
    _views(currentHullIdx, currentLayerCnt, layers, finishedHulls, points) {
        const pointsView = points.map((p, i) => {
            const layer = layers[i];
            let state = '';
            let group = 0;
            if (layer !== null) {
                state = 'done';
                group = (layer - 1) % 8;
            } else if (currentHullIdx && currentHullIdx.includes(i)) {
                state = 'active';
            }
            return {
                x: p[0],
                y: p[1],
                label: String(i),
                sub: layer == null ? '' : String(layer),
                state,
                group,
            };
        });

        const polygons = [];
        const lines = [];

        finishedHulls.forEach((hullIdx, idx) => {
            if (hullIdx.length >= 3) {
                polygons.push({
                    points: hullIdx.map(id => [points[id][0], points[id][1]]),
                    state: 'done',
                    group: idx % 8,
                });
            } else if (hullIdx.length === 2) {
                const a = hullIdx[0], b = hullIdx[1];
                lines.push({
                    from: [points[a][0], points[a][1]],
                    to: [points[b][0], points[b][1]],
                    state: 'done',
                    group: idx % 8,
                });
            }
        });

        if (currentHullIdx) {
            if (currentHullIdx.length >= 3) {
                polygons.push({
                    points: currentHullIdx.map(id => [points[id][0], points[id][1]]),
                    state: 'active',
                });
            } else if (currentHullIdx.length === 2) {
                const a = currentHullIdx[0], b = currentHullIdx[1];
                lines.push({
                    from: [points[a][0], points[a][1]],
                    to: [points[b][0], points[b][1]],
                    state: 'now',
                });
            }
        }

        return [
            {
                type: 'plane',
                name: '点と層',
                points: pointsView,
                lines,
                polygons,
                fitLines: true,
            },
            {
                type: 'table',
                name: '層の番号',
                head: Array.from({ length: points.length }, (_, i) => i),
                rows: [{ name: '層', cells: layers }],
            },
        ];
    },
});
