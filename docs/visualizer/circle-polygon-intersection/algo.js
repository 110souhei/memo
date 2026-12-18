// 多角形 p の辺が、隣どうしの端点のほかで交わらないか
function isSimple(p) {
    const n = p.length;
    const side = (a, b, c) => Math.sign((b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]));
    const on = (a, b, c) => !side(a, b, c) && Math.min(a[0], b[0]) <= c[0] && c[0] <= Math.max(a[0], b[0])
        && Math.min(a[1], b[1]) <= c[1] && c[1] <= Math.max(a[1], b[1]);
    for (let i = 0; i < n; i++) for (let j = i + 1; j < n; j++) {
        const a = p[i], b = p[(i + 1) % n], c = p[j], d = p[(j + 1) % n];
        if (a[0] === c[0] && a[1] === c[1]) return false;
        if (j === i + 1 || (j + 1) % n === i) {
            // 隣どうしの辺は、折り返して重なるときだけだめ
            if (j === i + 1 ? on(a, b, d) || on(c, d, a) : on(c, d, b) || on(a, b, c)) return false;
        } else if (on(a, b, c) || on(a, b, d) || on(c, d, a) || on(c, d, b)
            || side(a, b, c) * side(a, b, d) < 0 && side(c, d, a) * side(c, d, b) < 0) return false;
    }
    return true;
}

Viz.define({
    inputHelp: '1 行目に円「中心の x 中心の y 半径」、続けて多角形の頂点「x y」を周の順に 1 行ずつ (3〜8 個)。',
    presets: [
        {
            name: '基本の例',
            text: '0 0 5\n-7 -3\n4 -6\n7 2\n1 3\n-2 7',
        },
        {
            name: '円が中にある',
            text: '0 0 3\n-8 -6\n8 -6\n0 9',
        },
        {
            name: '中心が外にある',
            text: '-2 0 6\n1 -5\n9 -2\n8 5\n2 4',
        },
        {
            name: 'へこみがある',
            text: '0 0 6\n-8 -5\n8 -5\n8 6\n0 -1\n-8 6',
        },
    ],
    random() {
        for (;;) {
            const p = Array.from({ length: 6 }, (_, i) => {
                const t = (60 * i + Viz.rand(0, 40)) * Math.PI / 180, d = Viz.rand(3, 10);
                return [Math.round(d * Math.cos(t)), Math.round(d * Math.sin(t))];
            });
            if (isSimple(p)) return [`0 0 ${Viz.rand(3, 7)}`, ...p.map(q => q.join(' '))].join('\n');
        }
    },
    parse(text) {
        const lines = text.split('\n').map(l => l.trim()).filter(l => l).map(l => l.split(/\s+/));
        const ints = (l, k) => l && l.length === k && l.every(s => /^-?\d+$/.test(s));
        if (!ints(lines[0], 3)) Viz.fail('1 行目に円「x y 半径」を書いてください');
        const [x, y, r] = lines[0].map(Number);
        if (Math.abs(x) > 10 || Math.abs(y) > 10 || r < 1 || r > 10) Viz.fail('中心は -10〜10、半径は 1〜10 にしてください');
        const p = lines.slice(1).map(l => l.map(Number));
        if (p.length < 3 || p.length > 8 || lines.slice(1).some(l => !ints(l, 2)) || p.some(q => Math.abs(q[0]) > 12 || Math.abs(q[1]) > 12)) {
            Viz.fail('多角形の頂点は「x y」の形で 3〜8 行書いてください (-12〜12)');
        }
        if (!isSimple(p)) Viz.fail('辺が交わらない多角形にしてください');
        return { c: [x, y], r, p };
    },
    run({ c, r, p }, step) {
        const n = p.length, next = i => (i + 1) % n;
        const fmt = x => String(Number(x.toFixed(2)) + 0);
        const cross = (a, b) => a[0] * b[1] - a[1] * b[0], dot = (a, b) => a[0] * b[0] + a[1] * b[1];
        const at = v => [c[0] + v[0], c[1] + v[1]];
        const theta = (u, v) => Math.atan2(cross(u, v), dot(u, v));
        const rows = Array.from({ length: n }, () => [null, null, null]);
        let sum = null, cur = -1, shapes = [];
        const views = () => [
            {
                type: 'plane', name: '円と多角形',
                circles: [{ x: c[0], y: c[1], r, state: '' }],
                points: [{ x: c[0], y: c[1], label: 'O', state: 'cur' }, ...p.map((q, i) => ({ x: q[0], y: q[1], label: `${i}`, state: '' }))],
                polygons: [{ points: p, state: '' }, ...shapes],
                lines: cur < 0 ? [] : [{ from: p[cur], to: p[next(cur)], state: 'now' }],
            },
            {
                type: 'table', name: '辺ごとの符号つき面積', head: ['三角形', '扇形', '計'],
                rows: rows.map((cells, i) => ({
                    name: `${i}-${next(i)}`,
                    cells: cells.map(v => v === null ? null : { v: fmt(v), state: i === cur ? 'active' : '' }),
                })),
            },
            { type: 'list', name: '面積の和', items: sum === null ? [] : [fmt(sum)] },
        ];
        step([], `円の中心 O と ${n} 本の辺を見る。`, views());

        for (let i = 0; i < n; i++) {
            const a = [p[i][0] - c[0], p[i][1] - c[1]], b = [p[next(i)][0] - c[0], p[next(i)][1] - c[1]];
            const d = [b[0] - a[0], b[1] - a[1]], A = dot(d, d), B = dot(a, d), disc = B * B - A * (dot(a, a) - r * r);
            const q = t => [a[0] + d[0] * t, a[1] + d[1] * t];
            const lo = disc > 0 ? Math.max(0, (-B - Math.sqrt(disc)) / A) : 1, hi = disc > 0 ? Math.min(1, (-B + Math.sqrt(disc)) / A) : 0;
            let tri = 0, sec = 0;
            shapes = [];
            // 円の外を通る部分の扇形
            const sector = (u, v) => {
                const t = theta(u, v), s = Math.atan2(u[1], u[0]);
                sec += r * r * t / 2;
                shapes.push({
                    points: [c, ...Array.from({ length: 13 }, (_, k) => at([r * Math.cos(s + t * k / 12), r * Math.sin(s + t * k / 12)]))],
                    state: 'range',
                });
            };
            if (lo < hi) {
                tri = cross(q(lo), q(hi)) / 2;
                shapes.push({ points: [c, at(q(lo)), at(q(hi))], state: 'active' });
                if (lo > 0) sector(a, q(lo));
                if (hi < 1) sector(q(hi), b);
            } else sector(a, b);
            sum = (sum ?? 0) + tri + sec;
            rows[i] = [tri, sec, tri + sec];
            cur = i;
            const name = `辺 ${i}-${next(i)} は`;
            step(['each', 'cross', 'tri', 'sector'], lo >= hi ? `${name}円の外。扇形 ${fmt(sec)} を足す。`
                : lo === 0 && hi === 1 ? `${name}全部が円の中。三角形の面積 ${fmt(tri)} を足す。`
                : `${name}一部が円の中。三角形 ${fmt(tri)} と扇形 ${fmt(sec)} を足す。`, views());
        }
        cur = -1;
        shapes = [];
        step(['end'], `和の絶対値 ${fmt(Math.abs(sum))} が共通部分の面積。`, views());
        return Math.abs(sum);
    },
});
