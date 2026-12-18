Viz.define({
    inputHelp: 'A の行に続けて B の行を書く。大きさは 2 × 2 か 4 × 4 (値は -9〜9)。',
    presets: [
        { name: '2 × 2', text: '1 2\n3 4\n5 6\n7 8' },
        { name: '4 × 4', text: '1 2 0 1\n3 1 2 0\n0 1 1 2\n2 0 1 1\n1 0 2 1\n0 1 1 3\n2 1 0 1\n1 2 1 0' },
        { name: '負の数', text: '2 -1\n0 3\n-4 1\n5 -2' },
    ],
    random() {
        const n = Viz.rand(0, 1) ? 4 : 2;
        return Array.from({ length: 2 * n }, () => Viz.randomArray(n, -3, 5)).join('\n');
    },
    parse(text) {
        const t = Viz.intLines(text, '値は -9〜9 の整数にしてください'), n = t.length / 2;
        if ((n !== 2 && n !== 4) || t.some(r => r.length !== n)) Viz.fail('A と B を、どちらも 2 × 2 か 4 × 4 で書いてください (A の行、続けて B の行)');
        if (t.some(r => r.some(v => Math.abs(v) > 9))) Viz.fail('値は -9〜9 の整数にしてください');
        return { a: t.slice(0, n), b: t.slice(n) };
    },

    run({ a, b }, step) {
        const n = a.length, h = n / 2, idx = Array.from({ length: h }, (_, i) => i), all = a.map((_, i) => i);
        // 積 M1〜M7 と C の 4 ブロックの式。A11 などは [行, 列]、数は符号
        const M = [
            ['(A11 + A22)(B11 + B22)', [[1, 0, 0], [1, 1, 1]], [[1, 0, 0], [1, 1, 1]]],
            ['(A21 + A22) B11', [[1, 1, 0], [1, 1, 1]], [[1, 0, 0]]],
            ['A11 (B12 − B22)', [[1, 0, 0]], [[1, 0, 1], [-1, 1, 1]]],
            ['A22 (B21 − B11)', [[1, 1, 1]], [[1, 1, 0], [-1, 0, 0]]],
            ['(A11 + A12) B22', [[1, 0, 0], [1, 0, 1]], [[1, 1, 1]]],
            ['(A21 − A11)(B11 + B12)', [[1, 1, 0], [-1, 0, 0]], [[1, 0, 0], [1, 0, 1]]],
            ['(A12 − A22)(B21 + B22)', [[1, 0, 1], [-1, 1, 1]], [[1, 1, 0], [1, 1, 1]]],
        ];
        const R = [
            ['c11', 'C11', 'M1 + M4 − M5 + M7', [[1, 0], [1, 3], [-1, 4], [1, 6]]],
            ['c12', 'C12', 'M3 + M5', [[1, 2], [1, 4]]],
            ['c21', 'C21', 'M2 + M4', [[1, 1], [1, 3]]],
            ['c22', 'C22', 'M1 − M2 + M3 + M6', [[1, 0], [-1, 1], [1, 2], [1, 5]]],
        ];
        const prod = Array(7).fill(null), C = a.map(() => Array(n).fill(null));
        let useA = [], useB = [], curM = -1, useM = [], curC = -1, filled = 0;
        const block = (i, j) => (i >= h ? 2 : 0) + (j >= h ? 1 : 0), inUse = (u, i, j) => u.some(([, p, q]) => 2 * p + q === block(i, j));
        const cState = (i, j) => C[i][j] === null ? null : { v: C[i][j], state: block(i, j) === curC ? 'active' : 'done' };
        const views = () => [
            { type: 'table', name: 'A × B = C', head: [...all.map(j => j ? '' : 'A'), '', ...all.map(j => j ? '' : 'B'), '', ...all.map(j => j ? '' : 'C')], rows: all.map(i => ({ name: `${i}`, cells: [
                ...a[i].map((v, j) => ({ v, state: inUse(useA, i, j) ? 'range' : '' })), '×',
                ...b[i].map((v, j) => ({ v, state: inUse(useB, i, j) ? 'range' : '' })), '=',
                ...all.map(j => cState(i, j)),
            ] })) },
            { type: 'table', name: 'M1〜M7', head: M.map((_, k) => `M${k + 1}`), rows: idx.flatMap(i => idx.map(j => ({ name: `(${i}, ${j})`, cells: prod.map((m, k) => m && { v: m[i][j], state: k === curM ? 'active' : useM.includes(k) ? 'range' : '' }) }))) },
        ];
        const sum = (m, terms) => idx.map(i => idx.map(j => terms.reduce((s, [g, p, q]) => s + g * m[i + p * h][j + q * h], 0)));
        step(['split'], `${n} × ${n} の行列を、${h} × ${h} のブロック 4 つに分ける。`, views());
        M.forEach(([text, x, y], k) => {
            const p = sum(a, x), q = sum(b, y);
            prod[k] = p.map(r => idx.map(j => r.reduce((s, v, t) => s + v * q[t][j], 0) || 0));
            [useA, useB, curM] = [x, y, k];
            step([`m${k + 1}`], `M${k + 1} = ${text} を求める。${k + 1} 回目の掛け算。`, views());
        });
        [useA, useB, curM] = [[], [], -1];
        R.forEach(([key, name, text, terms], k) => {
            idx.forEach(i => idx.forEach(j => { C[i + (k >> 1) * h][j + (k & 1) * h] = terms.reduce((s, [g, t]) => s + g * prod[t][i][j], 0) || 0; }));
            useM = terms.map(t => t[1]);
            curC = k;
            step([key], `${name} = ${text}。足し引きだけで求まる。`, views());
        });
        useM = [];
        curC = -1;
        step([], '掛け算 7 回で、積が求まった。素直な方法なら 8 回かかる。', views());
        return C;
    },
});
