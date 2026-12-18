Viz.define({
    inputHelp: 'N を 1 つ (1〜25)。p(0)〜p(N) を求める。',
    presets: [
        { name: '基本の例', text: '15' },
        { name: '小さい N', text: '5' },
        { name: '大きい N', text: '25' },
    ],
    random() {
        return `${Viz.rand(8, 25)}`;
    },
    parse(text) {
        const s = text.trim();
        if (!/^\d+$/.test(s) || +s < 1 || +s > 25) Viz.fail('1〜25 の整数を 1 つ書いてください');
        return +s;
    },
    run(N, step) {
        const pent = [];    // N 以下の一般五角数 (小さい順)
        for (let i = 1; i * (3 * i - 1) / 2 <= N; i++) {
            for (const g of [i * (3 * i - 1) / 2, i * (3 * i + 1) / 2]) if (g <= N) pent.push({ i, g, sign: i % 2 ? '+' : '−' });
        }
        const p = Array(N + 1).fill(null);
        let cur = 0, used = [];
        const cellState = k => {
            if (!cur) return '';
            if (k === cur) return 'active';
            const term = used.find(x => cur - x.g === k);
            return term ? (term.sign === '+' ? 'done' : 'range') : '';
        };
        const views = () => [
            {
                type: 'table', name: 'p(n)', head: p.map((_, k) => `${k}`),
                rows: [{ name: 'p', cells: p.map((v, k) => v === null ? null : { v, state: cellState(k) }) }],
            },
            {
                type: 'table', name: '五角数', head: pent.map((_, k) => `${k + 1}`),
                rows: [['i', 'i'], ['g', 'g'], ['符号', 'sign']].map(([name, key]) => ({ name, cells: pent.map(x => ({ v: x[key], state: used.includes(x) ? 'cur' : '' })) })),
            },
            { type: 'list', name: '足し引き', items: used.map(x => `${x.sign}${p[cur - x.g]}`) },
        ];

        step(['pent'], `${N} 以下の五角数は ${pent.map(x => x.g).join(', ')}。`, views());
        p[0] = 1;
        step(['init'], 'p(0) = 1 (何も足さない 1 通り)。', views());
        for (let n = 1; n <= N; n++) {
            cur = n;
            used = pent.filter(x => x.g <= n);
            p[n] = used.reduce((sum, x) => sum + (x.sign === '+' ? 1 : -1) * p[n - x.g], 0);
            step(['sum'], `p(${n}) = ${used.map((x, k) => `${k ? ` ${x.sign} ` : ''}p(${n - x.g})`).join('')} = ${p[n]}。`, views());
        }
        cur = 0;
        used = [];
        step(['end'], `${N} を和で表す方法は ${p[N]} 通り。`, views());
        return p;
    },
});
