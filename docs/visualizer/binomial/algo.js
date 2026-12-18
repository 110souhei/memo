Viz.define({
    inputHelp: '1 行目に「N p」(N は 14 まで、p は N より大きい 31 以下の素数)、続けて質問「n k」を 1 行ずつ (4 行まで)。',
    presets: [
        {
            name: '基本の例',
            text: '8 11\n8 3\n6 2\n5 5',
        },
        {
            name: 'p が小さめ',
            text: '10 13\n10 4\n9 1\n7 3',
        },
        {
            name: '長い表',
            text: '14 17\n14 7\n12 5',
        },
    ],
    random() {
        const primes = [13, 17, 19, 23];
        const N = Viz.rand(6, 12);
        const p = primes[Viz.rand(0, primes.length - 1)];
        const qcnt = 3;
        let s = `${N} ${p}\n`;
        for (let i = 0; i < qcnt; i++) {
            const n = Viz.rand(0, N);
            const k = Viz.rand(0, n);
            s += `${n} ${k}\n`;
        }
        return s.trim();
    },
    parse(text) {
        const a = Viz.intLines(text, '整数を空白で区切って書いてください');
        if (!a.length || a[0].length !== 2) Viz.fail('1 行目に「N p」を書いてください (N は 1〜14)');
        const [N, p] = a[0], queries = a.slice(1);
        if (N < 1 || N > 14) Viz.fail('1 行目に「N p」を書いてください (N は 1〜14)');
        let prime = p > 1;
        for (let d = 2; d * d <= p; d++) if (p % d === 0) prime = false;
        if (!prime || p <= N || p > 31) Viz.fail('p は N より大きい 31 以下の素数にしてください');
        if (queries.length < 1 || queries.length > 4 || queries.some(q => q.length !== 2)) Viz.fail('質問は「n k」の形で 1〜4 行書いてください');
        if (queries.some(([n, k]) => k < 0 || k > n || n > N)) Viz.fail(`0 ≦ k ≦ n ≦ ${N} にしてください`);
        return { N, p, queries };
    },

    run({ N, p, queries }, step) {
        const idx = Array.from({ length: N + 1 }, (_, i) => i);
        const fact = idx.map(() => null), inv = idx.map(() => null), out = [];
        let mark = {};
        const row = (name, key, a) => ({ name, cells: a.map((v, i) => v === null ? null : { v, state: mark[key + i] || '' }) });
        const views = () => [
            { type: 'table', name: '階乗と逆元', head: idx, rows: [row('i!', 'f', fact), row('i! の逆元', 'v', inv)] },
            { type: 'list', name: '答え', vertical: true, items: queries.slice(0, out.length).map(([n, k], i) => `C(${n}, ${k}) = ${out[i]}`) },
        ];
        fact[0] = 1;
        mark = { f0: 'active' };
        step([], `0! = 1 から始める。計算はすべて mod ${p}。`, views());
        for (let i = 1; i <= N; i++) {
            fact[i] = fact[i - 1] * i % p;
            mark = { ['f' + (i - 1)]: 'range', ['f' + i]: 'active' };
            step(['fact'], `${i}! = ${fact[i - 1]} × ${i} = ${fact[i]} (mod ${p})。`, views());
        }
        let r = 1;
        for (let i = 0; i < p - 2; i++) r = r * fact[N] % p;
        inv[N] = r;
        mark = { ['f' + N]: 'range', ['v' + N]: 'active' };
        step(['inv'], `${N}! = ${fact[N]} の逆元は ${fact[N]}^${p - 2} = ${r}。`, views());
        for (let i = N; i >= 1; i--) {
            inv[i - 1] = inv[i] * i % p;
            mark = { ['v' + i]: 'range', ['v' + (i - 1)]: 'active' };
            step(['back'], `${i - 1}! の逆元 = ${inv[i]} × ${i} = ${inv[i - 1]}。`, views());
        }
        for (const [n, k] of queries) {
            const v = fact[n] * inv[k] % p * inv[n - k] % p;
            out.push(v);
            mark = { ['f' + n]: 'done', ['v' + k]: 'done', ['v' + (n - k)]: 'done' };
            step(['query'], `C(${n}, ${k}) = ${fact[n]} × ${inv[k]} × ${inv[n - k]} = ${v} (mod ${p})。`, views());
        }
        return out;
    },
});
