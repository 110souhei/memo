Viz.define({
    inputHelp: '判定する整数 n (1〜10^7)。入力は 1 行に整数だけ。',
    presets: [
        { name: '素数', text: '997' },
        { name: 'カーマイケル数', text: '561' },
        { name: '底 2 をすり抜ける数', text: '2047' },
        { name: '大きな素数', text: '9999991' },
    ],
    random() {
        // 1/4 probability of a Carmichael number
        if (Viz.rand(0, 3) === 0) {
            const carm = [561, 1105, 1729, 2465, 2821, 6601, 8911];
            return String(carm[Viz.rand(0, carm.length - 1)]);
        }
        // otherwise random integer 2..99999, odd with probability 3/4
        let n = Viz.rand(2, 99999);
        if (Viz.rand(0, 3) !== 0) {
            // make odd
            if (n % 2 === 0) n += 1;
            if (n > 99999) n -= 2;
        }
        return String(n);
    },
    parse(text) {
        const n = Number(text.trim());
        if (!Number.isSafeInteger(n) || n < 1 || n > 10000000) {
            Viz.fail('1 以上 10000000 以下の整数を 1 つ書いてください');
        }
        return n;
    },

    /** @param {number} n */
    run(n, step) {
        const bases = [2, 3, 5, 7];

        function modPow(a, e, mod) {
            let res = 1n;
            let base = BigInt(a) % BigInt(mod);
            let exp = BigInt(e);
            const M = BigInt(mod);
            while (exp > 0n) {
                if (exp & 1n) res = (res * base) % M;
                base = (base * base) % M;
                exp >>= 1n;
            }
            return Number(res);
        }

        const values = new Map(); // base -> array of values
        let d = null, s = null;
        let curResult = null; // '素数' | '合成数' | null

        function views(curBase = null, curR = null) {
            const listRows = [];
            if (n !== null) listRows.push({ name: 'n', cells: [n] });
            if (d !== null) listRows.push({ name: 'd', cells: [d] });
            if (s !== null) listRows.push({ name: 's', cells: [s] });

            const head = [];
            if (s !== null) {
                for (let r = 0; r < s; r++) head.push(`r=${r}`);
            }
            const rows = [];
            for (const a of bases) {
                const rowVals = values.get(a) || Array(s ?? 0).fill(null);
                const cells = [];
                for (let idx = 0; idx < (s ?? 0); idx++) {
                    const val = rowVals[idx];
                    if (val === null) {
                        cells.push(null);
                        continue;
                    }
                    const isActive = val === 1 || val === n - 1;
                    let state = '';
                    if (isActive) state += ' active';
                    if (curBase === a && curR === idx) state += ' cur';
                    cells.push({ v: val, state: state.trim() });
                }
                rows.push({ name: `a = ${a}`, cells });
            }

            const 判定 = [{ v: curResult, state: curResult ? 'done' : '' }];

            return [
                { type: 'table', name: 'n−1 = d·2^s', rows: listRows },
                { type: 'table', name: 'a^(d·2^r) mod n', head, rows },
                { type: 'list', name: '判定', items: 判定, vertical: true },
            ];
        }

        /* ---- small case ---- */
        if (n < 2) {
            curResult = '合成数';
            step(['small'], `n = ${n} は 2 より小さいので素数ではない。`, views());
            return false;
        }
        if ([2, 3, 5, 7].includes(n)) {
            curResult = '素数';
            step(['small'], `n = ${n} は底のひとつで、素数。`, views());
            return true;
        }
        if (n % 2 === 0) {
            curResult = '合成数';
            step(['small'], `n = ${n} は偶数なので合成数。`, views());
            return false;
        }

        /* ---- split ---- */
        let tmp = n - 1;
        s = 0;
        while (tmp % 2 === 0) {
            tmp /= 2;
            s++;
        }
        d = tmp;
        step(['split'], `n − 1 = ${n - 1} = ${d} × 2^${s}。`, views());

        /* ---- per base ---- */
        for (const a of bases) {
            if (a >= n) {
                // skip bases greater or equal to n; no step needed
                continue;
            }
            const vals = Array(s).fill(null);
            values.set(a, vals);
            // base exponentiation
            let x = modPow(a, d, n);
            vals[0] = x;
            if (x === 1 || x === n - 1) {
                step(['base', 'pass'], `a = ${a}: ${a}^${d} mod ${n} = ${x}。${x === 1 ? '1' : 'n − 1'} なので、この底は通る。`, views(a, 0));
                continue;
            }
            step(['base'], `a = ${a}: ${a}^${d} mod ${n} = ${x}。`, views(a, 0));
            // square loop
            let passed = false;
            for (let r = 1; r < s; r++) {
                x = (x * x) % n;
                vals[r] = x;
                if (x === n - 1) {
                    step(['square', 'pass'], `2 乗して ${x}。n − 1 が出たので、この底は通る。`, views(a, r));
                    passed = true;
                    break;
                }
                step(['square'], `2 乗して ${x}。`, views(a, r));
            }
            if (!passed) {
                curResult = '合成数';
                step(['fail'], `n − 1 が出なかったので、n は合成数 (a = ${a} が証拠)。`, views());
                return false;
            }
        }

        /* ---- all passed ---- */
        const used = bases.filter(a => a < n).join(', ');
        curResult = '素数';
        step(['prime'], `底 ${used} がすべて通ったので、素数と判定する。`, views());
        return true;
    },
});
