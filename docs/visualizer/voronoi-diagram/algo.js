Viz.define({
    inputHelp: '母点「x y」を 1 行ずつ (2〜7 個、0〜20、重複なし)。',
    presets: [
        { name: '基本の例', text: '4 4\n15 3\n10 10\n18 14\n3 16\n12 18' },
        { name: '3 点', text: '4 5\n16 6\n9 16' },
        { name: '一列に並ぶ', text: '3 10\n8 10\n13 10\n18 10' },
    ],
    random() {
        const set = new Set();
        while (set.size < 6) set.add(`${Viz.rand(0, 20)} ${Viz.rand(0, 20)}`);
        return [...set].join('\n');
    },
    parse(text) {
        const pts = Viz.parsePoints(text, { min: 2, max: 7, lo: 0, hi: 20 });
        if (new Set(pts.map(String)).size < pts.length) Viz.fail('同じ点は 1 回だけ書いてください');
        return pts;
    },
    run(sites, step) {
        const N = sites.length, box = [[-3, -3], [23, -3], [23, 23], [-3, 23]];
        const cells = Array(N).fill(null), areas = Array(N).fill(null);
        let i = -1, j = -1, poly = null, touching = [], fresh = -1;
        const dist = (a, b) => Math.hypot(a[0] - b[0], a[1] - b[1]);
        const area = ps => ps.reduce((s, [x, y], k) => {
            const [u, v] = ps[(k + 1) % ps.length];
            return s + x * v - u * y;
        }, 0) / 2;
        // 点 a に b より近い側だけを残す
        const cut = (ps, a, b) => {
            const mx = (a[0] + b[0]) / 2, my = (a[1] + b[1]) / 2, out = [];
            const f = ps.map(([x, y]) => {
                const v = (x - mx) * (b[0] - a[0]) + (y - my) * (b[1] - a[1]);
                return Math.abs(v) < 1e-9 ? 0 : v;
            });
            ps.forEach((p, k) => {
                const q = ps[(k + 1) % ps.length], s = f[k], t = f[(k + 1) % ps.length];
                if (s <= 0) out.push(p);
                if (s * t < 0) out.push([p[0] + (q[0] - p[0]) * s / (s - t), p[1] + (q[1] - p[1]) * s / (s - t)]);
            });
            return out;
        };
        const lines = () => {
            if (j < 0) return [];
            const [a, b] = [sites[i], sites[j]], mx = (a[0] + b[0]) / 2, my = (a[1] + b[1]) / 2, k = 40 / dist(a, b);
            const dx = (a[1] - b[1]) * k, dy = (b[0] - a[0]) * k;
            return [{ from: [mx - dx, my - dy], to: [mx + dx, my + dy], state: 'now' }, { from: a, to: b, state: 'alt' }];
        };
        const views = () => [
            {
                type: 'plane', name: '領域',
                points: sites.map(([x, y], k) => ({ x, y, label: `${k}`, state: k === i ? 'cur' : k === j ? 'range' : '' })),
                polygons: [{ points: box, state: '' }, ...cells.flatMap((c, k) => c ? [{ points: c, state: 'done', group: k }] : []), ...(poly ? [{ points: poly, state: 'active' }] : [])],
                lines: lines(),
            },
            { type: 'table', name: '領域の面積', head: sites.map((_, k) => `${k}`), rows: [{ name: '面積', cells: areas.map((v, k) => v === null ? null : { v: v.toFixed(1), state: k === fresh ? 'active' : '' }) }] },
            { type: 'list', name: 'i に接する母点', items: [...touching] },
        ];

        for (i = 0; i < N; i++) {
            const a = sites[i];
            poly = box;
            fresh = -1;
            touching = [];
            step(['start'], `母点 ${i}: 領域を長方形全体にする。`, views());
            const others = sites.map((_, k) => k).filter(k => k !== i).sort((p, q) => dist(a, sites[p]) - dist(a, sites[q]) || p - q);
            for (j of others) {
                const before = area(poly);
                poly = cut(poly, a, sites[j]);
                step(['cut'], `母点 ${j} との垂直二等分線で切る。${before - area(poly) > 1e-9 ? '領域が小さくなった。' : '領域は変わらない。'}`, views());
            }
            j = -1;
            cells[i] = poly;
            areas[i] = area(poly);
            fresh = i;
            poly = null;
            // 領域の辺の両端が i からも k からも同じ距離なら、その辺で k と接する
            const c = cells[i], same = (p, k) => Math.abs(dist(p, a) - dist(p, sites[k])) < 1e-6;
            touching = others.filter(k => c.some((p, t) => {
                const q = c[(t + 1) % c.length];
                return dist(p, q) > 1e-6 && same(p, k) && same(q, k);
            })).sort((p, q) => p - q);
            step(['cell'], `母点 ${i} の領域は ${c.length} 角形。面積は ${areas[i].toFixed(1)}。`, views());
        }
        i = fresh = -1;
        touching = [];
        step(['end'], `${N} 個の領域で、ボロノイ図ができた。`, views());
        return cells;
    },
});
