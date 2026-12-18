Viz.define({
    inputHelp: '多角形の頂点「x y」を順に 1 行ずつ (3〜10 個、自己交差しないもの、0〜20)。調べる点は「in x y」。',

    presets: [
        {
            name: '基本の例',
            text:
                '2 2\n' +
                '12 2\n' +
                '12 8\n' +
                '7 5\n' +
                '2 12\n' +
                'in 4 4\n' +
                'in 9 7\n' +
                'in 12 5\n' +
                'in 4 10\n' +
                'in 10 10',
        },
        {
            name: '頂点の高さ',
            text:
                '0 0\n' +
                '10 4\n' +
                '0 8\n' +
                '5 4\n' +
                'in 2 4\n' +
                'in 7 4\n' +
                'in 12 4',
        },
        {
            name: '凸でない',
            text:
                '0 0\n' +
                '16 0\n' +
                '16 16\n' +
                '12 16\n' +
                '12 4\n' +
                '4 4\n' +
                '4 16\n' +
                '0 16\n' +
                'in 8 10\n' +
                'in 2 10\n' +
                'in 8 2',
        }
    ],

    random() {
        const n = 7;
        let poly;
        let attempts = 0;
        do {
            attempts++;
            const pts = [];
            for (let i = 0; i < n; i++) {
                pts.push([Viz.rand(0, 20), Viz.rand(0, 20)]);
            }
            // centroid
            let cx = 0, cy = 0;
            for (const [x, y] of pts) {
                cx += x; cy += y;
            }
            cx /= n; cy /= n;
            // sort by angle
            pts.sort((a, b) => Math.atan2(a[1] - cy, a[0] - cx) - Math.atan2(b[1] - cy, b[0] - cx));
            if (isSimplePolygon(pts) && Number(shoelace(pts)) !== 0) {
                poly = pts;
                break;
            }
            if (attempts > 200) {
                poly = pts;
                break;
            }
        } while (true);

        const q = Viz.rand(1, 5);
        const qs = [];
        for (let i = 0; i < q; i++) qs.push([Viz.rand(0, 20), Viz.rand(0, 20)]);

        const lines = [...poly.map(p => `${p[0]} ${p[1]}`), ...qs.map(p => `in ${p[0]} ${p[1]}`)];
        return lines.join('\n');
    },

    parse(text) {
        const lines = text.split('\n').map(l => l.trim()).filter(l => l);
        const poly = [];
        const qs = [];
        for (const line of lines) {
            if (line.startsWith('in ')) {
                const [_, x, y] = line.split(/\s+/);
                qs.push([parseInt(x), parseInt(y)]);
            } else {
                const [x, y] = line.split(/\s+/);
                poly.push([parseInt(x), parseInt(y)]);
            }
        }
        if (poly.length < 3 || poly.length > 10)
            Viz.fail('頂点は 3 〜 10 個で入力してください。');
        if (qs.length < 1 || qs.length > 5)
            Viz.fail('調べる点は 1 〜 5 個で入力してください。');

        for (const [x, y] of poly)
            if (x < 0 || x > 20 || y < 0 || y > 20)
                Viz.fail('頂点の座標は 0 〜 20 の整数で入力してください。');
        for (const [x, y] of qs)
            if (x < 0 || x > 20 || y < 0 || y > 20)
                Viz.fail('座標は 0〜20 にしてください');

        if (!isSimplePolygon(poly))
            Viz.fail('辺どうしが交わらない多角形にしてください');
        const area2 = Number(Math.abs(shoelace(poly)));
        if (area2 === 0)
            Viz.fail('面積が 0 にならない多角形にしてください');

        return { poly, qs, area2 };
    },

    run({ poly, qs, area2 }, step) {
        const n = poly.length;
        const outputs = [];
        const crossEdgeState = Array(n).fill('');
        let curQ = null;

        function views() {
            const lines = [];
            for (let i = 0; i < n; i++) {
                const j = (i + 1) % n;
                lines.push({
                    from: poly[i],
                    to: poly[j],
                    state: crossEdgeState[i] || '',
                });
            }
            if (curQ !== null) {
                const maxX = Math.max(...poly.map(p => p[0]));
                const rayLine = {
                    from: curQ,
                    to: [maxX + 20, curQ[1]],
                    state: 'now',
                };
                lines.push(rayLine);
            }

            const planeView = {
                type: 'plane',
                name: '平面',
                points: [
                    ...poly.map((p, idx) => ({
                        x: p[0], y: p[1],
                        label: `${idx}`,
                        state: '',
                    })),
                    { x: curQ ? curQ[0] : 0, y: curQ ? curQ[1] : 0, label: 'q', state: curQ ? 'cur' : '' },
                ],
                lines: lines,
            };

            const listView = {
                type: 'list',
                name: '答え',
                items: outputs.map(v => ({ v: v === 2 ? '内側' : v === 1 ? '辺の上' : '外側', state: 'done' })),
            };

            return [planeView, listView];
        }

        const areaMsg = area2 % 2 === 0 ? `${area2 / 2}` : `${Math.floor(area2 / 2)}.5`;
        step(['area'], `面積は ${areaMsg}。`, views());

        for (let qi = 0; qi < qs.length; qi++) {
            curQ = qs[qi];
            crossEdgeState.fill('');
            step(['query'], `点 (${curQ[0]}, ${curQ[1]}) から右へ半直線を伸ばす。`, views());
            let onEdge = false;
            let crossCnt = 0;
            for (let i = 0; i < n && !onEdge; i++) {
                const j = (i + 1) % n;
                const a = poly[i], b = poly[j];
                if (pointOnEdge(curQ, a, b)) {
                    step(['on'], `点は辺 ${i} - ${j} の上にある。`, views());
                    outputs.push(1);
                    onEdge = true;
                    break;
                }
                if (crossing(curQ, a, b)) {
                    crossEdgeState[i] = 'done';
                    crossCnt++;
                    step(['cross'], `辺 ${i} - ${j} と交わる。${crossCnt} 回目。`, views());
                }
            }
            if (!onEdge) {
                const inside = crossCnt % 2 === 1;
                const msg = `交わったのは ${crossCnt} 回で、${inside ? '奇数なので内側' : '偶数なので外側'}。`;
                step(['ans'], msg, views());
                outputs.push(inside ? 2 : 0);
            }
        }
        return { area2, ans: outputs };
    }
});

