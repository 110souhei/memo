Viz.define({
    inputHelp: '1 行目に a[1]〜a[N]、2 行目に b[1]〜b[N] (0〜5 の整数、2〜12 個)。',
    presets: [
        {
            name: '基本の例',
            text: '1 2 0 3 1 2\n2 0 1 1 0 3',
        },
        {
            name: '全部 1',
            text: '1 1 1 1 1 1 1 1 1 1 1 1\n1 1 1 1 1 1 1 1 1 1 1 1',
        },
        {
            name: '1 か所だけ',
            text: '0 0 0 0 0 1 0 0\n0 0 0 1 0 0 0 0',
        },
    ],
    random() {
        return `${Viz.randomArray(10, 0, 3)}\n${Viz.randomArray(10, 0, 3)}`;
    },
    parse(text) {
        const lines = text.split('\n').map(l => l.trim()).filter(l => l).map(l => l.split(/\s+/));
        if (lines.length !== 2) Viz.fail('数列を 2 行に書いてください');
        if (lines.some(l => l.length < 2 || l.length > 12 || l.some(s => !/^[0-5]$/.test(s)))) Viz.fail('1 行に 0〜5 の整数を 2〜12 個書いてください');
        if (lines[0].length !== lines[1].length) Viz.fail('a と b は同じ長さにしてください');
        return { a: lines[0].map(Number), b: lines[1].map(Number) };
    },
    run({ a, b }, step) {
        const N = a.length, ids = Array.from({ length: N }, (_, i) => i + 1);
        const primes = ids.filter(q => q > 1 && ids.filter(d => q % d === 0).length === 2);
        // 素因数の個数で段を分けて、頂点を置く
        const level = i => i === 1 ? 0 : 1 + level(i / primes.find(q => i % q === 0));
        const pos = ids.map(i => {
            const row = ids.filter(j => level(j) === level(i));
            return [720 * (row.indexOf(i) + 1) / (row.length + 1), 380 - 110 * level(i)];
        });
        const edges = ids.flatMap(i => primes.filter(q => i * q <= N).map(q => ({ u: i * q - 1, v: i - 1, q })));

        // 添字 1〜N を、配列の 1〜N 番目にそろえる
        const rows = { a: [0, ...a], b: [0, ...b], A: null, B: null, C: null, c: null };
        let shown = 'a', prime = 0, changed = [], finished = false;
        const views = () => [
            {
                type: 'graph', name: '約数と倍数', directed: true,
                nodes: ids.map((i, k) => ({
                    label: `${i}`, sub: `${rows[shown][i]}`, pos: pos[k], group: 0,
                    state: finished ? 'done' : prime && i * prime <= N ? 'active' : prime && i % prime === 0 ? 'range' : '',
                })),
                edges: edges.map(({ u, v, q }) => ({ u, v, state: q === prime ? 'now' : '' })),
            },
            {
                type: 'table', name: '計算の表', head: ids,
                rows: Object.keys(rows).map(r => ({
                    name: r === 'C' ? 'C = A × B' : r,
                    cells: ids.map(i => rows[r] && { v: rows[r][i], state: r === shown && changed.includes(i) ? 'active' : '' }),
                })),
            },
        ];
        const targets = q => ids.filter(i => i * q <= N), last = q => Math.floor(N / q);
        step([], 'a の添字と b の添字の gcd ごとに、積の和を求める。', views());

        rows.A = [...rows.a];
        shown = 'A';
        for (const q of primes) {
            for (let i = last(q); i; i--) rows.A[i] += rows.A[i * q];
            prime = q;
            changed = targets(q);
            step(['zeta'], `素数 ${q}: 添字 ${[...changed].reverse().join(', ')} の順に、${q} 倍の添字の値を足す。`, views());
        }
        rows.B = [...rows.b];
        for (const q of primes) for (let i = last(q); i; i--) rows.B[i] += rows.B[i * q];
        shown = 'B';
        prime = 0;
        changed = ids;
        step(['zetab'], 'b も同じように、倍数の和 B に直す。', views());
        rows.C = rows.A.map((x, i) => x * rows.B[i]);
        shown = 'C';
        step(['mul'], `同じ場所どうしを掛ける。C[1] = ${rows.A[1]} × ${rows.B[1]} = ${rows.C[1]}。`, views());
        rows.c = [...rows.C];
        shown = 'c';
        for (const q of primes) {
            for (let i = 1; i <= last(q); i++) rows.c[i] -= rows.c[i * q];
            prime = q;
            changed = targets(q);
            step(['mobius'], `素数 ${q}: 添字 ${changed.join(', ')} の順に、${q} 倍の添字の値を引く。`, views());
        }
        prime = 0;
        changed = [];
        finished = true;
        const c = rows.c.slice(1);
        step(['end'], `gcd ごとの和は ${c.join(', ')}。`, views());
        return c;
    },
});
