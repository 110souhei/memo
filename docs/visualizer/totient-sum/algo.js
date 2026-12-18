/*
 * docs/visualizer/totient-sum/algo.js
 * Visualizer for the totient sum algorithm.
 * Follows the style of docs/visualizer/scc/algo.js.
 */

Viz.define({
    inputHelp: '整数 N を 1 つ (1〜200)。',
    presets: [
        { name: '基本の例',          text: '50' },
        { name: 'N = 100',          text: '100' },
        { name: '大きめ',            text: '200' },
        { name: 'ふるいだけで終わる', text: '8' },
    ],
    random() {
        return Viz.rand(30, 200).toString();
    },
    parse(text) {
        const t = text.trim();
        if (!/^\d+$/.test(t) || +t < 1 || +t > 200) Viz.fail('1〜200 の整数 N を 1 つ書いてください');
        return +t;
    },

    run(N, step) {
        const K = Math.min(N, 12), phi = Array.from({ length: K + 1 }, (_, i) => i), small = [0], big = [];
        for (let p = 2; p <= K; p++) if (phi[p] === p) for (let q = p; q <= K; q += p) phi[q] -= phi[q] / p;
        for (let i = 1; i <= K; i++) small.push(small[i - 1] + phi[i]);
        for (let j = N; j >= 1; j--) { const v = Math.floor(N / j); if (v > K && !big.includes(v)) big.push(v); }
        const value = new Map(), idx = small.slice(1).map((_, i) => i + 1);
        let cur = -1, use = -1, groups = [];
        const get = v => v <= K ? small[v] : value.get(v);
        const views = () => {
            const res = [{ type: 'table', name: '小さい n (ふるいで求める)', head: idx, rows: [{ name: 'φ(n)', cells: idx.map(i => phi[i]) }, { name: 'Φ(n)', cells: idx.map(i => ({ v: small[i], state: i === use ? 'range' : 'done' })) }] }];
            if (big.length) {
                res.push({ type: 'table', name: '大きい n', head: big, rows: [{ name: 'n (n + 1) / 2', cells: big.map(v => v * (v + 1) / 2) }, { name: 'Φ(n)', cells: big.map(v => value.has(v) ? { v: value.get(v), state: v === cur ? 'active' : v === use ? 'range' : 'done' } : null) }] });
                res.push({ type: 'table', name: '引いたもの', head: ['i', '⌊n / i⌋', '個数', '引く数'], rows: groups.map((g, i) => ({ name: `${i + 1}`, cells: g.map(v => ({ v, state: i === groups.length - 1 && use > 0 ? 'active' : '' })) })) });
            }
            return res;
        };
        step(['sieve'], `${K} 以下の φ とその和を、ふるいで求める。`, views());
        for (cur of big) {
            const n = cur;
            groups = [];
            use = -1;
            value.set(n, n * (n + 1) / 2);
            step(['start', 'all'], `Φ(${n}) を求める。組は全部で ${n} × ${n + 1} / 2 = ${value.get(n)} 個。`, views());
            for (let l = 2, r; l <= n; l = r + 1) {
                const v = Math.floor(n / l);
                r = Math.floor(n / v);
                use = v;
                const d = (r - l + 1) * get(v), range = l === r ? `${l}` : `${l}〜${r}`;
                value.set(n, value.get(n) - d);
                groups.push([range, v, r - l + 1, d]);
                step(['group'], `i = ${range} では商が ${v}。${r - l + 1} × Φ(${v}) = ${d} を引く。`, views());
            }
        }
        cur = use = -1;
        step(['end'], `Φ(${N}) = ${get(N)}。`, views());
        return get(N);
    },
});
