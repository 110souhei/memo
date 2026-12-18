Viz.define({
    inputHelp: '1 行目に「N M」、続けて A の頂点を N 行、B の頂点を M 行 (どちらも反時計回りの凸多角形、座標は -6〜6)。',
    presets: [
        {
            name: '基本の例',
            text: '3 4\n0 0\n4 1\n1 3\n-2 -1\n0 -2\n1 0\n-1 1',
        },
        {
            name: '同じ向きの辺',
            text: '4 3\n0 0\n2 0\n2 2\n0 2\n0 0\n2 1\n0 1',
        },
        {
            name: '正方形どうし',
            text: '4 4\n0 0\n1 0\n1 1\n0 1\n-3 -3\n-1 -3\n-1 -1\n-3 -1',
        },
    ],
    random() {
        function cross(o, a, b) { return (a[0] - o[0]) * (b[1] - o[1]) - (a[1] - o[1]) * (b[0] - o[0]); }
        function convexHull(points) {
            const pts = points.slice().sort((p, q) => p[0] === q[0] ? p[1] - q[1] : p[0] - q[0]);
            const lower = [];
            for (const p of pts) {
                while (lower.length >= 2 && cross(lower[lower.length - 2], lower[lower.length - 1], p) <= 0) lower.pop();
                lower.push(p);
            }
            const upper = [];
            for (let i = pts.length - 1; i >= 0; --i) {
                const p = pts[i];
                while (upper.length >= 2 && cross(upper[upper.length - 2], upper[upper.length - 1], p) <= 0) upper.pop();
                upper.push(p);
            }
            lower.pop(); upper.pop();
            return lower.concat(upper);
        }
        function genPoly(maxVertices) {
            let hull;
            while (true) {
                const cnt = Viz.rand(3, maxVertices);
                const pts = Array.from({ length: cnt }, () => [Viz.rand(-5, 5), Viz.rand(-5, 5)]);
                hull = convexHull(pts);
                if (hull.length >= 3 && hull.length <= maxVertices) break;
            }
            return hull;
        }
        const hullA = genPoly(6);
        const hullB = genPoly(6);
        const lines = [];
        lines.push(`${hullA.length} ${hullB.length}`);
        hullA.forEach(p => lines.push(`${p[0]} ${p[1]}`));
        hullB.forEach(p => lines.push(`${p[0]} ${p[1]}`));
        return lines.join('\n');
    },
    parse(text) {
        const lines = text.trim().split(/\n/);
        const [N, M] = lines[0].trim().split(/\s+/).map(Number);
        if (!Number.isInteger(N) || !Number.isInteger(M)) {
            Viz.fail('先頭行に整数 N M を書いてください');
        }
        if (N < 3 || M < 3 || N > 6 || M > 6) {
            Viz.fail('N,M は 3〜6 の整数です');
        }
        if (lines.length < 1 + N + M) {
            Viz.fail(`頂点が足りません (${lines.length - 1} 行目まであります)`);
        }
        function readPoly(offset, count) {
            const poly = [];
            for (let i = 0; i < count; ++i) {
                const [x, y] = lines[offset + i].trim().split(/\s+/).map(Number);
                if (!Number.isInteger(x) || !Number.isInteger(y)) {
                    Viz.fail(`頂点 ${i} が整数ではありません`);
                }
                if (x < -6 || x > 6 || y < -6 || y > 6) {
                    Viz.fail(`頂点 ${i} の座標は -6〜6 の範囲で`);
                }
                poly.push([x, y]);
            }
            // convexity check
            for (let i = 0; i < count; ++i) {
                const a = poly[i];
                const b = poly[(i + 1) % count];
                const c = poly[(i + 2) % count];
                const cross = (b[0] - a[0]) * (c[1] - b[1]) - (b[1] - a[1]) * (c[0] - b[0]);
                if (cross <= 0) Viz.fail(`頂点 ${i} の3点が凸でない`);
            }
            return poly;
        }
        const A = readPoly(1, N);
        const B = readPoly(1 + N, M);
        return { A, B };
    },
    run({ A, B }, step) {
        // rotate to lowest vertex
        function lowestVertex(poly) {
            let idx = 0;
            for (let i = 1; i < poly.length; ++i) {
                if (
                    poly[i][1] < poly[idx][1] ||
                    (poly[i][1] === poly[idx][1] && poly[i][0] < poly[idx][0])
                ) idx = i;
            }
            return idx;
        }
        const rotA = lowestVertex(A), rotB = lowestVertex(B);
        const Arot = A.slice(rotA).concat(A.slice(0, rotA));
        const Broad = B.slice(rotB).concat(B.slice(0, rotB));

        const eA = [], eB = [];
        const N = Arot.length, M = Broad.length;
        for (let i = 0; i < N; ++i) {
            const a = Arot[i];
            const b = Arot[(i + 1) % N];
            eA.push([b[0] - a[0], b[1] - a[1]]);
        }
        for (let i = 0; i < M; ++i) {
            const a = Broad[i];
            const b = Broad[(i + 1) % M];
            eB.push([b[0] - a[0], b[1] - a[1]]);
        }

        const cross = (x1, y1, x2, y2) => x1 * y2 - y1 * x2;

        let i = 0, j = 0;
        const sumVerts = [];
        let cur = [Arot[0][0] + Broad[0][0], Arot[0][1] + Broad[0][1]];
        sumVerts.push(cur.slice());
        let lastEdgeIndex = -1;

        let started = false, finished = false;
        function views() {
            const lines = sumVerts.length >= 2
                ? sumVerts.slice(0, -1).map((p, k) => {
                    const pk = sumVerts[k], pk1 = sumVerts[k + 1];
                    const state = (k === lastEdgeIndex && lastEdgeIndex >= 0 && lastEdgeIndex < sumVerts.length - 1) ? 'use now' : 'use';
                    return { from: [pk[0], pk[1]], to: [pk1[0], pk1[1]], state, group: 2 };
                })
                : [];
            const points = [];
            for (let idx = 0; idx < Arot.length; ++idx) {
                points.push({ x: Arot[idx][0], y: Arot[idx][1], label: `a${idx}`, state: 'done', group: 0 });
            }
            for (let idx = 0; idx < Broad.length; ++idx) {
                points.push({ x: Broad[idx][0], y: Broad[idx][1], label: `b${idx}`, state: 'done', group: 1 });
            }
            const shown = started ? sumVerts : [];
            shown.forEach(p => points.push({ x: p[0], y: p[1], state: 'active', group: 2 }));
            if (i < N) points.push({ x: Arot[i][0], y: Arot[i][1], state: 'cur', group: 0 });
            if (j < M) points.push({ x: Broad[j][0], y: Broad[j][1], state: 'cur', group: 1 });
            const listItems = shown.slice(0, finished || i + j < N + M ? undefined : -1).map(p => ({ v: `(${p[0]}, ${p[1]})` }));
            const polygons = [
                { points: Arot.map(p => [p[0], p[1]]), state: 'done', group: 0 },
                { points: Broad.map(p => [p[0], p[1]]), state: 'done', group: 1 },
            ];
            if (finished) polygons.push({ points: sumVerts.map(p => [p[0], p[1]]), state: 'done', group: 2 });
            return [
                {
                    type: 'plane',
                    name: 'A, B と A + B',
                    points,
                    lines,
                    polygons,
                },
                {
                    type: 'list',
                    name: '和の頂点',
                    items: listItems,
                },
            ];
        }

        const startMsg = `A の一番下は (${Arot[0][0]}, ${Arot[0][1]})、B の一番下は (${Broad[0][0]}, ${Broad[0][1]})。そこから反時計回りに辺を並べる。`;
        step(['start'], startMsg, views());
        started = true;
        const firstMsg = `和の最初の頂点は (${cur[0]}, ${cur[1]})。`;
        step(['first'], firstMsg, views());

        while (i < N || j < M) {
            if (j === M) {
                const e = eA[i];
                cur = [cur[0] + e[0], cur[1] + e[1]];
                sumVerts.push(cur.slice());
                i++;
                lastEdgeIndex = sumVerts.length - 2;
                const msg = `B の辺は使い切った。A の辺 (${e[0]}, ${e[1]}) を足して (${cur[0]}, ${cur[1]}) へ。`;
                step(['pick'], msg, views());
            } else if (i === N) {
                const e = eB[j];
                cur = [cur[0] + e[0], cur[1] + e[1]];
                sumVerts.push(cur.slice());
                j++;
                lastEdgeIndex = sumVerts.length - 2;
                const msg = `A の辺は使い切った。B の辺 (${e[0]}, ${e[1]}) を足して (${cur[0]}, ${cur[1]}) へ。`;
                step(['pick'], msg, views());
            } else {
                const e = eA[i];
                const f = eB[j];
                const c = cross(e[0], e[1], f[0], f[1]);
                if (c > 0) {
                    cur = [cur[0] + e[0], cur[1] + e[1]];
                    sumVerts.push(cur.slice());
                    i++;
                    lastEdgeIndex = sumVerts.length - 2;
                    const msg = `A の辺 (${e[0]}, ${e[1]}) の方が偏角が小さい。足して (${cur[0]}, ${cur[1]}) へ。`;
                    step(['pick'], msg, views());
                } else if (c < 0) {
                    cur = [cur[0] + f[0], cur[1] + f[1]];
                    sumVerts.push(cur.slice());
                    j++;
                    lastEdgeIndex = sumVerts.length - 2;
                    const msg = `B の辺 (${f[0]}, ${f[1]}) の方が偏角が小さい。足して (${cur[0]}, ${cur[1]}) へ。`;
                    step(['pick'], msg, views());
                } else {
                    cur = [cur[0] + e[0] + f[0], cur[1] + e[1] + f[1]];
                    sumVerts.push(cur.slice());
                    i++; j++;
                    lastEdgeIndex = sumVerts.length - 2;
                    const msg = `A と B の辺が同じ向き。両方を足して (${cur[0]}, ${cur[1]}) へ。`;
                    step(['pick'], msg, views());
                }
            }
        }

        // remove duplicate last vertex
        sumVerts.pop();
        finished = true;

        const endMsg = `A + B は ${sumVerts.length} 角形。`;
        step(['end'], endMsg, views());

        return sumVerts;
    },
});