// ---------- helpers ----------
function shoelace(poly) {
    let s = 0;
    const n = poly.length;
    for (let i = 0; i < n; i++) {
        const [x1, y1] = poly[i];
        const [x2, y2] = poly[(i + 1) % n];
        s += x1 * y2 - x2 * y1;
    }
    return s;
}

function pointOnEdge(q, a, b) {
    const cross = (b[0] - a[0]) * (q[1] - a[1]) - (b[1] - a[1]) * (q[0] - a[0]);
    if (cross !== 0) return false;
    const minx = Math.min(a[0], b[0]), maxx = Math.max(a[0], b[0]);
    const miny = Math.min(a[1], b[1]), maxy = Math.max(a[1], b[1]);
    return q[0] >= minx && q[0] <= maxx && q[1] >= miny && q[1] <= maxy;
}

function crossing(q, a, b) {
    const [x, y] = q;
    const [x1, y1] = a;
    const [x2, y2] = b;
    if ((y1 > y) !== (y2 > y)) {
        const xin = x1 + (y - y1) * (x2 - x1) / (y2 - y1);
        return xin > x;
    }
    return false;
}

function isSimplePolygon(poly) {
    const n = poly.length;
    for (let i = 0; i < n; i++) {
        const a1 = poly[i];
        const a2 = poly[(i + 1) % n];
        for (let j = i + 1; j < n; j++) {
            if (j === i || (i + 1) % n === j || i === (j + 1) % n) continue;
            const b1 = poly[j];
            const b2 = poly[(j + 1) % n];
            if (segmentsIntersect(a1, a2, b1, b2)) return false;
        }
    }
    return true;
}

function segmentsIntersect(p1, p2, q1, q2) {
    function orient(a, b, c) {
        return (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]);
    }
    function onSegment(a, b, c) {
        return Math.min(a[0], b[0]) <= c[0] && c[0] <= Math.max(a[0], b[0]) &&
               Math.min(a[1], b[1]) <= c[1] && c[1] <= Math.max(a[1], b[1]);
    }
    const d1 = orient(p1, p2, q1);
    const d2 = orient(p1, p2, q2);
    const d3 = orient(q1, q2, p1);
    const d4 = orient(q1, q2, p2);

    if (((d1 > 0 && d2 < 0) || (d1 < 0 && d2 > 0)) &&
        ((d3 > 0 && d4 < 0) || (d3 < 0 && d4 > 0)))
        return true;

    if (d1 === 0 && onSegment(p1, p2, q1)) return true;
    if (d2 === 0 && onSegment(p1, p2, q2)) return true;
    if (d3 === 0 && onSegment(q1, q2, p1)) return true;
    if (d4 === 0 && onSegment(q1, q2, p2)) return true;

    return false;
}
