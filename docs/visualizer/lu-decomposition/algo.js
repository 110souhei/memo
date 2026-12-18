// 整数の行列式 (1 行目での展開)
const detInt = m => m.length === 1 ? m[0][0] : m[0].reduce((s, v, j) => s + (j % 2 ? -v : v) * detInt(m.slice(1).map(r => r.filter((_, k) => k !== j))), 0);

Viz.define({
    inputHelp: '1 行に A の行と右辺を続けて書く (N は 2〜4、A の値は -20〜20、右辺は -99〜99)。行列式が 0 でないものにする。',
    presets: [
        {
            name: '基本の例',
            text: '2 1 1 7\n4 3 3 19\n8 7 9 49',
        },
        {
            name: '入れ替えが要る',
            text: '0 2 1 8\n1 1 2 6\n3 1 2 11',
        },
        {
            name: '4 元',
            text: '4 -2 1 3 12\n2 5 -1 0 7\n1 1 6 -2 11\n3 0 2 7 23',
        },
    ],
    random() {
        const n = 3;
        const a = Array.from({ length: n }, () => Array(n).fill(0));
        const b = Array(n).fill(0);
        for (let i = 0; i < n; i++) {
            for (let j = 0; j < n; j++) a[i][j] = Viz.rand(-5, 9);
            b[i] = Viz.rand(-9, 20);
        }
        if (detInt(a) === 0) return this.random();
        const lines = a.map((row, i) => row.join(' ') + ' ' + b[i]);
        return lines.join('\n');
    },
    parse(text) {
        const t = Viz.intLines(text, 'A の値は -20〜20、右辺は -99〜99 の整数にしてください'), n = t.length;
        if (n < 2 || n > 4 || t.some(r => r.length !== n + 1)) Viz.fail('各行に、A の行と右辺を続けて書いてください (N 行、N + 1 個ずつ、N は 2〜4)');
        if (t.some(r => r.some((v, j) => Math.abs(v) > (j < n ? 20 : 99)))) Viz.fail('A の値は -20〜20、右辺は -99〜99 の整数にしてください');
        const a = t.map(r => r.slice(0, n)), b = t.map(r => r[n]);
        if (detInt(a) === 0) Viz.fail('行列式が 0 でない行列にしてください');
        return { a, b };
    },

    run({ a, b }, step) {
        const n = a.length, fmt = v => Viz.fmt(v, 3), br = v => v < 0 ? `(${fmt(v)})` : fmt(v), idx = a.map((_, i) => i);
        const U = a.map(r => [...r]), L = a.map((_, i) => a.map((_, j) => i === j ? 1 : j > i ? 0 : null)), perm = [...idx];
        const y = Array(n).fill(null), x = Array(n).fill(null);
        let k = -1, phase = '', cur = -1;
        const uState = (i, j) => phase === 'back' ? (i === cur ? 'range' : '') : i === k && j === k ? 'active' : phase === 'elim' && i > k ? 'range' : '';
        const lState = (i, j) => phase === 'forward' ? (i === cur ? 'range' : '') : phase === 'elim' && j === k && i > k ? 'cur' : '';
        const val = (v, i, on) => v === null ? null : { v: fmt(v), state: on && i === cur ? 'active' : 'done' };
        const mat = (name, m, st) => ({ type: 'table', name, head: idx, rows: m.map((r, i) => ({ name: `${i}`, cells: r.map((v, j) => v === null ? null : { v: fmt(v), state: st(i, j) }) })) });
        const views = () => [
            mat('U (途中)', U, uState),
            mat('L', L, lState),
            { type: 'table', name: '右辺と答え', head: ['元の行', 'P b', 'y', 'x'], rows: idx.map(i => ({ name: `${i}`, cells: [perm[i], b[perm[i]], val(y[i], i, phase === 'forward'), val(x[i], i, phase === 'back')] })) },
        ];
        step([], 'U を A、L を単位行列から始める。', views());
        for (k = 0; k < n; k++) {
            phase = 'pivot';
            let r = k;
            for (let i = k + 1; i < n; i++) if (Math.abs(U[i][k]) > Math.abs(U[r][k]) + 1e-12) r = i;
            [U[k], U[r]] = [U[r], U[k]];
            [perm[k], perm[r]] = [perm[r], perm[k]];
            for (let j = 0; j < k; j++) [L[k][j], L[r][j]] = [L[r][j], L[k][j]];
            step(['pivot'], `列 ${k}: 絶対値が一番大きいのは ${r} 行目の ${fmt(U[k][k])}。${r === k ? '入れ替えなくてよい。' : `${k} 行目と入れ替える。`}`, views());
            if (k === n - 1) break;
            const w = [];
            for (let i = k + 1; i < n; i++) {
                const q = L[i][k] = U[i][k] / U[k][k];
                for (let j = k; j < n; j++) U[i][j] -= q * U[k][j];
                U[i][k] = 0;
                w.push(fmt(q));
            }
            phase = 'elim';
            step(['elim'], `下の ${w.length} 行から、${k} 行目の ${w.join(' 倍、')} 倍を引き、倍率を L に書く。`, views());
        }
        k = -1;
        phase = 'forward';
        for (let i = 0; i < n; i++) {
            cur = i;
            y[i] = b[perm[i]];
            let s = `${y[i]}`;
            for (let j = 0; j < i; j++) { y[i] -= L[i][j] * y[j]; s += ` − ${br(L[i][j])} × ${br(y[j])}`; }
            step(['forward'], `${i} 行目: ${i ? `${s} = ${fmt(y[i])} が y の値。` : `y の値は ${s}。`}`, views());
        }
        phase = 'back';
        for (let i = n - 1; i >= 0; i--) {
            cur = i;
            let v = y[i], s = fmt(v);
            for (let j = i + 1; j < n; j++) { v -= U[i][j] * x[j]; s += ` − ${br(U[i][j])} × ${br(x[j])}`; }
            x[i] = v / U[i][i];
            step(['back'], `${i} 行目: (${s}) ÷ ${br(U[i][i])} = ${fmt(x[i])} が x の値。`, views());
        }
        return x;
    },
});
