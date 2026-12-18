Viz.define({
    inputHelp: '凸多角形の頂点「x y」を反時計回りに 1 行ずつ (3〜12 個、0〜40)。',

    presets: [
        {
            name: '基本の例',
            text: '10 2\n25 4\n34 14\n32 28\n20 36\n6 30\n2 16',
        },
        {
            name: '細長い',
            text: '0 10\n30 0\n40 4\n10 14',
        },
        {
            name: '正方形に近い',
            text: '5 5\n25 5\n25 25\n5 25',
        },
    ],

    random() {
        // generate 9 random points, take convex hull until size >= 3
        const convexHull = (pts) => {
            const cross = (a, b, c) =>
                (b[0] - a[0]) * (c[1] - a[1]) -
                (b[1] - a[1]) * (c[0] - a[0]);

            // sort by x then y
            const sorted = pts.slice().sort((p, q) =>
                p[0] === q[0] ? p[1] - q[1] : p[0] - q[0]
            );

            const lower = [];
            for (const p of sorted) {
                while (
                    lower.length >= 2 &&
                    cross(lower[lower.length - 2], lower[lower.length - 1], p) <= 0
                )
                    lower.pop();
                lower.push(p);
            }

            const upper = [];
            for (let i = sorted.length - 1; i >= 0; i--) {
                const p = sorted[i];
                while (
                    upper.length >= 2 &&
                    cross(upper[upper.length - 2], upper[upper.length - 1], p) <= 0
                )
                    upper.pop();
                upper.push(p);
            }

            // concatenate, minus duplicate endpoints
            lower.pop();
            upper.pop();
            return lower.concat(upper);
        };

        while (true) {
            const pts = Array.from({ length: 9 }, () => [
                Viz.rand(0, 40),
                Viz.rand(0, 40),
            ]);
            const hull = convexHull(pts);
            if (hull.length >= 3) {
                return hull.map((p) => `${p[0]} ${p[1]}`).join('\n');
            }
        }
    },

    parse(text) {
        const points = Viz.parsePoints(text, { min: 3, max: 12, lo: 0, hi: 40 });

        const n = points.length;
        const cross = (i, j, k) => {
            const [xi, yi] = points[i];
            const [xj, yj] = points[j];
            const [xk, yk] = points[k];
            return (xj - xi) * (yk - yi) - (yj - yi) * (xk - xi);
        };

        for (let i = 0; i < n; i++) {
            if (cross(i, (i + 1) % n, (i + 2) % n) <= 0) {
                Viz.fail(
                    '反時計回りの凸多角形にしてください (3 点が一直線に並ばないこと)'
                );
            }
        }

        return points;
    },

    run(points, step) {
        const n = points.length;

        // find starting indices by min y then x, and max y then x
        let i0 = 0,
            j0 = 0;
        for (let i = 1; i < n; i++) {
            const [xi, yi] = points[i];
            const [x0, y0] = points[i0];
            if (yi < y0 || (yi === y0 && xi < x0)) i0 = i;

            const [xj, yj] = points[j0];
            if (yi > yj || (yi === yj && xi > xj)) j0 = i;
        }

        let i = i0,
            j = j0;
        let bestDistSq = 0;
        let bestI = null,
            bestJ = null;

        const distSq = (a, b) => {
            const dx = a[0] - b[0];
            const dy = a[1] - b[1];
            return dx * dx + dy * dy;
        };

        const edgeCross = (ii, jj) => {
            const i1 = (ii + 1) % n;
            const j1 = (jj + 1) % n;
            const ux = points[i1][0] - points[ii][0];
            const uy = points[i1][1] - points[ii][1];
            const vx = points[j1][0] - points[jj][0];
            const vy = points[j1][1] - points[jj][1];
            return ux * vy - uy * vx;
        };

        function views() {
            const pointsObjs = points.map((p, idx) => ({
                x: p[0],
                y: p[1],
                label: idx,
                state: idx === i || idx === j ? 'cur' : '',
                group: 0,
            }));

            const lines = [];

            // active segment
            lines.push({
                from: points[i],
                to: points[j],
                state: 'active',
                group: 0,
            });

            // best segment if found
            if (bestI !== null) {
                lines.push({
                    from: points[bestI],
                    to: points[bestJ],
                    state: 'done',
                    group: 0,
                });
            }

            // current edges
            const i1 = (i + 1) % n;
            const j1 = (j + 1) % n;
            lines.push({
                from: points[i],
                to: points[i1],
                state: 'now',
                group: 0,
            });
            lines.push({
                from: points[j],
                to: points[j1],
                state: 'now',
                group: 0,
            });

            const plane = {
                type: 'plane',
                name: '凸多角形',
                points: pointsObjs,
                lines: lines,
                polygons: [{ points: points, state: '', group: 0 }],
            };

            const list = {
                type: 'list',
                name: '最大の距離の 2 乗',
                items: [bestDistSq],
            };

            return [plane, list];
        }

        // initial step
        step(
            ['init'],
            `i = ${i0} (y が最小)、j = ${j0} (y が最大) から始める。`,
            views()
        );

        while (true) {
            // distance step
            const d = distSq(points[i], points[j]);
            const improved = d > bestDistSq;
            if (improved) {
                bestDistSq = d;
                bestI = i;
                bestJ = j;
            }
            const head = `点 ${i} と点 ${j} の距離の 2 乗は ${d}${improved ? '。いままでで最大' : ''}。`;

            // turn step
            const oldI = i,
                oldJ = j;
            const c = edgeCross(oldI, oldJ);
            const i1o = (oldI + 1) % n;
            const j1o = (oldJ + 1) % n;
            const moved = c < 0 ? 'i' : 'j';
            step(
                ['loop', 'dist', 'turn'],
                head + `辺 ${oldI} → ${i1o} と辺 ${oldJ} → ${j1o} の外積は ${c} なので、${moved} を進める。`,
                views()
            );
            if (c < 0) i = i1o;
            else j = j1o;

            if (i === i0 && j === j0) break;
        }

        const sqrtVal = Math.sqrt(bestDistSq).toFixed(3);
        step(
            ['end'],
            `直径は点 ${bestI} と点 ${bestJ} の間で、距離は ${sqrtVal} (2 乗で ${bestDistSq})。`,
            views()
        );

        return bestDistSq;
    },
});
