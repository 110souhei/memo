Viz.define({
    inputHelp: '係数を定数項から順に 3〜7 個 (-50〜50 の整数。最後は最高次の係数で、0 以外)。',

    presets: [
        {
            name: '基本の例',
            text: '-6 11 -6 1',
        },
        {
            name: '1 の 6 乗根',
            text: '-1 0 0 0 0 0 1',
        },
        {
            name: '複素数の根がある',
            text: '10 -4 3 -2 1',
        },
        {
            name: '重根がある',
            text: '4 -8 5 -1',
        },
    ],

    random() {
        const N = Viz.rand(3, 5);
        const coeffs = [];
        for (let i = 0; i < N; i++) coeffs.push(Viz.rand(-6, 6));
        coeffs.push(1);
        return coeffs.join(' ');
    },

    parse(text) {
        const a = Viz.parseArray(text, { min: 3, max: 7, lo: -50, hi: 50 });
        if (a[a.length - 1] === 0) Viz.fail('最高次の係数は 0 以外にしてください');
        return a;
    },

    run(a, step) {
        const N = a.length - 1, c = a.map(v => v / a[N]), fmt = v => Viz.fmt(v, 3);
        const mul = (u, v) => [u[0] * v[0] - u[1] * v[1], u[0] * v[1] + u[1] * v[0]], sub = (u, v) => [u[0] - v[0], u[1] - v[1]];
        const div = (u, v) => { const d = v[0] ** 2 + v[1] ** 2; return [(u[0] * v[0] + u[1] * v[1]) / d, (u[1] * v[0] - u[0] * v[1]) / d]; };
        const P = z => c.reduceRight((s, k) => { const t = mul(s, z); return [t[0] + k, t[1]]; }, [0, 0]);
        const complex = ([x, y]) => { const i = fmt(Math.abs(y)); return i === '0' ? fmt(x) : `${fmt(x)} ${y < 0 ? '−' : '+'} ${i}i`; };
        const sig = v => v === 0 ? '0' : v < 1e-4 ? v.toExponential(1) : String(+v.toPrecision(3));
        const R = 1 + Math.max(...c.slice(0, N).map(Math.abs));
        let z = Array.from({ length: N }, (_, k) => [R * Math.cos(2 * Math.PI * k / N + 0.123456789), R * Math.sin(2 * Math.PI * k / N + 0.123456789)]);
        const history = [z];
        let move = null, state = 'active';
        const views = () => {
            const from = history.length > 6 ? history.length - 3 : 0, path = history.slice(from);
            return [
                { type: 'plane', name: '複素平面', fitLines: true,
                    lines: path.slice(1).flatMap((to, t) => to.map((v, k) => ({ from: path[t][k], to: v, state: t === path.length - 2 && state === 'active' ? 'alt' : 'off' }))),
                    points: z.map(([x, y], k) => ({ x, y, label: k, state })) },
                { type: 'table', name: '近似値', head: ['z', '|P(z)|', '動いた量'], rows: z.map((v, k) => ({ name: `${k}`, cells: [complex(v), sig(Math.hypot(...P(v))), move ? sig(move[k]) : null].map(v => v === null ? null : { v, state }) })) },
            ];
        };
        const iterate = () => {
            const next = z.map((u, k) => sub(u, div(P(u), z.reduce((s, v, i) => i === k ? s : mul(s, sub(u, v)), [1, 0]))));
            move = next.map((v, k) => Math.hypot(...sub(v, z[k])));
            z = next;
            history.push(z);
            return Math.max(...move);
        };
        step(['monic', 'init'], `半径 ${fmt(R)} の円の上に ${N} 個の点を置く。`, views());
        let d = Infinity, t = 0;
        while (d >= 1e-12 && t < 12) {
            d = iterate();
            t++;
            step(['eval', 'delta', 'move'], `${t} 回目: いちばん大きく動いた点の移動量は ${sig(d)}。`, views());
        }
        if (d >= 1e-12) {
            while (d >= 1e-12 && t < 400) { d = iterate(); t++; }
            step(['eval', 'delta', 'move'], `さらに ${t - 12} 回くり返した。移動量は ${sig(d)}。`, views());
        }
        state = 'done';
        step(['end'], `根が ${N} 個とも求まった。`, views());
        return z.map(v => [v[0], v[1]]).sort((u, v) => Math.abs(u[0] - v[0]) > 1e-6 ? u[0] - v[0] : u[1] - v[1]);
    },
});
