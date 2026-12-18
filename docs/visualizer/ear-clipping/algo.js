Viz.define({
    inputHelp:
        '多角形の頂点「x y」を周に沿って 1 行ずつ (3〜10 個、0〜20、向きはどちらでもよい) で入力してください。',
    presets: [
        {
            name: '基本の例',
            text:
                '0 0\n10 0\n10 8\n6 4\n3 9\n0 6',
        },
        {
            name: 'くし形',
            text:
                '0 0\n12 0\n12 8\n9 3\n6 8\n3 3\n0 8',
        },
        {
            name: '凸多角形 (時計回り)',
            text:
                '0 6\n6 10\n12 6\n10 0\n2 0',
        },
    ],
    random() {
        const n = Viz.rand(7, 10);
        while (true) {
            const pts = [];
            const seen = new Set();
            while (pts.length < n) {
                const x = Viz.rand(0, 20);
                const y = Viz.rand(0, 20);
                const key = `${x},${y}`;
                if (!seen.has(key)) {
                    seen.add(key);
                    pts.push([x, y]);
                }
            }
            const center = pts.reduce((a, p) => [a[0] + p[0], a[1] + p[1]], [0, 0]).map(v => v / n);
            pts.sort((a, b) =>
                Math.atan2(a[1] - center[1], a[0] - center[0]) -
                Math.atan2(b[1] - center[1], b[0] - center[0])
            );
            // Ensure no adjacent 3 points colinear
            let bad = false;
            for (let i = 0; i < n; i++) {
                const a = pts[i];
                const b = pts[(i + 1) % n];
                const c = pts[(i + 2) % n];
                if (cross(b[0] - a[0], b[1] - a[1], c[0] - b[0], c[1] - b[1]) === 0) {
                    bad = true;
                    break;
                }
            }
            if (bad) continue;
            return pts.map(p => `${p[0]} ${p[1]}`).join('\n');
        }
    },
    parse(text) {
        const pts = Viz.parsePoints(text, { min: 3, max: 10, lo: 0, hi: 20 });
        // duplicate check
        const seen = new Set();
        for (const [x, y] of pts) {
            const key = `${x},${y}`;
            if (seen.has(key)) throw Viz.fail('同じ点は 1 回だけ書いてください');
            seen.add(key);
        }
        const n = pts.length;
        // adjacent colinear check
        for (let i = 0; i < n; i++) {
            const a = pts[i];
            const b = pts[(i + 1) % n];
            const c = pts[(i + 2) % n];
            if (cross(b[0] - a[0], b[1] - a[1], c[0] - b[0], c[1] - b[1]) === 0) {
                throw Viz.fail('となり合う 3 頂点が一直線に並ばないようにしてください');
            }
        }
        // edge intersection check
        for (let i = 0; i < n; i++) {
            const a1 = pts[i];
            const a2 = pts[(i + 1) % n];
            for (let j = i + 1; j < n; j++) {
                if (
                    j === i ||
                    (j + 1) % n === i ||
                    j === (i + 1) % n
                )
                    continue;
                const b1 = pts[j];
                const b2 = pts[(j + 1) % n];
                if (segIntersectInc(a1, a2, b1, b2)) {
                    throw Viz.fail('辺が交わらない多角形にしてください');
                }
            }
        }
        return pts;
    },
    run(pts, step) {
        const n = pts.length;
        const orig = pts.map((p, i) => ({ p, i }));
        // orient CCW
        let signedArea = 0;
        for (let i = 0; i < n; i++) {
            const a = pts[i];
            const b = pts[(i + 1) % n];
            signedArea += cross(a[0], a[1], b[0], b[1]);
        }
        const remIdx = orig.map(o => o.i);
        if (signedArea < 0) remIdx.reverse();
        const removed = Array(n).fill(false);
        const triangles = [];
        let curIdx = -1;
        let insideIdx = -1;
        function views() {
            const points = pts.map((p, i) => ({
                x: p[0],
                y: p[1],
                label: i.toString(),
                state:
                    i === curIdx ? 'cur' : removed[i] ? 'off' : i === insideIdx ? 'active' : '',
                group: 0,
            }));
            const rangePolyObj = remIdx.includes(curIdx)
                ? [
                      {
                          x: pts[remIdx[(remIdx.indexOf(curIdx) - 1 + remIdx.length) % remIdx.length]][0],
                          y: pts[remIdx[(remIdx.indexOf(curIdx) - 1 + remIdx.length) % remIdx.length]][1],
                      },
                      { x: pts[curIdx][0], y: pts[curIdx][1] },
                      {
                          x: pts[remIdx[(remIdx.indexOf(curIdx) + 1) % remIdx.length]][0],
                          y: pts[remIdx[(remIdx.indexOf(curIdx) + 1) % remIdx.length]][1],
                      },
                  ]
                : null;
            // Convert to [[x, y], ...] for polygons
            const rangePoly = rangePolyObj
                ? [
                      [rangePolyObj[0].x, rangePolyObj[0].y],
                      [rangePolyObj[1].x, rangePolyObj[1].y],
                      [rangePolyObj[2].x, rangePolyObj[2].y],
                  ]
                : null;
            return [
                {
                    type: 'plane',
                    name: '多角形',
                    points: points,
                    polygons: [
                        ...triangles.map((t, i) => ({
                            points: t.map(j => [pts[j][0], pts[j][1]]),
                            state: 'done',
                            group: i % 8,
                        })),
                        remIdx.length > 3
                            ? {
                                  points: remIdx.map(i => [pts[i][0], pts[i][1]]),
                                  state: '',
                                  group: 0,
                              }
                            : null,
                        rangePoly
                            ? {
                                  points: rangePoly,
                                  state: 'range',
                                  group: 0,
                              }
                            : null,
                    ].filter(Boolean),
                    lines: [],
                },
                {
                    type: 'list',
                    name: '三角形',
                    items: triangles.map((t, i) => ({
                        v: `${t[0]}-${t[1]}-${t[2]}`,
                        state: 'done',
                        group: i % 8,
                    })),
                    vertical: true,
                },
            ];
        }
        const orientMsg =
            signedArea > 0
                ? '頂点は反時計回りに並んでいる。'
                : '頂点が時計回りなので、逆の順にする。';
        step(['orient'], orientMsg, views());
        while (remIdx.length > 3) {
            let foundEar = false;
            for (let k = 0; k < remIdx.length; k++) {
                const vIdx = remIdx[k];
                const pIdx = remIdx[(k - 1 + remIdx.length) % remIdx.length];
                const qIdx = remIdx[(k + 1) % remIdx.length];
                curIdx = vIdx;
                insideIdx = -1;
                const dp = cross(
                    pts[vIdx][0] - pts[pIdx][0],
                    pts[vIdx][1] - pts[pIdx][1],
                    pts[qIdx][0] - pts[vIdx][0],
                    pts[qIdx][1] - pts[vIdx][1]
                );
                if (dp <= 0) {
                    step(
                        ['scan', 'convex'],
                        `頂点 ${vIdx}: ${pIdx} → ${vIdx} → ${qIdx} は右に曲がるので、耳ではない。`,
                        views()
                    );
                    continue;
                }
                let wFound = -1;
                for (const wIdx of remIdx) {
                    if (wIdx === pIdx || wIdx === vIdx || wIdx === qIdx) continue;
                    if (
                        pointInTriangle(
                            pts[wIdx],
                            pts[pIdx],
                            pts[vIdx],
                            pts[qIdx]
                        )
                    ) {
                        wFound = wIdx;
                        break;
                    }
                }
                if (wFound >= 0) {
                    insideIdx = wFound;
                    step(
                        ['scan', 'convex', 'inside'],
                        `頂点 ${vIdx}: 三角形 ${pIdx}-${vIdx}-${qIdx} の中に頂点 ${wFound} があるので、耳ではない。`,
                        views()
                    );
                    continue;
                }
                // ear
                triangles.push([pIdx, vIdx, qIdx]);
                removed[vIdx] = true;
                remIdx.splice(k, 1);
                step(
                    ['scan', 'convex', 'inside', 'clip'],
                    `頂点 ${vIdx} は耳。三角形 ${pIdx}-${vIdx}-${qIdx} を切り落とす。`,
                    views()
                );
                foundEar = true;
                break;
            }
            if (!foundEar) break;
        }
        // final triangle
        if (remIdx.length === 3) {
            const [a, b, c] = remIdx;
            triangles.push([a, b, c]);
            step(
                ['end'],
                `残った ${a}-${b}-${c} が最後の三角形。三角形は ${triangles.length} 個。`,
                views()
            );
        }
        return triangles;
    },
});

