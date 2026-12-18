Viz.define({
    inputHelp: '「a b m」を 1 行に (a は 1〜99、段の数 b は 1〜9、m は 1〜1000)。',
    presets: [
        { name: '基本の例',    text: '3 5 1000' },
        { name: '互いに素でない', text: '6 4 72' },
        { name: '段が少ない',   text: '2 3 100' },
        { name: '大きな底',      text: '97 9 999' },
    ],
    random() {
        const a = Viz.rand(2, 30);
        const b = Viz.rand(2, 9);
        const m = Viz.rand(10, 1000);
        return `${a} ${b} ${m}`;
    },
    parse(text) {
        const msg = '「a b m」を 1 行に書いてください (a は 1〜99、b は 1〜9、m は 1〜1000)', t = Viz.intLines(text, msg);
        if (t.length !== 1 || t[0].length !== 3) Viz.fail(msg);
        const [a, b, m] = t[0];
        if (a < 1 || a > 99 || b < 1 || b > 9 || m < 1 || m > 1000) Viz.fail(msg);
        return { a, b, m };
    },

    run({ a, b, m }, step) {
        const phi = x => { let r = x; for (let p = 2, y = x; y > 1; p++) if (y % p === 0) { r -= r / p; while (y % p === 0) y /= p; } return r; };
        const rows = [], keys = ['M', 'e', 'v'];
        let mark = {}, calc = [], sum = null;
        const views = () => [
            { type: 'table', name: '塔の段 (下から順に)', head: ['法 M', '指数 e', 'a^e の値'], rows: rows.map((o, i) => ({ name: `${i + 1} 段目`, cells: keys.map(k => o[k] === undefined ? null : { v: o[k], state: mark[i + k] || (o.v === undefined ? '' : 'done') }) })) },
            { type: 'list', name: 'べき乗の計算', items: calc },
            { type: 'list', name: '答え', items: sum === null ? [] : [sum] },
        ];
        rows.push({ M: m });
        mark = { '0M': 'active' };
        step(['chain'], `一番下の段の法は ${m}。`, views());
        while (rows.length < b && rows[rows.length - 1].M > 1) {
            const M = rows[rows.length - 1].M, q = phi(M);
            rows.push({ M: q });
            mark = { [`${rows.length - 1}M`]: 'active' };
            step(['chain'], `φ(${M}) = ${q}。${rows.length} 段目の法は ${q}。`, views());
        }
        const k = rows.length;
        rows[k - 1].e = 1;
        mark = { [`${k - 1}e`]: 'active' };
        step(['top'], k < b ? `法が 1 になったので、${k} 段目で止める。そこから上は、答えに関係しない。` : `一番上は ${k} 段目。指数は 1 とする。`, views());
        for (let i = k - 1; i >= 0; i--) {
            const { M, e } = rows[i], cut = x => x >= M ? x % M + M : x;
            let v = cut(1);
            calc = [];
            if (e <= 12) {
                for (let t = 0; t < e; t++) { v = cut(v * a); calc.push(v); }
            } else {
                for (const c of e.toString(2)) { v = cut(v * v); if (c === '1') v = cut(v * a); calc.push(v); }
            }
            rows[i].v = v;
            mark = { [`${i}M`]: 'active', [`${i}e`]: 'active', [`${i}v`]: 'active' };
            step(['pow'], `${i + 1} 段目: ${a}^${e} を法 ${M} で計算して ${v}。${v >= M ? `${M} 以上になったので、余りに ${M} を足した値にしてある。` : ''}`, views());
            calc = [];
            if (i > 0) {
                rows[i - 1].e = v;
                mark = { [`${i}v`]: 'range', [`${i - 1}e`]: 'range' };
                step(['down'], `${v} を ${i} 段目の指数にする。`, views());
            }
        }
        mark = {};
        sum = rows[0].v % m;
        step(['end'], `${rows[0].v} を ${m} で割った余りは ${sum}。`, views());
        return sum;
    },
});
