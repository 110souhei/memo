Viz.define({
    inputHelp: 'f と g を 1 行ずつ。部分集合を 2 進数で表した 0, 1, 2, … の順に、2 個、4 個、8 個のどれか (値は 0〜9)。',
    presets: [
        {
            name: '基本の例',
            text: '1 2 3 4 5 6 7 8\n1 1 1 1 1 1 1 1',
        },
        {
            name: '1 個ずつの集合だけ',
            text: '0 1 2 0 3 0 0 0\n0 1 1 0 1 0 0 0',
        },
        {
            name: '要素が 2 つ',
            text: '1 2 3 4\n5 6 7 8',
        },
    ],
    random() {
        const n = 3;
        const len = 1 << n;
        const f = Array.from({ length: len }, () => Viz.rand(0, 5));
        const g = Array.from({ length: len }, () => Viz.rand(0, 5));
        return `${f.join(' ')}\n${g.join(' ')}`;
    },

    parse(text) {
        const t = Viz.intLines(text, '値は 0〜9 にしてください');
        if (t.length !== 2) Viz.fail('f と g を 1 行ずつ、2 行で書いてください');
        if (![2, 4, 8].includes(t[0].length) || t[0].length !== t[1].length) Viz.fail('個数は 2, 4, 8 個のどれかにして、f と g でそろえてください');
        if (t.some(r => r.some(v => v < 0 || v > 9))) Viz.fail('値は 0〜9 にしてください');
        return { f: t[0], g: t[1] };
    },

    run({ f, g }, step) {
        const size = f.length, n = Math.log2(size), masks = f.map((_, i) => i), layers = Array.from({ length: n + 1 }, (_, i) => i);
        const pop = m => [...m.toString(2)].filter(c => c === '1').length, name = m => m.toString(2).padStart(n, '0');
        const split = a => layers.map(k => masks.map(m => pop(m) === k ? a[m] : 0));
        const F = split(f), G = split(g), H = layers.map(() => null), h = [];
        let act = '', row = -1;
        const table = (title, key, t) => ({ type: 'table', name: title, head: masks.map(name), rows: layers.map(k => ({ name: `${k} 個`, cells: masks.map(m => t[k] === null ? null : { v: t[k][m], state: h.length && key === 'H' ? (pop(m) === k ? 'done' : 'off') : act === key && (row < 0 || row === k) ? 'active' : '' }) })) });
        const views = () => [table('H (f と g の層の積)', 'H', H), table('f の層', 'F', F), table('g の層', 'G', G), { type: 'list', name: 'h', items: h.map((v, m) => `h(${name(m)}) = ${v}`) }];
        const zeta = (a, sign) => { for (let b = 1; b < size; b <<= 1) for (const m of masks) if (m & b) a[m] += sign * a[m ^ b]; };
        step(['rank'], `集合を、要素の個数 0〜${n} の層に分ける。列は、集合を 2 進数で表したもの。`, views());
        F.forEach(a => zeta(a, 1));
        act = 'F';
        step(['zeta'], 'f を層ごとにゼータ変換し、部分集合の和にする。', views());
        G.forEach(a => zeta(a, 1));
        act = 'G';
        step(['zeta'], 'g も同じように変換する。', views());
        act = 'H';
        for (row = 0; row <= n; row++) {
            H[row] = masks.map(m => layers.slice(0, row + 1).reduce((s, i) => s + F[i][m] * G[row - i][m], 0));
            step(['mul'], `H の層 ${row}: 個数の和が ${row} になる層の組を、列ごとに掛けて足す。`, views());
        }
        for (row = 0; row <= n; row++) {
            zeta(H[row], -1);
            step(['mobius'], `H の層 ${row} を元に戻す。`, views());
        }
        masks.forEach(m => h.push(H[pop(m)][m]));
        step(['pick'], '集合 S の答えは、S の要素の個数の層に入っている。重ならない組だけの和になる。', views());
        return h;
    },
});
