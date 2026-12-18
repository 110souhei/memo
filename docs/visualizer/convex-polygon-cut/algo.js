// docs/visualizer/convex-polygon-cut/algo.js
Viz.define({
    inputHelp:
        '1 行目に切る直線の 2 点「px py qx qy」、続けて凸多角形の頂点「x y」を反時計回りに 1 行ずつ (0〜50 の整数)。',
    presets: [
        {
            name: '基本の例',
            text: `5 10 45 35\n10 8\n30 4\n46 18\n42 38\n22 46\n6 30`
        },
        {
            name: '頂点を通る',
            text: `10 10 40 40\n10 10\n40 10\n40 40\n10 40`
        },
        {
            name: '全部残る',
            text: `2 2 48 2\n12 10\n38 12\n30 40`
        },
        {
            name: '全部消える',
            text: `48 2 2 2\n12 10\n38 12\n30 40`
        }
    ],
    random() {
        // convex hull of random points 5..45
        function convexHull(points) {
            points.sort((a, b) => a[0] - b[0] || a[1] - b[1]);
            const cross = (o, a, b) =>
                (a[0] - o[0]) * (b[1] - o[1]) -
                (a[1] - o[1]) * (b[0] - o[0]);

            const lower = [];
            for (const p of points) {
                while (
                    lower.length >= 2 &&
                    cross(lower[lower.length - 2], lower[lower.length - 1], p) <= 0
                )
                    lower.pop();
                lower.push(p);
            }
            const upper = [];
            for (let i = points.length - 1; i >= 0; i--) {
                const p = points[i];
                while (
                    upper.length >= 2 &&
                    cross(upper[upper.length - 2], upper[upper.length - 1], p) <= 0
                )
                    upper.pop();
                upper.push(p);
            }
            lower.pop();
            upper.pop();
            return lower.concat(upper);
        }

        let poly;
        while (true) {
            const pts = Array.from({ length: Viz.rand(9, 13) }, () => [
                Viz.rand(5, 45),
                Viz.rand(5, 45)
            ]);
            poly = convexHull(pts);
            if (poly.length >= 4) break;
        }

        let p = [Viz.rand(10, 40), Viz.rand(10, 40)];
        let q = [Viz.rand(10, 40), Viz.rand(10, 40)];
        while (q[0] === p[0] && q[1] === p[1]) {
            q = [Viz.rand(10, 40), Viz.rand(10, 40)];
        }

        let txt = `${p[0]} ${p[1]} ${q[0]} ${q[1]}\n`;
        for (const pt of poly) txt += `${pt[0]} ${pt[1]}\n`;
        return txt.trim();
    },
    parse(text) {
        // Handle empty input first
        if (!text.trim())
            Viz.fail(
                '1 行目は切る直線の 2 点「px py qx qy」を 0〜50 の整数で書いてください'
            );

        const lines = text.trim().split(/\r?\n/).filter(l => l.trim() !== '');

        const first = lines[0].trim().split(/\s+/).map(Number);
        if (first.length !== 4)
            Viz.fail('1 行目は切る直線の 2 点「px py qx qy」を 0〜50 の整数で書いてください');
        for (const v of first) {
            if (!Number.isInteger(v) || v < 0 || v > 50)
                Viz.fail('1 行目は切る直線の 2 点「px py qx qy」を 0〜50 の整数で書いてください');
        }
        const [px, py, qx, qy] = first;
        const p = [px, py];
        const q = [qx, qy];
        if (px === qx && py === qy) Viz.fail('P と Q は違う点にしてください');

        const rest = lines.slice(1).join('\n');
        const poly = Viz.parsePoints(rest, { min: 3, max: 10, lo: 0, hi: 50 });

        // convexity check
        const crossVec = (a, b) => a[0] * b[1] - a[1] * b[0];
        const sub = (a, b) => [a[0] - b[0], a[1] - b[1]];

        const n = poly.length;
        let ok = true;
        for (let i = 0; i < n; i++) {
            const a = poly[i];
            const b = poly[(i + 1) % n];
            const c = poly[(i + 2) % n];
            if (crossVec(sub(b, a), sub(c, b)) <= 0) ok = false;
        }
        for (let i = 0; i < n; i++) {
            const a = poly[i];
            const b = poly[(i + 1) % n];
            for (let j = 0; j < n; j++) {
                if (j === i || j === (i + 1) % n) continue;
                if (crossVec(sub(b, a), sub(poly[j], a)) <= 0) ok = false;
            }
        }
        if (!ok)
            Viz.fail('頂点は凸多角形になるように、反時計回りに書いてください');

        return { p, q, poly };
    },
    run({ p, q, poly }, step) {
        const crossVec = (a, b) => a[0] * b[1] - a[1] * b[0];
        const sub = (a, b) => [a[0] - b[0], a[1] - b[1]];

        const n = poly.length;
        const status = Array(n).fill(''); // 'active' or 'off'
        let res = [];
        let curIdx = null;
        const s = sub(q, p); // direction of line

        function intersection(A, B, P, Q) {
            const r = sub(B, A);
            const denom = crossVec(sub(Q, P), r);
            const t = -crossVec(sub(Q, P), sub(A, P)) / denom;
            return [A[0] + r[0] * t, A[1] + r[1] * t];
        }

        function areaPolygon(pts) {
            let a = 0;
            for (let i = 0; i < pts.length; i++) {
                const j = (i + 1) % pts.length;
                a += pts[i][0] * pts[j][1] - pts[j][0] * pts[i][1];
            }
            return Math.abs(a) / 2;
        }

        function views() {
            const points = [];
            for (let i = 0; i < n; i++) {
                points.push({
                    x: poly[i][0],
                    y: poly[i][1],
                    state: status[i] + (i === curIdx ? ' cur' : ''),
                    group: 0
                });
            }
            for (const pt of res) {
                points.push({ x: pt[0], y: pt[1], state: 'done', group: 0 });
            }
            const lines = [{ from: p, to: q, state: 'alt' }];
            if (curIdx !== null) {
                const A = poly[curIdx];
                const B = poly[(curIdx + 1) % n];
                lines.push({ from: A, to: B, state: 'now' });
            }
            const polygons = [{ points: poly, state: 'range' }];
            if (res.length >= 3) polygons.push({ points: res, state: 'done' });
            return [
                {
                    type: 'plane',
                    name: '平面',
                    points,
                    lines,
                    polygons
                }
            ];
        }

        step(['init'], `点 P(${p[0]}, ${p[1]}) から Q(${q[0]}, ${q[1]}) へ向かう直線で切り、左側を残す。`, views());

        for (let i = 0; i < n; i++) {
            const A = poly[i];
            const B = poly[(i + 1) % n];
            const crossA = crossVec(sub(q, p), sub(A, p));
            const crossB = crossVec(sub(q, p), sub(B, p));

            curIdx = i;
            if (crossA >= 0) status[i] = 'active';
            else status[i] = 'off';

            let keepDropMsg;
            if (crossA >= 0) {
                let sideText;
                if (crossA > 0) sideText = '正なので左側';
                else sideText = '0 なので直線の上';
                keepDropMsg = `頂点 ${i + 1}: 外積は ${crossA} で${sideText}。残す。`;
            } else {
                keepDropMsg = `頂点 ${i + 1}: 外積は ${crossA} で負なので右側。残さない。`;
            }
            step(['side', crossA >= 0 ? 'keep' : 'drop'], keepDropMsg, views());

            if (crossA >= 0) {
                res.push([...A]);
            }

            if (crossA * crossB < 0) {
                const inter = intersection(A, B, p, q);
                res.push(inter);
                const crossMsg = `頂点 ${i + 1} と ${((i + 1) % n) + 1} は直線をはさんで反対側。交点 (${inter[0].toFixed(2)}, ${inter[1].toFixed(2)}) を加える。`;
                step(['cross'], crossMsg, views());
            }
        }

        const polyArea = res.length >= 3 ? areaPolygon(res) : 0;
        const area = Number(polyArea.toFixed(3));
        step(['end'], `残る多角形の面積は ${area.toFixed(2)}。`, views());
        return area;
    }
});
