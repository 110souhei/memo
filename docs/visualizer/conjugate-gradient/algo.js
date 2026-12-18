// docs/visualizer/conjugate-gradient/algo.js
// 参考: docs/visualizer/scc/algo.js
// 共役勾配法の可視化用スクリプト

Viz.define({
    // 入力形式
    inputHelp: '「a b c p q」を 1 行に。行列は a b / b c の形 (対称) で、a × c > b × b とする。右辺は (p, q)。',
    // 例
    presets: [
        {
            name: '基本の例',
            text: '3 1 2 9 8',
        },
        {
            name: '細長い谷',
            text: '10 3 1 8 5',
        },
        {
            name: '1 歩で着く',
            text: '2 0 2 6 8',
        },
        {
            name: '斜めの谷',
            text: '5 -4 5 1 8',
        },
    ],
    // ランダム入力
    random() {
        const a = Viz.rand(1, 10);
        const c = Viz.rand(1, 10);
        let b;
        while (true) {
            b = Viz.rand(-5, 5);
            if (a * c > b * b) break;
        }
        let p = Viz.rand(-20, 20);
        let q = Viz.rand(-20, 20);
        if (p === 0 && q === 0) p = 1;
        return `${a} ${b} ${c} ${p} ${q}`;
    },
    parse(text) {
        const t = Viz.intLines(text, '「a b c p q」を 1 行に書いてください (整数)');
        if (t.length !== 1 || t[0].length !== 5) Viz.fail('「a b c p q」を 1 行に書いてください (整数)');
        const [a, b, c, p, q] = t[0];
        if (a < 1 || a > 20 || c < 1 || c > 20 || Math.abs(b) > 20 || Math.abs(p) > 50 || Math.abs(q) > 50) Viz.fail('a と c は 1〜20、b は -20〜20、p と q は -50〜50 にしてください');
        if (a * c <= b * b) Viz.fail('a × c が b × b より大きくなるようにしてください');
        if (!p && !q) Viz.fail('p と q のどちらかは 0 以外にしてください');
        return { A: [[a, b], [b, c]], b: [p, q] };
    },

    run({ A, b }, step) {
        const mul = v => A.map(r => r[0] * v[0] + r[1] * v[1]), dot = (u, v) => u[0] * v[0] + u[1] * v[1];
        const add = (u, k, v) => [u[0] + k * v[0], u[1] + k * v[1]], fmt = v => Viz.fmt(v, 3), vec = v => `(${v.map(fmt).join(', ')})`;
        const [[a, h], [, c]] = A, det = a * c - h * h, s = [(b[0] * c - h * b[1]) / det, (a * b[1] - h * b[0]) / det];
        // 等高線: (y − s)^T A (y − s) = 一定 の楕円
        const mid = (a + c) / 2, rad = Math.hypot((a - c) / 2, h), th = Math.atan2(2 * h, a - c) / 2, level = dot(s, mul(s));
        const ellipse = k => Array.from({ length: 48 }, (_, i) => {
            const t = i * Math.PI / 24, u = Math.sqrt(level * k / (mid + rad)) * Math.cos(t), v = Math.sqrt(level * k / (mid - rad)) * Math.sin(t);
            return [s[0] + u * Math.cos(th) - v * Math.sin(th), s[1] + u * Math.sin(th) + v * Math.cos(th)];
        });
        const contours = [1, 0.5, 0.2, 0.05].map(ellipse), steepest = [];
        for (let t = 0, y = [0, 0]; t < 8; t++) {
            const g = add(b, -1, mul(y)), k = dot(g, g);
            if (k < 1e-12) break;
            const z = add(y, k / dot(g, mul(g)), g);
            steepest.push({ from: y, to: z, state: 'off' });
            y = z;
        }
        let x = [0, 0], r = [...b], p = [...b], rr = dot(r, r), arrow = true, moving = false;
        const path = [x], rows = [{ name: 'はじめ', v: { x: vec(x), r: vec(r), p: vec(p) } }];
        let fresh = ['x', 'r', 'p'];
        const keys = ['x', 'r', 'p', 'alpha', 'beta'];
        const views = () => {
            const len = Math.hypot(s[0], s[1]) * 0.5 / (Math.hypot(...p) || 1);
            return [
                { type: 'plane', name: 'f(x) の谷',
                    polygons: contours.map(points => ({ points, state: 'range' })),
                    lines: [...steepest, ...path.slice(1).map((q, i) => ({ from: path[i], to: q, state: moving && i === path.length - 2 ? 'now' : 'done' })), ...(arrow ? [{ from: x, to: add(x, len, p), state: 'alt' }] : [])],
                    points: [{ x: s[0], y: s[1], label: path.length > 1 && Math.hypot(x[0] - s[0], x[1] - s[1]) < 1e-9 ? '' : '解', state: 'cur' }, ...path.map((q, i) => ({ x: q[0], y: q[1], label: i === path.length - 1 ? 'x' : '', state: i === path.length - 1 ? 'active' : 'done' }))] },
                { type: 'table', name: '値', head: ['x', 'r', 'p', 'α', 'β'], rows: rows.map((o, i) => ({ name: o.name, cells: keys.map(k => o.v[k] === undefined ? null : { v: o.v[k], state: i === rows.length - 1 && fresh.includes(k) ? 'active' : '' }) })) },
            ];
        };
        const show = (at, msg, keys) => { fresh = keys; step(at, msg, views()); };
        show(['init'], `原点から始める。残差 ${vec(r)} の向きに進む。`, ['x', 'r', 'p']);
        let k = 0;
        while (k < 2 && rr > 1e-18 * (1 + dot(b, b))) {
            k++;
            const q = mul(p), pq = dot(p, q), alpha = rr / pq, o = { alpha: fmt(alpha) };
            rows.push({ name: `${k} 歩目`, v: o });
            show(['alpha'], `α = ${fmt(rr)} ÷ ${fmt(pq)} = ${fmt(alpha)}。`, ['alpha']);
            x = add(x, alpha, p);
            path.push(x);
            arrow = false;
            moving = true;
            o.x = vec(x);
            show(['step'], `向き p に α 倍だけ進み、${vec(x)} に着く。`, ['x']);
            moving = false;
            r = add(r, -alpha, q);
            const next = dot(r, r), end = k === 2 || next <= 1e-18 * (1 + dot(b, b));
            if (end) r = [0, 0];
            o.r = vec(r);
            show(['resid'], `残差は ${vec(r)}。`, ['r']);
            if (end) break;
            const beta = next / rr;
            p = add(r, beta, p);
            rr = next;
            o.beta = fmt(beta);
            o.p = vec(p);
            arrow = true;
            show(['dir'], `β = ${fmt(beta)}。前の向きを少し混ぜて、次の向きは ${vec(p)}。`, ['p', 'beta']);
        }
        show(['end'], `残差が 0 になった。${k} 歩で解 ${vec(x)} に着いた。`, []);
        return x;
    },
});
