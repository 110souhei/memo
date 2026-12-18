// docs/visualizer/circle-union-area/algo.js
Viz.define({
    inputHelp: '1 行に 1 つの円「中心の x 中心の y 半径」(6 個まで、x と y は 0〜40、半径は 1〜15)。',
    presets: [
        {
            name: '基本の例',
            text: '12 14 9\n24 16 8\n18 27 7',
        },
        {
            name: '穴が空く',
            text: '10 10 7\n22 10 7\n10 22 7\n22 22 7',
        },
        {
            name: '中に入る円',
            text: '16 16 12\n18 14 4\n30 20 8\n34 34 3',
        },
        {
            name: '離れている',
            text: '8 8 5\n28 10 6\n18 30 7',
        },
    ],
    random() {
        const n = Viz.rand(4, 5);
        const lines = [];
        for (let i = 0; i < n; i++) {
            const x = Viz.rand(8, 32);
            const y = Viz.rand(8, 32);
            const r = Viz.rand(4, 11);
            lines.push(`${x} ${y} ${r}`);
        }
        return lines.join('\n');
    },
    parse(text) {
        const a = Viz.intLines(text, '円を「x y r」の形で 1〜6 行書いてください');
        if (a.length < 1 || a.length > 6 || a.some(c => c.length !== 3)) Viz.fail('円を「x y r」の形で 1〜6 行書いてください');
        if (a.some(([x, y, r]) => x < 0 || x > 40 || y < 0 || y > 40 || r < 1 || r > 15)) Viz.fail('x と y は 0〜40、r は 1〜15 の整数にしてください');
        return a;
    },

    run(c, step) {
        const n = c.length, T = 2 * Math.PI, fmt = v => Viz.fmt(v, 2), deg = v => `${Math.round(v * 180 / Math.PI)}°`;
        const inside = (i, j) => {
            const [x, y, r] = c[i], [X, Y, R] = c[j];
            return r <= R && (x - X) ** 2 + (y - Y) ** 2 <= (R - r) ** 2 && (r < R || x !== X || y !== Y || j < i);
        };
        const dropped = c.map((_, i) => c.some((_, j) => j !== i && inside(i, j)));
        let shown = false, cur = -1, total = null;
        const info = [];                        // 円ごとの { i, open, hidden, area }
        const arc = (i, [a, b], state) => {
            const [x, y, r] = c[i], k = Math.max(1, Math.ceil((b - a) / T * 60)), res = [];
            const at = t => [x + r * Math.cos(a + (b - a) * t / k), y + r * Math.sin(a + (b - a) * t / k)];
            for (let t = 0; t < k; t++) res.push({ from: at(t), to: at(t + 1), state });
            return res;
        };
        const views = () => [
            { type: 'plane', name: '円',
                circles: c.map(([x, y, r], i) => ({ x, y, r, state: shown && dropped[i] ? 'off' : '' })),
                points: c.map(([x, y], i) => ({ x, y, label: i, state: i === cur ? 'cur' : shown && dropped[i] ? 'off' : '' })),
                lines: info.flatMap(o => [...o.hidden.flatMap(s => arc(o.i, s, 'off')), ...o.open.flatMap(s => arc(o.i, s, o.i === cur && o.area !== null ? 'now' : 'done'))]) },
            { type: 'table', name: '円ごとの和', head: ['見えている角度', '足す面積'], rows: info.map(o => ({ name: `円 ${o.i}`, cells: [o.open.map(([a, b]) => `${deg(a)}〜${deg(b)}`).join(', ') || 'なし', o.area === null ? null : fmt(o.area)].map(v => v === null ? null : { v, state: o.i === cur ? 'active' : '' }) })) },
            { type: 'list', name: '面積の合計', items: total === null ? [] : [fmt(total)] },
        ];
        shown = true;
        const bad = c.map((_, i) => i).filter(i => dropped[i]);
        step(['contain'], bad.length ? `円 ${bad.join(', ')} は、ほかの円に入っているので捨てる。` : 'ほかの円に入っている円はない。', views());
        total = 0;
        for (let i = 0; i < n; i++) {
            if (dropped[i]) continue;
            cur = i;
            const [x, y, r] = c[i], cover = [];
            for (let j = 0; j < n; j++) {
                if (j === i || dropped[j]) continue;
                const [X, Y, R] = c[j], d = Math.hypot(X - x, Y - y);
                if (d >= r + R) continue;
                const phi = Math.atan2(Y - y, X - x), al = Math.acos(Math.max(-1, Math.min(1, (r * r + d * d - R * R) / (2 * r * d))));
                const a = ((phi - al) % T + T) % T, b = a + 2 * al;
                if (b > T) cover.push([a, T], [0, b - T]);
                else cover.push([a, b]);
            }
            cover.sort((p, q) => p[0] - q[0]);
            const open = [], hidden = [];
            let z = 0;
            for (const [a, b] of cover) {
                if (a > z + 1e-12) open.push([z, a]);
                if (b > z) { hidden.push([Math.max(a, z), b]); z = b; }
            }
            if (z < T - 1e-12) open.push([z, T]);
            const o = { i, open, hidden, area: null };
            info.push(o);
            step(['each', 'cover'], `円 ${i}: ほかの円に隠れるのは合計 ${Math.round(hidden.reduce((s, [a, b]) => s + b - a, 0) * 180 / Math.PI)} 度。`, views());
            o.area = open.reduce((s, [a, b]) => s + (r * r * (b - a) + r * x * (Math.sin(b) - Math.sin(a)) - r * y * (Math.cos(b) - Math.cos(a))) / 2, 0);
            total += o.area;
            step(['arc'], open.length ? `見えている弧の分 ${fmt(o.area)} を足す。` : '見えている弧はない。', views());
        }
        cur = -1;
        step(['end'], `和集合の面積は ${fmt(total)}。`, views());
        return total;
    },
});
