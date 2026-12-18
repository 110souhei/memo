Viz.define({
    inputHelp: '「a p」を 1 行に (p は 3〜97 の素数、a は 0 以上 p 未満)。',
    presets: [
        { name: '基本の例', text: '5 41' },
        { name: 'p − 1 が 2 で何回も割れる', text: '2 97' },
        { name: '平方根がない', text: '3 17' },
        { name: 'p を 4 で割ると 3 余る', text: '11 43' },
    ],
    random() {
        const primes = [13, 17, 29, 41, 73, 89, 97, 43];
        const p = primes[Viz.rand(0, primes.length - 1)];
        const y = Viz.rand(1, p - 1);
        const a = (y * y) % p;
        return `${a} ${p}`;
    },
    parse(text) {
        const t = Viz.intLines(text, '「a p」を 1 行に書いてください');
        if (t.length !== 1 || t[0].length !== 2) Viz.fail('「a p」を 1 行に書いてください');
        const [a, p] = t[0];
        let prime = p >= 3 && p <= 97;
        for (let d = 2; d * d <= p; d++) if (p % d === 0) prime = false;
        if (!prime) Viz.fail('p は 3〜97 の素数にしてください');
        if (a < 0 || a >= p) Viz.fail('a は 0 以上 p 未満にしてください');
        return { a, p };
    },

    run({ a, p }, step) {
        const pow = (b, e) => { let r = 1; while (e-- > 0) r = r * b % p; return r; };
        const half = (p - 1) / 2, rows = [], found = [];
        let squares = [], s = 0, q = p - 1;
        while (q % 2 === 0) { q /= 2; s++; }
        let fresh = false;
        const views = () => [
            { type: 'table', name: '変数', head: ['m', 'c', 't', 'r', 'r² mod p', 'a t mod p'], rows: rows.map((o, i) => ({ name: i ? `${i} 回目` : 'はじめ', cells: [...o, o[3] * o[3] % p, a * o[2] % p].map((v, j) => {
                const st = j === 2 && v === 1 ? 'done' : fresh && i === rows.length - 1 ? 'active' : '';
                return { v, state: st };
            }) })) },
            { type: 'table', name: 't を 2 乗していく', head: Array.from({ length: s + 1 }, (_, i) => `${i} 回`), rows: [{ name: '値', cells: Array.from({ length: s + 1 }, (_, i) => i < squares.length ? { v: squares[i], state: squares[i] === 1 ? 'done' : '' } : null) }] },
            { type: 'list', name: 'わかったこと', vertical: true, items: found },
        ];
        if (a === 0) {
            found.push('答え: 0');
            step(['end'], '0 の平方根は 0。', views());
            return 0;
        }
        const e = pow(a, half);
        found.push(`a^((p − 1) / 2) = ${e}`);
        if (e !== 1) {
            found.push('平方根はない');
            step(['euler'], `${a}^${half} = ${e} で、1 ではない。平方根はない。`, views());
            return -1;
        }
        step(['euler'], `${a}^${half} = 1。平方根がある。`, views());
        found.push(`p − 1 = ${q} × 2^${s}`);
        step(['split'], `${p - 1} = ${q} × 2^${s} と分ける。`, views());
        let z = 2;
        while (pow(z, half) === 1) z++;
        found.push(`平方根を持たない数 z = ${z}`);
        step(['nonres'], `${z} は ${half} 乗が ${p - 1} なので、平方根を持たない。`, views());
        let m = s, c = pow(z, q), t = pow(a, q), r = pow(a, (q + 1) / 2);
        rows.push([m, c, t, r]);
        fresh = true;
        step(['init'], `m = ${m}、c = ${c}、t = ${t}、r = ${r} から始める。`, views());
        while (t !== 1) {
            squares = [t];
            while (squares[squares.length - 1] !== 1) squares.push(squares[squares.length - 1] ** 2 % p);
            const i = squares.length - 1;
            fresh = false;
            step(['order'], `t = ${t} は、${i} 回 2 乗すると 1 になる。`, views());
            const b = pow(c, 2 ** (m - i - 1)), b2 = b * b % p;
            m = i;
            c = b2;
            t = t * b2 % p;
            r = r * b % p;
            rows.push([m, c, t, r]);
            squares = [];
            fresh = true;
            step(['fix'], `b = ${b} を r に、b² = ${b2} を t に掛ける。t = ${t}、r = ${r}。`, views());
        }
        fresh = false;
        found.push(`答え: ${r} と ${p - r}`);
        step(['end'], `t = 1 になった。答えは ${r} と ${p - r}。`, views());
        return Math.min(r, p - r);
    },
});
