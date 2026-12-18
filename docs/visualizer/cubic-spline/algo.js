// docs/visualizer/cubic-spline/algo.js
// 3 次スプ라인補間のステップ演算子

Viz.define({
    // -------------------------------------------------------------
    // 1. パーサー
    // -------------------------------------------------------------
    inputHelp: '点「x y」を x の小さい順に 1 行ずつ (3〜8 個、0〜40 の整数)。',
    presets: [
        {
            name: '基本の例',
            text: '2 8\n9 24\n16 12\n24 30\n33 18\n38 26',
        },
        {
            name: '山が 1 つ',
            text: '2 10\n8 10\n14 10\n20 32\n26 10\n32 10\n38 10',
        },
        {
            name: '3 点',
            text: '4 6\n20 30\n36 10',
        },
    ],
    random() {
        const n = Viz.rand(3, 8);
        const xs = [];
        let prev = -1;
        for (let i = 0; i < n; ++i) {
            // Ensure enough space for remaining points
            const maxForThis = 40 - (n - 1 - i);
            const x = Viz.rand(prev + 1, maxForThis);
            xs.push(x);
            prev = x;
        }
        const arr = [];
        for (let i = 0; i < n; ++i) {
            const y = Viz.rand(5, 35);
            arr.push(`${xs[i]} ${y}`);
        }
        return arr.join('\n');
    },
    parse(text) {
        const msg = '点を「x y」の形で 3〜8 行書いてください (0〜40 の整数)', a = Viz.intLines(text, msg);
        if (a.length < 3 || a.length > 8 || a.some(v => v.length !== 2 || v.some(c => c < 0 || c > 40))) Viz.fail(msg);
        if (a.some((v, i) => i && v[0] <= a[i - 1][0])) Viz.fail('x は小さい順に、全部違う値にしてください');
        return a;
    },

    run(p, step) {
        const n = p.length, fmt = v => Viz.fmt(v, 3), x = p.map(v => v[0]), y = p.map(v => v[1]);
        const h = x.slice(1).map((v, i) => v - x[i]), s = h.map((d, i) => (y[i + 1] - y[i]) / d);
        const eq = p.map(() => Array(7).fill(null)), m = Array(n).fill(null);   // eq: 前の m, 自分の m, 次の m, 右辺, c', d', m
        let fresh = [], points = [], drawn = 0, slopes = '', drawing = false;
        const value = (i, t) => {
            const a = x[i + 1] - t, b = t - x[i], w = h[i];
            return (m[i] * a ** 3 + m[i + 1] * b ** 3) / (6 * w) + (y[i] / w - m[i] * w / 6) * a + (y[i + 1] / w - m[i + 1] * w / 6) * b;
        };
        const curve = (i, state) => Array.from({ length: 16 }, (_, k) => {
            const [a, b] = [k, k + 1].map(t => x[i] + h[i] * t / 16);
            return { from: [a, value(i, a)], to: [b, value(i, b)], state };
        });
        const views = () => [
            { type: 'plane', name: '点と曲線', fitLines: true,
                points: p.map(([a, b], i) => ({ x: a, y: b, label: i, state: points.includes(i) ? 'active' : '' })),
                lines: [...h.map((_, i) => ({ from: p[i], to: p[i + 1], state: 'alt' })), ...Array.from({ length: drawn }, (_, i) => curve(i, drawing && i === drawn - 1 ? 'now' : 'done')).flat()] },
            { type: 'table', name: '連立方程式', head: ['前の m', '自分の m', '次の m', '右辺', "c'", "d'", 'm'], rows: eq.map((r, i) => ({ name: `点 ${i}`, cells: r.map((v, j) => v === null ? null : { v: fmt(v), state: fresh.includes(`${i},${j}`) ? 'active' : '' }) })) },
            { type: 'table', name: '区間', head: ['h', '平均の傾き'], rows: h.map((d, i) => ({ name: `${i}-${i + 1}`, cells: [d, fmt(s[i])].map(v => ({ v, state: slopes })) })) },
        ];
        slopes = 'active';
        step(['slope'], '区間ごとに、幅と平均の傾きを求める。', views());
        slopes = '';
        m[0] = m[n - 1] = eq[0][6] = eq[n - 1][6] = 0;
        fresh = ['0,6', `${n - 1},6`];
        for (let i = 1; i < n - 1; i++) {
            [h[i - 1], 2 * (h[i - 1] + h[i]), h[i], 6 * (s[i] - s[i - 1])].forEach((v, j) => { eq[i][j] = v; fresh.push(`${i},${j}`); });
        }
        step(['system'], `中の ${n - 2} 個の点で、傾きがつながる条件を式にする。両端の m は 0。`, views());
        for (let i = 1; i < n - 1; i++) {
            const [a, b, c, d] = eq[i], pc = i > 1 ? eq[i - 1][4] : 0, pd = i > 1 ? eq[i - 1][5] : 0, w = b - a * pc;
            eq[i][4] = i < n - 2 ? c / w : 0;
            eq[i][5] = (d - a * pd) / w;
            fresh = [`${i},4`, `${i},5`];
            points = [i];
            step(['down'], i === 1 ? `点 1 の式を ${fmt(b)} で割る。` : `点 ${i} の式から 1 つ前の m を消し、${fmt(w)} で割る。`, views());
        }
        for (let i = n - 2; i >= 1; i--) {
            m[i] = eq[i][6] = eq[i][5] - eq[i][4] * m[i + 1];
            fresh = [`${i},6`];
            points = [i];
            step(['up'], `点 ${i} の 2 階微分は ${fmt(m[i])}。`, views());
        }
        fresh = [];
        drawing = true;
        for (let i = 0; i < n - 1; i++) {
            drawn = i + 1;
            points = [i, i + 1];
            step(['curve'], `点 ${i} と点 ${i + 1} の間の 3 次式が決まった。`, views());
        }
        drawing = false;
        points = [];
        step([], '全部の点を通る、なめらかな曲線ができた。', views());
        return m;
    },
});
