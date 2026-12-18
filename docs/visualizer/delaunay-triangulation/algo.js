Viz.define({
    inputHelp: '点「x y」を 1 行ずつ (3〜10 個、0〜20、重複なし)。',
    presets: [
        {
            name: '基本の例',
            text: '3 4\n16 2\n10 9\n18 13\n5 15\n12 18\n2 10',
        },
        {
            name: '凸な位置',
            text: '5 1\n14 2\n19 9\n15 17\n6 18\n1 10',
        },
        {
            name: '格子',
            text: '2 2\n10 2\n18 2\n2 12\n10 12\n18 12',
        },
    ],
    random() {
        const n = 8;
        const seen = new Set();
        const points = [];
        while (points.length < n) {
            const x = Viz.rand(0, 20);
            const y = Viz.rand(0, 20);
            const key = `${x},${y}`;
            if (!seen.has(key)) {
                seen.add(key);
                points.push([x, y]);
            }
        }
        return points.map(p => `${p[0]} ${p[1]}`).join('\n');
    },
    parse(text) {
        const pts = Viz.parsePoints(text, {
            min: 3,
            max: 10,
            lo: 0,
            hi: 20,
        });
        const seen = new Set(pts.map(p => `${p[0]},${p[1]}`));
        if (seen.size !== pts.length) {
            Viz.fail('同じ点は 1 回だけ書いてください');
        }
        const n = pts.length;
        let collinear = true;
        for (let i = 0; i < n && collinear; i++) {
            for (let j = i + 1; j < n && collinear; j++) {
                for (let k = j + 1; k < n; k++) {
                    const [x1, y1] = pts[i];
                    const [x2, y2] = pts[j];
                    const [x3, y3] = pts[k];
                    if ((x2 - x1) * (y3 - y1) - (y2 - y1) * (x3 - x1) !== 0) {
                        collinear = false;
                        break;
                    }
                }
            }
        }
        if (collinear) {
            Viz.fail('全部の点が 1 直線上にあると三角形ができません');
        }
        return pts;
    },
    run(pts, step) {
        const n = pts.length, M = 3000000;
        const all = [...pts, [-M, -M], [M, -M], [0, M]], big = all.map(([x, y]) => [BigInt(x), BigInt(y)]);
        const cross = (a, b, c) => (big[b][0] - big[a][0]) * (big[c][1] - big[a][1]) - (big[b][1] - big[a][1]) * (big[c][0] - big[a][0]);
        // 反時計回りの三角形 a, b, c の外接円の中に点 p があるか
        const inside = ([a, b, c], p) => {
            const [A, B, C] = [a, b, c].map(v => {
                const x = big[v][0] - big[p][0], y = big[v][1] - big[p][1];
                return [x, y, x * x + y * y];
            });
            return A[0] * (B[1] * C[2] - B[2] * C[1]) - A[1] * (B[0] * C[2] - B[2] * C[0]) + A[2] * (B[0] * C[1] - B[1] * C[0]) > 0n;
        };
        const circle = t => {
            const [[ax, ay], [bx, by], [cx, cy]] = t.map(v => all[v]);
            const d = 2 * ((bx - ax) * (cy - ay) - (by - ay) * (cx - ax));
            const b = (bx - ax) ** 2 + (by - ay) ** 2, c = (cx - ax) ** 2 + (cy - ay) ** 2;
            const x = ((cy - ay) * b - (by - ay) * c) / d, y = ((bx - ax) * c - (cx - ax) * b) / d;
            return { x: ax + x, y: ay + y, r: Math.hypot(x, y), state: 'range' };
        };
        const real = t => t.every(v => v < n), key = t => [...t].sort((a, b) => a - b);

        let tris = [[n, n + 1, n + 2]], bad = [], fresh = [], cur = -1, added = 0, finished = false;
        const views = () => {
            const state = t => finished || fresh.includes(t) ? 'done' : bad.includes(t) ? 'active' : '';
            const shown = tris.filter(real), rays = new Set();
            for (const t of tris) for (const a of t) for (const o of t) if (a < n && o >= n) rays.add(`${a},${o}`);
            return [
                {
                    type: 'plane', name: '三角形',
                    points: pts.map(([x, y], i) => ({ x, y, label: `${i}`, state: i === cur ? 'cur' : i < added ? 'done' : '' })),
                    polygons: shown.map(t => ({ points: t.map(v => all[v]), state: state(t), group: 0 })),
                    // 外枠につながる辺は、向きだけがわかるように短く描く
                    lines: [...rays].map(s => {
                        const [a, o] = s.split(',').map(v => all[v]), d = Math.hypot(o[0] - a[0], o[1] - a[1]);
                        return { from: a, to: [a[0] + (o[0] - a[0]) / d * 6, a[1] + (o[1] - a[1]) / d * 6], state: 'skip' };
                    }),
                    circles: bad.filter(real).map(circle),
                },
                {
                    type: 'list', name: '三角形', vertical: true,
                    items: shown.map(t => ({ k: key(t), state: finished ? '' : state(t) === 'done' || state(t) === 'active' ? 'active' : '' }))
                        .sort((a, b) => a.k[0] - b.k[0] || a.k[1] - b.k[1] || a.k[2] - b.k[2]).map(t => ({ v: t.k.join(', '), state: t.state })),
                },
            ];
        };
        step(['init'], '全部の点を囲む外枠の三角形を置く。', views());

        for (let p = 0; p < n; p++) {
            cur = p;
            fresh = [];
            bad = tris.filter(t => inside(t, p));
            const outer = bad.filter(t => !real(t)).length;
            step(['bad'], `点 ${p}: 外接円の中に点 ${p} が入る三角形は ${bad.length} 個 (うち外枠につながるものが ${outer} 個)。これを消す。`, views());
            const edges = bad.flatMap(([a, b, c]) => [[a, b], [b, c], [c, a]]);
            const border = edges.filter(([u, v]) => !edges.some(e => e[0] === v && e[1] === u));
            fresh = border.filter(([u, v]) => cross(u, v, p) !== 0n).map(([u, v]) => [u, v, p]);
            tris = tris.filter(t => !bad.includes(t)).concat(fresh);
            bad = [];
            added = p + 1;
            step(['fill'], `穴の縁の辺 ${border.length} 本と点 ${p} を結んで、三角形を ${fresh.length} 個作る。`, views());
        }
        tris = tris.filter(real);
        cur = -1;
        finished = true;
        step(['end'], `外枠につながる三角形を消す。残った ${tris.length} 個がドロネー三角形分割。`, views());
        return tris.map(key).sort((a, b) => a[0] - b[0] || a[1] - b[1] || a[2] - b[2]);
    },
});
