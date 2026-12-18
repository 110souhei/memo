// docs/visualizer/berlekamp-massey/algo.js
Viz.define({
    inputHelp: '数列を空白区切りで (8 項まで、7 で割った余りなので 0〜6) で入力',
    presets: [
        {
            name: '基本の例',
            text: '1 1 2 3 5 1 6 0',
        },
        {
            name: '等比数列',
            text: '1 3 2 6 4 5 1 3',
        },
        {
            name: '長い漸化式',
            text: '0 0 0 1 0 0 0 1',
        },
    ],
    random() {
        if (Viz.rand(0, 1) === 0) {
            // generate a random recurrence of length 2
            const c1 = Viz.rand(0, 6);
            const c2 = Viz.rand(0, 6);
            const a0 = Viz.rand(0, 6);
            const a1 = Viz.rand(0, 6);
            const seq = [a0, a1];
            for (let i = 2; i < 7; i++) {
                const val = (c1 * seq[i - 1] + c2 * seq[i - 2]) % 7;
                seq.push(val);
            }
            return seq.join(' ');
        } else {
            const arr = Array.from({ length: 7 }, () => Viz.rand(0, 6));
            return arr.join(' ');
        }
    },
    parse(text) {
        return Viz.parseArray(text, { min: 1, max: 8, lo: 0, hi: 6 });
    },
    run(arr, step) {
        const N = arr.length;
        const mod = x => ((x % 7) + 7) % 7;
        const inv = [0, 1, 4, 5, 2, 3, 6]; // inverses mod 7

        let L = 0;                       // current length
        let C = [1];                     // polynomial in form [c0, c1, ..., cL]
        let B = [1];                     // previous C
        let b = 1;                       // previous discrepancy
        let m = 1;                       // distance from last update
        let cur = 0;                     // current index being processed

        // bookkeeping for views
        const dVals = Array(N).fill(null); // discrepancy values, null until computed

        // helper to get coefficient display
        function coeffDisplay(c) {
            if (c <= 3) return c;
            return c - 7; // negative
        }

        function buildExpr(C) {
            const coeffs = [];
            for (let j = 1; j <= L; j++) {
                const cj = mod(-(C[j] ?? 0)); // c_j = -C_j (mod 7)
                coeffs.push(cj);
            }
            const terms = [];
            for (let j = 1; j <= L; j++) {
                const cj = coeffs[j - 1];
                if (cj === 0) continue;
                const disp = coeffDisplay(cj);
                if (disp > 0) {
                    terms.push(`${disp}·a(n−${j})`);
                } else {
                    terms.push(`− ${-disp}·a(n−${j})`);
                }
            }
            if (terms.length === 0) return 'a(n) = 0';
            return 'a(n) = ' + terms.join(' + ');
        }

        let shownC = [], shownB = [];
        function views() {
            // sequence table
            const aRow = arr.map((v, i) => ({ v, state: i === cur ? 'cur' : '' }));
            const predRow = [];
            const dRow = [];
            for (let i = 0; i < N; i++) {
                if (i <= cur) {
                    if (dVals[i] === null) {
                        predRow.push({ v: null });
                    } else {
                        predRow.push({
                            v: mod(arr[i] - dVals[i]), // predicted
                        });
                    }
                } else {
                    predRow.push({ v: null });
                }
                dRow.push({ v: dVals[i], state: dVals[i] !== null && dVals[i] !== 0 ? 'active' : '' });
            }
            const seqTable = {
                type: 'table',
                name: '数列 (7 で割った余り)',
                head: Array.from({ length: N }, (_, i) => i),
                rows: [
                    { name: 'a', cells: aRow },
                    { name: '予想', cells: predRow },
                    { name: 'ずれ d', cells: dRow },
                ],
            };
            // recurrence table
            const coeffHeads = Array.from({ length: N }, (_, i) => `c${i + 1}`);
            // c_j = -C_j を -3..3 で見せる。前のステップから変わった係数は active
            const form = (P, len) => coeffHeads.map((_, j) => (j + 1 <= len ? coeffDisplay(mod(-(P[j + 1] ?? 0))) : null));
            const cv = form(C, L), bv = form(B, B.length - 1);
            const CRow = cv.map((v, j) => (v === null ? null : { v, state: v !== shownC[j] ? 'active' : '' }));
            const BRow = bv.map((v, j) => (v === null ? null : { v, state: v !== shownB[j] ? 'active' : '' }));
            shownC = cv; shownB = bv;
            const recTable = {
                type: 'table',
                name: '漸化式',
                head: coeffHeads,
                rows: [
                    { name: 'C (今)', cells: CRow },
                    { name: 'B (前)', cells: BRow },
                ],
            };
            // state list
            const stateList = {
                type: 'list',
                name: '状態',
                items: [`L = ${L}`, `m = ${m}`, `b = ${b}`],
            };
            return [seqTable, recTable, stateList];
        }

        // initial step
        step(['init'], 'C = 1 (漸化式の長さ 0) から始める。', views());

        for (let n = 0; n < N; n++) {
            cur = n;
            // ずれ d = a_n + Σ C_j a_{n-j} (C は 1 + C_1 x + ... の形)
            let sum = 0;
            for (let j = 1; j <= L; j++) sum = mod(sum + (C[j] ?? 0) * arr[n - j]);
            const d = mod(arr[n] + sum);
            dVals[n] = d;
            const pred = mod(arr[n] - d);
            if (d === 0) {
                m += 1;
                step(['disc', 'ok'], `n = ${n}: 予想 ${pred}、実際 ${arr[n]}。ずれはない。`, views());
                continue;
            }
            const T = C.slice();
            const factor = mod(d * inv[b]);
            const head = `n = ${n}: 予想 ${pred}、実際 ${arr[n]}。ずれ d = ${d}。C から (${d} / ${b}) x^${m} B を引`;
            while (C.length < m + B.length) C.push(0);
            for (let i = 0; i < B.length; i++) C[m + i] = mod(C[m + i] - factor * B[i]);
            if (2 * L <= n) {
                L = n + 1 - L;
                B = T;
                b = d;
                m = 1;
                step(['disc', 'fix', 'grow'], `${head}き、長さを ${L} にする。`, views());
            } else {
                m += 1;
                step(['disc', 'fix'], `${head}く。長さは ${L} のまま。`, views());
            }
        }

        const finalExpr = buildExpr(C);
        step(['end'], `最短の漸化式は ${finalExpr} (長さ ${L})。`, views());

        const result = [];
        for (let j = 1; j <= L; j++) {
            result.push(mod(-(C[j] ?? 0)));
        }
        return result;
    },
});
