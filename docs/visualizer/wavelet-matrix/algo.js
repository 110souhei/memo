Viz.define({
    inputHelp: '1 行目に数列 (10 個まで、0〜7)。2 行目から「kth l r k」(A[l] から A[r-1] の中で k 番目 (0 から数える) に小さい値) を 1 行ずつ。',
    presets: [
        {
            name: '基本の例',
            text: '5 4 5 5 2 1 5 6 1 3\nkth 1 7 2\nkth 0 10 9\nkth 4 6 0',
        },
        {
            name: '同じ値が多い',
            text: '3 3 1 3 1\nkth 0 5 2\nkth 1 4 1',
        },
        {
            name: '小さい順',
            text: '0 1 2 3 4 5 6 7\nkth 2 6 3',
        },
    ],
    random() {
        const values = Viz.randomArray(10, 0, 7).trim().split(/\s+/).join(' ');
        const q1l = Viz.rand(0, 9), q1r = Viz.rand(q1l + 1, 10), q1k = Viz.rand(0, q1r - q1l - 1);
        const q2l = Viz.rand(0, 9), q2r = Viz.rand(q2l + 1, 10), q2k = Viz.rand(0, q2r - q2l - 1);
        return `${values}\nkth ${q1l} ${q1r} ${q1k}\nkth ${q2l} ${q2r} ${q2k}`;
    },
    parse(text) {
        const res = Viz.parseQueries(text, {
            forms: ['kth l r k'],
            array: { min: 1, max: 10, lo: 0, hi: 7 },
            maxQ: 4,
        });
        const N = res.a.length;
        for (const { args: [l, r, k] } of res.queries) {
            if (!(0 <= l && l < r && r <= N)) Viz.fail(`0 ≦ l < r ≦ ${N} にしてください`);
            if (!(0 <= k && k < r - l)) Viz.fail('k は 0 以上 r - l 未満にしてください');
        }
        return res;
    },
    run({ a, queries }, step) {
        const N = a.length, B = 3;
        const order = [], bits = [], Z = [], pref = [];
        const answers = [];
        let built = 0, qLevel = -1, qL = 0, qR = 0, decided = -1;

        function views() {
            const rows = [];
            for (let i = 0; i < B; i++) {
                const st = j => (i === qLevel && qL <= j && j < qR ? (i === decided ? 'cur' : 'range') : '');
                rows.push({ name: `段 ${i} の並び`, cells: Array.from({ length: N }, (_, j) => (i < built ? { v: order[i][j], state: st(j) } : null)) });
                rows.push({ name: `段 ${i} のビット`, cells: Array.from({ length: N }, (_, j) => (i < built ? { v: bits[i][j], state: st(j) } : null)) });
            }
            return [
                { type: 'table', name: '段ごとの並びとビット', head: Array.from({ length: N }, (_, j) => j), rows },
                { type: 'list', name: 'Z (段ごとの 0 の個数)', items: Z.map((z, i) => `段 ${i}: ${z}`), vertical: true },
                { type: 'list', name: '答え', items: answers.map(v => ({ v, state: 'done' })), vertical: true },
            ];
        }

        let cur = a.slice();
        for (let i = 0; i < B; i++) {
            const bit = B - 1 - i;
            order[i] = cur;
            bits[i] = cur.map(v => (v >> bit) & 1);
            pref[i] = [0];
            for (let j = 0; j < N; j++) pref[i].push(pref[i][j] + (bits[i][j] === 0 ? 1 : 0));
            Z[i] = pref[i][N];
            cur = cur.filter((_, j) => bits[i][j] === 0).concat(cur.filter((_, j) => bits[i][j] === 1));
            built = i + 1;
            step(['build', 'zeros'], `段 ${i}: 桁 ${bit} のビットを書き、0 のものを前、1 のものを後ろへ並べる。0 は ${Z[i]} 個。`, views());
        }

        for (const { args: [l, r, k0] } of queries) {
            let L = l, R = r, k = k0, val = 0;
            qLevel = 0; qL = L; qR = R; decided = -1;
            step(['kth'], `kth ${l} ${r} ${k0}: A[${l}] から A[${r - 1}] で ${k0} 番目に小さい値を求める。`, views());
            for (let i = 0; i < B; i++) {
                const p = pref[i], c = p[R] - p[L];
                qLevel = i; qL = L; qR = R; decided = i;
                let nl, nr;
                if (k < c) {
                    nl = p[L]; nr = p[R];
                    val = val * 2;
                    step(['cnt', 'go0'], `段 ${i}: [${L}, ${R}) の 0 は ${c} 個。k = ${k} < ${c} なので桁は 0。区間は [${nl}, ${nr})。`, views());
                } else {
                    nl = Z[i] + (L - p[L]); nr = Z[i] + (R - p[R]);
                    val = val * 2 + 1;
                    step(['cnt', 'go1'], `段 ${i}: [${L}, ${R}) の 0 は ${c} 個。k = ${k} ≥ ${c} なので桁は 1。k は ${k - c}、区間は [${nl}, ${nr})。`, views());
                    k -= c;
                }
                L = nl; R = nr;
            }
            answers.push(val);
            qLevel = -1;
            step(['ans'], `答えは ${val} (2 進で ${val.toString(2).padStart(B, '0')})。`, views());
        }
        return answers;
    },
});
