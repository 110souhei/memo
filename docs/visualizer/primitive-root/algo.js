Viz.define({
    inputHelp: '3〜23 の素数 p を 1 つ。',
    presets: [
        { name: '基本の例', text: '7' },
        { name: '何回も外れる', text: '23' },
        { name: 'p = 17', text: '17' },
        { name: 'p = 13', text: '13' },
    ],
    random() {
        const primes = [3, 5, 7, 11, 13, 17, 19, 23];
        return `${primes[Viz.rand(0, primes.length - 1)]}`;
    },
    parse(text) {
        const p = Number(text.trim());
        if (!Number.isInteger(p) || p < 3 || p > 23 || ![3,5,7,11,13,17,19,23].includes(p))
            return Viz.fail('3〜23 の素数を 1 つ書いてください');
        return p;
    },
    run(p, step) {
        const qs = [];      // p − 1 の素因数
        for (let q = 2, x = p - 1; x > 1; q++) {
            if (x % q === 0) qs.push(q);
            while (x % q === 0) x /= q;
        }
        const power = (g, e) => {
            let x = 1;
            while (e--) x = x * g % p;
            return x;
        };
        const rows = [], orders = [];
        let path = [], value = 0, testing = -1;     // path: 1, g, g^2, ... (1 に戻る前まで)
        const views = () => [
            {
                type: 'graph', name: 'かけ算の道', directed: true,
                nodes: Array.from({ length: p - 1 }, (_, i) => ({ label: `${i + 1}`, state: [i + 1 === value ? 'active' : path.includes(i + 1) ? 'done' : '', i ? '' : 'cur'].join(' ').trim() })),
                edges: path.map((x, i) => ({ u: x - 1, v: path[(i + 1) % path.length] - 1, state: 'use' })),
            },
            {
                type: 'table', name: '判定', head: qs.map(q => `q = ${q} (${(p - 1) / q} 乗)`),
                rows: rows.map((r, i) => ({ name: `g = ${r.g}`, cells: r.cells.map((v, j) => v === null ? null : { v, state: i === rows.length - 1 && j === testing ? (v === 1 ? 'active off' : 'active') : v === 1 ? 'off' : '' }) })),
            },
            { type: 'list', name: '位数', items: [...orders], vertical: true },
        ];

        step(['factor'], `p − 1 = ${p - 1} の素因数は ${qs.join(', ')}。`, views());
        let g = 1, ok = false;
        while (!ok) {
            g++;
            path = [1];
            for (let x = g % p; x !== 1; x = x * g % p) path.push(x);
            rows.push({ g, cells: qs.map(() => null) });
            ok = true;
            for (testing = 0; testing < qs.length && ok; testing++) {
                const e = (p - 1) / qs[testing];
                value = power(g, e);
                rows[rows.length - 1].cells[testing] = value;
                ok = value !== 1;
                if (!ok) orders.push(`${g}: ${path.length}`);
                step(['cand', 'test'], `${g}^${e} mod ${p} = ${value}。${ok ? '1 ではない。' : `1 なので、${g} は原始根ではない。`}`, views());
            }
            value = 0;
            testing = -1;
        }
        orders.push(`${g}: ${path.length}`);
        step(['ok'], `${g} はどの素因数でも 1 にならないので、原始根。`, views());
        step(['end'], `${g} のべき乗は ${path.join(', ')}。1〜${p - 1} が 1 回ずつ出る。`, views());
        return g;
    },
});
