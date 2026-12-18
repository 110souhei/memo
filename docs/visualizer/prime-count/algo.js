// docs/visualizer/prime-count/algo.js
Viz.define({
    inputHelp: '整数 N を 1 つ (2〜120)。',
    presets: [
        { name: '基本の例', text: '50' },
        { name: 'N = 100', text: '100' },
        { name: '小さい', text: '12' },
    ],
    random() {
        return `${Viz.rand(30, 120)}`;
    },
    parse(text) {
        const t = text.trim();
        if (!/^\d+$/.test(t) || +t < 2 || +t > 120) Viz.fail('2〜120 の整数 N を 1 つ書いてください');
        return +t;
    },

    run(N, step) {
        const vs = [];
        for (let i = 1; i <= N; i++) if (!vs.includes(Math.floor(N / i))) vs.push(Math.floor(N / i));
        const at = v => vs.indexOf(v), rows = [{ name: 'はじめ', s: vs.map(v => v - 1) }], primes = [];
        let removed = [], mark = {}, fixed = 3, end = false;
        const views = () => [
            { type: 'table', name: 'S(v)', head: vs, rows: rows.map((r, i) => ({ name: r.name, cells: r.s.map((v, j) => ({ v, state: i < rows.length - 1 ? '' : mark[vs[j]] || (end || vs[j] <= fixed ? 'done' : '') })) })) },
            { type: 'table', name: '消した数', head: ['p', 'v', '⌊v / p⌋', '消える個数'], rows: removed.map((r, i) => ({ name: `${i + 1}`, cells: r })) },
            { type: 'list', name: '見つけた素数', items: primes },
        ];
        step(['init'], `v の候補は ${vs.length} 個。最初は、2〜v を全部残して S(v) = v − 1。`, views());
        for (let p = 2; p * p <= N; p++) {
            let s = rows[rows.length - 1].s;
            removed = [];
            fixed = p * p - 1;
            mark = { [p]: 'range', [p - 1]: 'range' };
            if (s[at(p)] === s[at(p - 1)]) {
                step(['skip'], `S(${p}) = S(${p - 1}) なので、${p} は素数ではない。何もしない。`, views());
                continue;
            }
            primes.push(p);
            step(['prime'], `S(${p}) > S(${p - 1}) なので、${p} は素数。`, views());
            rows.push({ name: `p = ${p}`, s: [...s] });
            s = rows[rows.length - 1].s;
            for (const v of vs) {
                if (v < p * p) break;
                const u = Math.floor(v / p), d = s[at(u)] - s[at(p - 1)];
                s[at(v)] -= d;
                removed.push([p, v, u, d]);
                mark = { [u]: 'range', [p - 1]: 'range', [v]: 'active' };
                step(['update'], `S(${v}) から S(${u}) − S(${p - 1}) = ${d} を引いて ${s[at(v)]}。`, views());
            }
        }
        mark = {};
        removed = [];
        end = true;
        const ans = rows[rows.length - 1].s[0];
        step(['end'], `√${N} まで終わった。${N} 以下の素数は ${ans} 個。`, views());
        return ans;
    },
});
