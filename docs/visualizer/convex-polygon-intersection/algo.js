// docs/visualizer/convex-polygon-intersection/algo.js
Viz.define({
    inputHelp: '1 行目に「N M」、続けて A の頂点を N 行、B の頂点を M 行 (どちらも反時計回りの凸多角形、0〜12)。',
    presets: [
        {
            name: '基本の例',
            text: '4 3\n1 1\n8 1\n8 7\n1 7\n4 3\n11 5\n5 10',
        },
        {
            name: '片方が中にある',
            text: '3 4\n4 4\n7 5\n5 7\n1 1\n10 1\n10 10\n1 10',
        },
        {
            name: '交わらない',
            text: '3 3\n0 0\n3 0\n0 3\n6 6\n10 6\n6 10',
        },
    ],
    random() {
        const randPoints = (n) => {
            const pts = [];
            for (let i = 0; i < n; i++) pts.push([Viz.rand(0, 12), Viz.rand(0, 12)]);
            return pts;
        };
        const hull = (pts) => {
            pts.sort((a, b) => a[0] - b[0] || a[1] - b[1]);
            const cross = (o, a, b) => (a[0] - o[0]) * (b[1] - o[1]) - (a[1] - o[1]) * (b[0] - o[0]);
            const lower = [];
            for (const p of pts) {
                while (lower.length >= 2 && cross(lower[lower.length - 2], lower[lower.length - 1], p) <= 0)
                    lower.pop();
                lower.push(p);
            }
            const upper = [];
            for (let i = pts.length - 1; i >= 0; i--) {
                const p = pts[i];
                while (upper.length >= 2 && cross(upper[upper.length - 2], upper[upper.length - 1], p) <= 0)
                    upper.pop();
                upper.push(p);
            }
            upper.pop();
            lower.pop();
            return lower.concat(upper);
        };
        const build = () => {
            const num = Viz.rand(5, 8);
            let P = hull(randPoints(num));
            while (P.length < 3 || P.length > 6) P = hull(randPoints(num));
            return P;
        };
        const A = build();
        const B = build();
        const lines = [A.length + ' ' + B.length];
        lines.push(...A.map(p => p.join(' ')));
        lines.push(...B.map(p => p.join(' ')));
        return lines.join('\n');
    },
    parse(text) {
        const lines = text.trim().split(/\r?\n/);
        if (lines.length === 0) Viz.fail('入力がありません。');
        const [NM, ...rest] = lines;
        const [N, M] = NM.trim().split(/\s+/).map(Number);
        if (!Number.isInteger(N) || !Number.isInteger(M))
            Viz.fail('1 行目に整数「N M」を書いてください。');
        if (N < 3 || N > 6 || M < 3 || M > 6)
            Viz.fail('N, M は 3〜6 の整数でないといけません。');
        if (rest.length < N + M)
            Viz.fail('頂点が足りません。');
        const parseIntPair = (s, order) => {
            const [x, y] = s.trim().split(/\s+/).map(Number);
            if (!Number.isInteger(x) || !Number.isInteger(y))
                Viz.fail(`頂点 ${order} が整数でないといけません。`);
            if (x < 0 || x > 12 || y < 0 || y > 12)
                Viz.fail(`頂点 ${order} が 0〜12 でないといけません。`);
            return [x, y];
        };
        const A = rest.slice(0, N).map(parseIntPair);
        const B = rest.slice(N, N + M).map(parseIntPair);
        const convex = (ps, name) => {
            const cross = (o, a, b) => (a[0] - o[0]) * (b[1] - o[1]) - (a[1] - o[1]) * (b[0] - o[0]);
            for (let i = 0; i < ps.length; i++) {
                const a = ps[i];
                const b = ps[(i + 1) % ps.length];
                const c = ps[(i + 2) % ps.length];
                if (cross(a, b, c) <= 0)
                    Viz.fail(`${name} が凸多角形でないか、逆時計回りでない可能性があります。`);
            }
        };
        convex(A, 'A');
        convex(B, 'B');
        return { A, B };
    },
    run({ A, B }, step) {
        const cross = (a, b) => a[0] * b[1] - a[1] * b[0];
        const sub = (a, b) => [a[0] - b[0], a[1] - b[1]];
        const add = (a, b) => [a[0] + b[0], a[1] + b[1]];
        const mul = (a, t) => [a[0] * t, a[1] * t];
        const dist2 = (a, b) => {
            const dx = a[0] - b[0], dy = a[1] - b[1];
            return dx * dx + dy * dy;
        };
        const side = (p, a, b) => cross(sub(b, a), sub(p, a));
        const areaPoly = (poly) => {
            let a = 0;
            const n = poly.length;
            for (let i = 0; i < n; i++) {
                const p = poly[i];
                const q = poly[(i + 1) % n];
                a += cross(p, q);
            }
            return Math.abs(a) / 2;
        };
        const fmtNum = (x) => {
            let s = x.toFixed(2);
            s = s.replace(/\.?0+$/, '');
            return s === '' ? '0' : s;
        };
        const fmtAreaMsg = (x) => {
            let s = x.toFixed(2);
            s = s.replace(/\.?0+$/, '');
            return s === '' ? '0' : s;
        };

        let P = A.map(p => [...p]); // copy
        const N = A.length, M = B.length;
        const initMsg = `P = A (${N} 角形) から始める。`;

        const views = (curAddArr = [], lineParam = null) => {
            const pts = [];
            // vertices of A
            for (const p of A) pts.push({ x: p[0], y: p[1], label: '', state: 'done', group: 0 });
            // vertices of B
            for (const p of B) pts.push({ x: p[0], y: p[1], label: '', state: 'done', group: 1 });
            // vertices of P
            for (let i = 0; i < P.length; i++) {
                const p = P[i];
                let st = '';
                for (const c of curAddArr) {
                    if (dist2(p, c) < 1e-9) {
                        st = 'cur';
                        break;
                    }
                }
                pts.push({ x: p[0], y: p[1], label: '', state: st, group: 2 });
            }
            const line = lineParam
                ? { from: lineParam.from, to: lineParam.to, state: 'now' }
                : null;
            return [
                {
                    type: 'plane',
                    name: '平面',
                    points: pts,
                    lines: line ? [line] : [],
                    polygons: [
                        { points: A.map(p => [p[0], p[1]]), state: 'done', group: 0 },
                        { points: B.map(p => [p[0], p[1]]), state: 'done', group: 1 },
                    ].concat(
                        P.length >= 3
                            ? [{ points: P.map(p => [p[0], p[1]]), state: 'active', group: 2 }]
                            : []
                    ),
                },
                { type: 'list', name: 'P の頂点', items: P.map(p => `(${+p[0].toFixed(2)}, ${+p[1].toFixed(2)})`) },
            ];
        };

        step(['init'], initMsg, views());

        for (let j = 0; j < M; j++) {
            const a = B[j];
            const b = B[(j + 1) % M];
            const newP = [];
            const curAddPts = [];
            const nP = P.length;
            for (let i = 0; i < nP; i++) {
                const p = P[i];
                const q = P[(i + 1) % nP];
                const sp = side(p, a, b);
                const sq = side(q, a, b);
                if (sp >= 0) {
                    if (newP.length === 0 || dist2(p, newP[newP.length - 1]) > 1e-9)
                        newP.push(p);
                }
                if (sp * sq < 0) {
                    const dir = mul(sub(q, p), sp / (sp - sq));
                    const ip = add(p, dir);
                    curAddPts.push(ip);
                    if (newP.length === 0 || dist2(ip, newP[newP.length - 1]) > 1e-9)
                        newP.push(ip);
                }
            }
            P = newP;
            const k = P.length;
            const c = curAddPts.length;
            const lineParam = {
                from: sub(a, mul(sub(b, a), 30)),
                to: add(a, mul(sub(b, a), 30)),
            };
            if (k < 3) {
                const msg = `B の辺 ${j} → ${(j + 1) % M} の左側だけを残すと、P は空になった。`;
                step(['edge', 'keep', 'cross'], msg, views([], lineParam));
                break;
            }
            let msg = 'B の辺 ' + j + ' → ' + ((j + 1) % M) + ' の左側だけを残す。P は ' + k + ' 角形になった。';
            if (c > 0) msg += '交点が ' + c + ' 個できた。';
            step(['edge', 'keep', 'cross'], msg, views(curAddPts, lineParam));
        }

        let resMsg, areaStr, roundArea = 0;
        if (P.length < 3) {
            resMsg = '共通部分はない。面積は 0。';
            areaStr = '0';
        } else {
            const area = areaPoly(P);
            roundArea = Math.round(area * 1e6) / 1e6;
            areaStr = fmtAreaMsg(roundArea);
            resMsg = `共通部分は ${P.length} 角形で、面積は ${areaStr}。`;
        }
        step(['area'], resMsg, views());
        return roundArea;
    },
});
