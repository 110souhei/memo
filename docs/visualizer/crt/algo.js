Viz.define({
    inputHelp: '式 x ≡ r (mod m) を「r m」の形で 1 行ずつ (4 個まで、1 ≦ m ≦ 12)。',
    presets: [
        {
            name: '基本の例',
            text: '2 3\n3 5\n2 7',
        },
        {
            name: '互いに素でない',
            text: '1 4\n3 6',
        },
        {
            name: '解がない',
            text: '1 4\n2 6',
        },
        {
            name: '同じ法',
            text: '5 8\n5 8\n1 2',
        },
    ],
    random() {
        const n = 3; // 3 lines with random moduli
        const lines = [];
        for (let i = 0; i < n; ++i) {
            const m = Viz.rand(2, 9);
            const r = Viz.rand(0, m - 1);
            lines.push(`${r} ${m}`);
        }
        return lines.join('\n');
    },
    parse(text) {
        const eqs = Viz.parsePoints(text, { min: 1, max: 4, lo: 0, hi: 12 });
        eqs.forEach(([r, m]) => {
            if (m < 1 || m > 12 || r < 0 || r >= m) {
                Viz.fail('各行は「r m」(1 ≦ m ≦ 12、0 ≦ r < m) にしてください');
            }
        });
        return eqs;
    },

    // gcd, extended gcd and lcm helpers
    _gcd(a, b) {
        while (b !== 0) {
            const t = a % b;
            a = b;
            b = t;
        }
        return a;
    },
    _extGcd(a, b) {
        // returns [g, x] such that a * x ≡ g (mod b)
        let old_r = a,
            r = b;
        let old_s = 1,
            s = 0;
        while (r !== 0) {
            const q = Math.floor(old_r / r);
            [old_r, r] = [r, old_r - q * r];
            [old_s, s] = [s, old_s - q * s];
        }
        return [old_r, old_s];
    },

    run(eqs, step) {
        let r = 0; // current solution's remainder
        let m = 1; // current modulus
        const answer = null; // null for no solution
        let curIdx = 0;
        const views = () => {
            const processed = eqs.slice(0, curIdx);
            const heads = eqs.map((_, i) => i);
            const rowsR = {
                name: 'r',
                cells: eqs.map(([ri, _], i) =>
                    cell(ri, i < curIdx ? 'active' : i === curIdx ? 'cur' : '')
                ),
            };
            const rowsM = {
                name: 'm',
                cells: eqs.map(([_, mi], i) =>
                    cell(mi, i < curIdx ? 'active' : i === curIdx ? 'cur' : '')
                ),
            };
            const tableEq = { type: 'table', name: '式', head: heads, rows: [rowsR, rowsM] };

            const satisfy = (x) => {
                for (const [ri, mi] of processed) {
                    if (x % mi !== ri) return false;
                }
                return true;
            };
            const rowsNums = [
                {
                    name: '0〜23',
                    cells: Array.from({ length: 24 }, (_, j) => cell(j, satisfy(j) ? 'done' : '')),
                },
                {
                    name: '24〜47',
                    cells: Array.from({ length: 24 }, (_, j) => cell(24 + j, satisfy(24 + j) ? 'done' : '')),
                },
            ];
            const tableNum = {
                type: 'table',
                name: 'x = 0〜47 のうち、いままでの式を全部満たすもの',
                head: Array.from({ length: 24 }, (_, i) => i),
                rows: rowsNums,
            };

            const listResult = { type: 'list', name: 'いまの解', items: [] };
            if (m === 1 && r === 0 && !processed.length) {
                listResult.items.push({ v: 'x ≡ 0 (mod 1)' });
            } else if (curIdx === eqs.length) {
                if (answer === null) {
                    listResult.items.push({ v: '解なし' });
                } else {
                    listResult.items.push({ v: `x ≡ ${answer[0]} (mod ${answer[1]})` });
                }
            } else {
                listResult.items.push({ v: `x ≡ ${r} (mod ${m})` });
            }

            return [tableEq, tableNum, listResult];
        };
        const cell = (v, st) => (st ? { v, state: st } : v);

        step(['init'], 'x ≡ 0 (mod 1) から始める。どの数も満たす。', views());

        for (const [ri, mi] of eqs) {
            const g = this._gcd(m, mi);
            const d = ri - r;
            if (d % g !== 0) {
                const msg = `x ≡ ${ri} (mod ${mi}) をまとめる。gcd(${m}, ${mi}) = ${g} で、${ri} - ${r} = ${d} は ${g} で割り切れないので、解はない。`;
                step(['gcd', 'none'], msg, views());
                return null;
            }
            const inv = this._extGcd(m / g, mi / g)[1];
            const tRaw = ((d / g) * inv) % (mi / g);
            const t = ((tRaw % (mi / g)) + (mi / g)) % (mi / g);
            const oldM = m;
            const newR = r + m * t;
            const newM = (m / g) * mi;
            r = ((newR % newM) + newM) % newM;
            m = newM;
            curIdx++;
            const msg = `x ≡ ${ri} (mod ${mi}) をまとめる。gcd(${oldM}, ${mi}) = ${g}、t = ${t} なので、x ≡ ${r} (mod ${m})。`;
            step(['gcd', 'merge'], msg, views());
        }

        const msg = `答えは x ≡ ${r} (mod ${m})。いちばん小さい 0 以上の解は ${r}。`;
        step(['end'], msg, views());
        return [r, m];
    },
});
