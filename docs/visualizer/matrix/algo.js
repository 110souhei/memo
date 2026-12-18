Viz.define({
    inputHelp: '1 行目に「K N」(K は 4 まで、N は 1000 まで)、続けて K × K の行列 (値は 0〜9)。998244353 で割った余りで計算する。',
    presets: [
        {
            name: 'フィボナッチ',
            text: '2 13\n1 1\n1 0',
        },
        {
            name: '長さ 6 の歩き方',
            text: '4 6\n0 1 1 0\n1 0 1 1\n1 1 0 1\n0 1 1 0',
        },
        {
            name: '3 項間の漸化式',
            text: '3 20\n1 1 1\n1 0 0\n0 1 0',
        },
    ],
    random() {
        const K = Viz.rand(2, 3);
        const N = Viz.rand(5, 60);
        const rows = [];
        for (let i = 0; i < K; i++) {
            const row = [];
            for (let j = 0; j < K; j++) row.push(Viz.rand(0, 3));
            rows.push(row.join(' '));
        }
        return `${K} ${N}\n${rows.join('\n')}`;
    },
    parse(text) {
        const t = Viz.intLines(text, '行列の値は 0〜9 の整数にしてください'), [K, N] = t[0] || [];
        if (!t.length || t[0].length !== 2 || K < 1 || K > 4 || N < 0 || N > 1000) Viz.fail('1 行目に「K N」を書いてください (K は 1〜4、N は 0〜1000)');
        const a = t.slice(1);
        if (a.length !== K || a.some(r => r.length !== K || r.some(v => v < 0 || v > 9))) Viz.fail(`行列を ${K} 行、${K} 列で書いてください (値は 0〜9)`);
        return { N, a };
    },

    run({ N, a }, step) {
        const M = 998244353n, K = a.length, idx = a.map((_, i) => i);
        const mul = (x, y) => x.map(r => idx.map(j => Number(r.reduce((s, v, k) => s + BigInt(v) * BigInt(y[k][j]), 0n) % M)));
        const bits = [...N.toString(2)], used = [];
        let R = idx.map(i => idx.map(j => i === j ? 1 : 0)), B = a, rs = '', bs = '', cur = -1;
        const mat = (name, m, state) => ({ type: 'table', name, head: idx, rows: m.map((r, i) => ({ name: `${i}`, cells: r.map(v => ({ v, state })) })) });
        const views = () => [
            mat('R', R, rs),
            mat('B', B, bs),
            { type: 'table', name: 'N の 2 進数', head: bits.map((_, i) => 2 ** (bits.length - 1 - i)), rows: [{ name: 'N', cells: bits.map((v, i) => ({ v, state: bits.length - 1 - i === cur ? 'cur' : '' })) }] },
            { type: 'list', name: 'R に掛けたもの', items: used },
        ];
        step(['init'], `R を単位行列、B を A とする。N = ${N} は 2 進数で ${bits.join('')}。`, views());
        for (let i = 0; N >> i; i++) {
            cur = i;
            if (N >> i & 1) {
                R = mul(R, B);
                used.push(`A^${2 ** i}`);
                rs = 'active';
                bs = 'range';
                step(['bit', 'mul'], `2^${i} の位は 1。R に B = A^${2 ** i} を掛ける。`, views());
            } else {
                rs = bs = '';
                step(['bit'], `2^${i} の位は 0。R はそのまま。`, views());
            }
            if (N >> (i + 1)) {
                B = mul(B, B);
                rs = '';
                bs = 'active';
                step(['sq'], `B を 2 乗して A^${2 ** (i + 1)} にする。`, views());
            }
        }
        cur = -1;
        rs = bs = '';
        step(['end'], `R = A^${N} が求まった。`, views());
        return R;
    },
});