// geometry helpers
function cross(ax, ay, bx, by) {
    return ax * by - ay * bx;
}
function sign(num) {
    if (num > 0) return 1;
    if (num < 0) return -1;
    return 0;
}
function pointInTriangle(p, a, b, c) {
    const cp1 = sign(cross(b[0] - a[0], b[1] - a[1], p[0] - a[0], p[1] - a[1]));
    const cp2 = sign(cross(c[0] - b[0], c[1] - b[1], p[0] - b[0], p[1] - b[1]));
    const cp3 = sign(cross(a[0] - c[0], a[1] - c[1], p[0] - c[0], p[1] - c[1]));
    return (cp1 >= 0) && (cp2 >= 0) && (cp3 >= 0);
}
function orientation(a, b, c) {
    return cross(b[0] - a[0], b[1] - a[1], c[0] - a[0], c[1] - a[1]);
}
function onSegment(a, b, p) {
    return (
        Math.min(a[0], b[0]) <= p[0] &&
        p[0] <= Math.max(a[0], b[0]) &&
        Math.min(a[1], b[1]) <= p[1] &&
        p[1] <= Math.max(a[1], b[1])
    );
}
function segIntersectInc(a, b, c, d) {
    const o1 = orientation(a, b, c);
    const o2 = orientation(a, b, d);
    const o3 = orientation(c, d, a);
    const o4 = orientation(c, d, b);
    if (o1 === 0 && o2 === 0 && o3 === 0 && o4 === 0) {
        // colinear
        return (
            Math.max(Math.min(a[0], b[0]), Math.min(c[0], d[0])) <=
                Math.min(Math.max(a[0], b[0]), Math.max(c[0], d[0])) &&
            Math.max(Math.min(a[1], b[1]), Math.min(c[1], d[1])) <=
                Math.min(Math.max(a[1], b[1]), Math.max(c[1], d[1]))
        );
    }
    return (o1 * o2 <= 0) && (o3 * o4 <= 0);
}
