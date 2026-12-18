// docs/visualizer/tridiagonal-solver/algo.js
Viz.define({
    inputHelp: '1 行に 1 つの式を「a b c d」で書く (2〜8 行)。a は 1 つ前、b は自分、c は 1 つ後の変数の係数、d は右辺。|b| は |a| + |c| より大きくする。',
    presets: [
        {
            name: '基本の例',
            text: '0 4 1 6\n1 4 1 12\n1 4 1 18\n1 4 0 19',
        },
        {
            name: '負の係数',
            text: '0 3 -1 2\n-1 3 -1 1\n-1 3 -1 1\n-1 3 -1 1\n-1 3 0 2',
        },
        {
            name: '長い',
            text: '0 5 2 7\n1 6 -2 3\n2 7 3 -4\n-1 4 1 9\n3 8 2 0\n1 5 -3 12\n2 6 1 5\n-2 7 0 8',
        },
    ],
    random() {
        const N = Viz.rand(4, 7);
        const lines = [];
        for (let i = 0; i < N; i++) {
            const a = i === 0 ? 0 : Viz.rand(-3, 3);
            const c = i === N - 1 ? 0 : Viz.rand(-3, 3);
            const bMag = Math.abs(a) + Math.abs(c) + Viz.rand(1, 4);
            const b = bMag * (Viz.rand(0, 1) * 2 - 1);
            const d = Viz.rand(-15, 15);
            lines.push(`${a} ${b} ${c} ${d}`);
        }
        return lines.join('\n');
    },
    parse(text) {
        const msg = '1 行に「a b c d」を書いてください (2〜8 行、-20〜20 の整数)', t = Viz.intLines(text, msg);
        if (t.length < 2 || t.length > 8 || t.some(r => r.length !== 4 || r.some(v => Math.abs(v) > 20))) Viz.fail(msg);
        if (t[0][0] !== 0 || t[t.length - 1][2] !== 0) Viz.fail('最初の行の a と最後の行の c は 0 にしてください');
        if (t.some(([a, b, c]) => Math.abs(b) <= Math.abs(a) + Math.abs(c))) Viz.fail('どの行も |b| が |a| + |c| より大きくなるようにしてください');
        return t;
    },

    run(rows, step) {
        const n = rows.length, idx = rows.map((_, i) => i), fmt = v => Viz.fmt(v, 3), br = v => v < 0 ? `(${fmt(v)})` : fmt(v);
        const C = Array(n).fill(null), D = Array(n).fill(null), x = Array(n).fill(null), eqs = [];
        let cur = -1, phase = '';
        const state = (key, i) => {
            if (phase === 'down') return i === cur && key !== 'x' ? 'active' : i === cur - 1 && key !== 'x' ? 'range' : '';
            if (phase === 'up') {
                if (key === 'x') return i === cur ? 'active' : i === cur + 1 ? 'range' : 'done';
                return i === cur ? 'range' : '';
            }
            return key === 'x' ? 'done' : '';
        };
        const row = (name, key, t) => ({ name, cells: t.map((v, i) => v === null ? null : { v: fmt(v), state: state(key, i) }) });
        const views = () => [
            { type: 'table', name: '係数と計算した値', head: idx.map(i => i + 1), rows: [
                ...['a', 'b', 'c', 'd'].map((name, k) => ({ name, cells: rows.map((r, i) => ({ v: r[k], state: phase === 'down' && i === cur ? 'range' : '' })) })),
                row("c'", 'C', C), row("d'", 'D', D), row('x', 'x', x),
            ] },
            { type: 'list', name: '残った式', vertical: true, items: eqs },
        ];
        const eq = i => i === n - 1 ? `x${n} = ${fmt(D[i])}` : `x${i + 1} + ${br(C[i])} x${i + 2} = ${fmt(D[i])}`;
        phase = 'down';
        for (let i = 0; i < n; i++) {
            const [a, b, c, d] = rows[i], w = i ? b - a * C[i - 1] : b;
            C[i] = c / w || 0;
            D[i] = (d - (i ? a * D[i - 1] : 0)) / w || 0;
            cur = i;
            eqs.push(eq(i));
            if (i === 0) step(['first'], `1 行目を ${b} で割る。`, views());
            else step(['down', 'ratio'], `${i + 1} 行目から x${i} を消す。w = ${b} − ${br(a)} × ${br(C[i - 1])} = ${fmt(w)} で割る。`, views());
        }
        phase = 'up';
        for (let i = n - 1; i >= 0; i--) {
            cur = i;
            x[i] = i === n - 1 ? D[i] : D[i] - C[i] * x[i + 1];
            if (i === n - 1) step(['last'], `x${n} = ${fmt(x[i])} が決まった。`, views());
            else step(['up'], `x${i + 1} = ${fmt(D[i])} − ${br(C[i])} × ${br(x[i + 1])} = ${fmt(x[i])}。`, views());
        }
        phase = '';
        step([], `答えは ${x.map(fmt).join(', ')}。`, views());
        return x;
    },
});
