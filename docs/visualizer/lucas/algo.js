Viz.define({
    inputHelp: '「n k p」を 1 行に書いてください / p は 2、3、5 のどれかにしてください / 0 ≦ k ≦ n ≦ 17 にしてください',
    presets: [
        {
            name: '基本の例',
            text: '17 13 3',
        },
        {
            name: '0 になる',
            text: '14 8 3',
        },
        {
            name: 'p = 2',
            text: '13 9 2',
        },
        {
            name: 'p = 5',
            text: '17 6 5',
        },
    ],
    random() {
        const p = [2, 3, 5][Viz.rand(0, 2)];
        const n = Viz.rand(8, 17);
        const k = Viz.rand(0, n);
        return `${n} ${k} ${p}`;
    },
    parse(text) {
        const parts = text.trim().split(/\s+/);
        if (parts.length !== 3) Viz.fail('「n k p」の書式が違います。');
        const [n, k, p] = parts.map(v => parseInt(v, 10));
        if (isNaN(n) || isNaN(k) || isNaN(p))
            Viz.fail('「n k p」には整数を入力してください。');
        if (n < 0 || k < 0 || n < k || n > 17)
            Viz.fail('0 ≦ k ≦ n ≦ 17 を入力してください。');
        if (![2, 3, 5].includes(p))
            Viz.fail('p は 2、3、5 のどれかにしてください。');
        return { n, k, p };
    },

    run({ n, k, p }, step) {
        // パスカルの三角形 mod p (最後のステップで全部を見せる)
        const maxN = 17;
        const comb = Array.from({ length: maxN + 1 }, () => Array(maxN + 1).fill(0));
        for (let i = 0; i <= maxN; i++) {
            comb[i][0] = 1 % p;
            comb[i][i] = 1 % p;
            for (let j = 1; j < i; j++) {
                comb[i][j] = (comb[i - 1][j - 1] + comb[i - 1][j]) % p;
            }
        }

        // ---- Digit conversion
        function toDigits(x) {
            const d = [];
            while (x > 0) {
                d.push(x % p);
                x = Math.floor(x / p);
            }
            if (d.length === 0) d.push(0);
            return d; // least significant first
        }
        const digitsN = toDigits(n);
        const digitsK = toDigits(k);
        const D = Math.max(digitsN.length, digitsK.length);
        // Pad k to same length
        for (let i = digitsK.length; i < D; i++) digitsK.push(0);

        // ---- State variables
        let curDigit = -1;            // index of current digit
        let product = 1 % p;          // running product
        let lastDigit = -1;           // 計算し終わった最後の桁
        let digitShown = false;       // true after digit step
        let isEnd = false;            // true when final step

        // ---- View builder
        const headPascal = Array.from({ length: 18 }, (_, i) => `${i}`);
        const headDigits = [];        // positions p^i
        for (let i = D - 1; i >= 0; i--) headDigits.push(`${p}^${i} の桁`);

        function views() {
            // ---- Pascal triangle view
            const rowsPascal = [];
            for (let i = 0; i < 18; i++) {
                const cells = [];
                for (let j = 0; j < 18; j++) {
                    // Determine if cell is in the triangle
                    if (j > i) {
                        cells.push(null);
                        continue;
                    }
                    if (!isEnd) {
                        if (i >= p) {
                            cells.push(null);
                            continue;
                        }
                    } else {
                        if (i > maxN) {
                            cells.push(null);
                            continue;
                        }
                    }
                    const val = comb[i][j];
                    let state = '';
                    if (val === 0) state = 'off';
                    // Active in mul step (non-end)
                    if (!isEnd && curDigit >= 0 && i === digitsN[curDigit] && j === digitsK[curDigit]) {
                        state = 'active';
                    }
                    // Done for last row (end step)
                    if (isEnd && i === n && j === k) {
                        state = 'done';
                    }
                    cells.push({ v: val, state, group: 0 });
                }
                rowsPascal.push({ name: `${i}`, cells });
            }

            // ---- Digits table
            const nRow = { name: 'n', cells: [] };
            const kRow = { name: 'k', cells: [] };
            const cRow = { name: 'C(n_i, k_i)', cells: [] };
            for (let idx = 0; idx < D; idx++) {
                const pos = D - 1 - idx; // position index from 0 (LSB) to D-1
                const ni = digitsN[pos];
                const ki = digitsK[pos];
                const ci = pos <= lastDigit ? comb[ni][ki] : null;
                const curState = (!digitShown || curDigit !== pos) ? '' : 'cur';
                nRow.cells.push(digitShown ? { v: ni, state: curState } : null);
                kRow.cells.push(digitShown ? { v: ki, state: curState } : null);
                cRow.cells.push(
                    digitShown && ci !== null
                        ? { v: ci, state: curState }
                        : null
                );
            }
            const rowsDigits = [nRow, kRow, cRow];

            // ---- Product list view (list)
            const prodView = {
                type: 'list',
                name: '積',
                items: lastDigit >= 0 ? [product] : [],
            };

            return [
                {
                    type: 'table',
                    name: 'パスカルの三角形 mod p',
                    head: headPascal,
                    rows: rowsPascal,
                },
                {
                    type: 'table',
                    name: '桁',
                    head: headDigits,
                    rows: rowsDigits,
                },
                prodView,
            ];
        }

        // ---- Step: pre
        step(['pre'], `0 以上 ${p} 未満の二項係数 mod ${p} を求めておく。`, views());

        // ---- Step: digit
        const digitsNMS = digitsN.slice().reverse().join('');
        const digitsKMS = digitsK.slice().reverse().join('');
        digitShown = true;
        step(['digit'], `${p} 進数で、${n} は ${digitsNMS}、${k} は ${digitsKMS}。`, views());

        // ---- Steps: mul / zero
        for (let i = 0; i < D; i++) {
            curDigit = lastDigit = i;
            const ni = digitsN[i];
            const ki = digitsK[i];
            if (ni < ki) { // zero case
                product = 0;
                step(['mul', 'zero'], `${p}^${i} の桁: ${ni} < ${ki} なので 0。答えは 0。`, views());
                break;
            }
            const c = comb[ni][ki];
            product = (product * c) % p;
            step(['mul'], `${p}^${i} の桁: C(${ni}, ${ki}) = ${c}。積は ${product}。`, views());
        }

        // ---- Final step
        curDigit = -1;
        isEnd = true;
        const ans = product;
        step(['end'], `C(${n}, ${k}) mod ${p} = ${ans}。三角形には、同じ形が入れ子になって現れる。`, views());
        return ans;
    },
});
