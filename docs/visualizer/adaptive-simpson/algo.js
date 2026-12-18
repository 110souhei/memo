Viz.define({
    inputHelp: '「関数 a b 誤差」を 1 行に。関数は sin (sin x + 1)、exp (e^x)、sqrt (√x)、peak (1/(1+25x^2))、誤差は 0.1、0.01、0.001。',
    presets: [
        {
            name: '基本の例',
            text: 'peak -2 3 0.01',
        },
        {
            name: 'ゆるやかな関数',
            text: 'sin 0 6 0.01',
        },
        {
            name: '0 で急に変わる',
            text: 'sqrt 0 4 0.001',
        },
        {
            name: '粗い誤差',
            text: 'exp -2 2 0.1',
        },
    ],
    random() {
        const names = ['sin', 'exp', 'sqrt', 'peak'];
        const name = names[Viz.rand(0, names.length - 1)];
        let lo, hi;
        switch (name) {
            case 'sin': lo = -10; hi = 10; break;
            case 'exp': lo = -5; hi = 3; break;
            case 'sqrt': lo = 0; hi = 10; break;
            case 'peak': lo = -3; hi = 3; break;
        }
        const a = Viz.rand(lo, hi - 2);
        const b = a + Viz.rand(2, hi - a);
        const eps = 0.01;
        return `${name} ${a} ${b} ${eps}`;
    },
    parse(text) {
        const parts = text.trim().split(/\s+/);
        if (parts.length !== 4) {
            Viz.fail('「関数 a b 誤差」を 1 行に書いてください。');
        }
        const [name, aStr, bStr, epsStr] = parts;
        if (!['sin', 'exp', 'sqrt', 'peak'].includes(name)) {
            Viz.fail('関数は sin、exp、sqrt、peak のどれかにしてください');
        }
        const a = parseFloat(aStr), b = parseFloat(bStr), eps = parseFloat(epsStr);
        if (isNaN(a) || isNaN(b) || isNaN(eps)) {
            Viz.fail('数値を入力してください。');
        }
        if (!(eps === 0.1 || eps === 0.01 || eps === 0.001)) {
            Viz.fail('ε は 0.1、0.01、0.001 のどれかにしてください');
        }
        if (a >= b) {
            Viz.fail('a < b にしてください。');
        }
        const ranges = {
            sin: [-10, 10],
            exp: [-5, 3],
            sqrt: [0, 10],
            peak: [-3, 3],
        };
        const [lo, hi] = ranges[name];
        if (a < lo || b > hi) {
            Viz.fail(`${name} の範囲は ${lo} ≦ a < b ≦ ${hi} にしてください。`);
        }
        return { f: name, a, b, eps };
    },
    run({ f, a, b, eps }, step) {
        const fun = {
            sin: x => Math.sin(x) + 1,
            exp: x => Math.exp(x),
            sqrt: x => Math.sqrt(x),
            peak: x => 1 / (1 + 25 * x * x),
        }[f];
        const fix = (x, d) => String(Number(x.toFixed(d)) + 0);
        const fmt = x => fix(x, 4), end = x => fix(x, 3);
        const simpson = (l, r) => (r - l) / 6 * (fun(l) + 4 * fun((l + r) / 2) + fun(r));

        // [l, r] の 3 点を通る放物線の、k + 1 個の点
        const parabola = (l, r, k) => {
            const y0 = fun(l), y1 = fun((l + r) / 2), y2 = fun(r);
            return Array.from({ length: k + 1 }, (_, i) => {
                const t = 2 * i / k;
                return [l + (r - l) * i / k, y0 * (t - 1) * (t - 2) / 2 - y1 * t * (t - 2) + y2 * t * (t - 1) / 2];
            });
        };
        const chain = (pts, state) => pts.slice(1).map((p, i) => ({ from: pts[i], to: p, state }));
        const area = (l, r) => {
            const m = (l + r) / 2;
            return [[l, 0], ...parabola(l, m, 8), ...parabola(m, r, 8), [r, 0]];
        };
        const graph = chain(Array.from({ length: 121 }, (_, i) => [a + (b - a) * i / 120, fun(a + (b - a) * i / 120)]), 'use');

        const seen = new Set(), done = [], rows = [];
        let now = null, active = false, cur = [], sum = null, count = 0;
        const visit = xs => { cur = xs; xs.forEach(x => seen.add(x)); };
        const views = () => [
            {
                type: 'plane', name: 'グラフ', fitLines: true,
                polygons: [
                    ...done.map(([l, r]) => ({ points: area(l, r), state: 'done', group: 0 })),
                    ...(now && active ? [{ points: area(...now), state: 'active' }] : []),
                ],
                lines: [{ from: [a, 0], to: [b, 0], state: '' }, ...graph, ...(now ? chain(parabola(...now, 16), 'alt') : [])],
                points: [...seen].map(x => ({ x, y: fun(x), label: '', state: cur.includes(x) ? 'cur' : 'done', group: 0 })),
            },
            {
                type: 'table', name: '計算', head: ['区間', 'S', 'SL + SR', '差 D', '15 ε'],
                rows: rows.slice(-10).map((r, i, t) => ({
                    name: r.name, cells: r.cells.map(v => ({ v, state: now && i === t.length - 1 ? 'active' : '' })),
                })),
            },
            { type: 'list', name: '答えに足した和', items: sum === null ? [] : [fmt(sum)] },
        ];

        now = [a, b];
        visit([a, (a + b) / 2, b]);
        step(['whole'], `区間 [${end(a)}, ${end(b)}] を 1 つの放物線で近似すると、面積は ${fmt(simpson(a, b))}。`, views());

        const rec = (l, r, e, depth) => {
            const m = (l + r) / 2, s = simpson(l, r), half = simpson(l, m) + simpson(m, r), d = half - s;
            now = [l, r];
            visit([l, (l + m) / 2, m, (m + r) / 2, r]);
            rows.push({ name: String(rows.length + 1), cells: [`[${end(l)}, ${end(r)}]`, fmt(s), fmt(half), fmt(Math.abs(d)), fmt(15 * e)] });
            const small = Math.abs(d) <= 15 * e;
            if (small || depth === 8) {
                sum = (sum ?? 0) + half + d / 15;
                count++;
                done.push([l, r]);
                active = false;
                step(['half', 'accept'], small
                    ? `[${end(l)}, ${end(r)}]: 差は ${fmt(Math.abs(d))}。15 ε = ${fmt(15 * e)} 以下なので、ここは終わり。`
                    : `[${end(l)}, ${end(r)}]: 十分細かく分けたので、ここは終わり。`, views());
                return;
            }
            active = true;
            step(['half', 'split'], `[${end(l)}, ${end(r)}]: 差は ${fmt(Math.abs(d))}。15 ε = ${fmt(15 * e)} より大きいので、半分に分ける。`, views());
            rec(l, m, e / 2, depth + 1);
            rec(m, r, e / 2, depth + 1);
        };
        rec(a, b, eps, 0);

        now = null;
        cur = [];
        step(['end'], `${count} 個の区間に分けて、積分の値は ${fmt(sum)}。`, views());
        return sum;
    },
});
