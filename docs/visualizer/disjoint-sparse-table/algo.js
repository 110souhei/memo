Viz.define({
    inputHelp: '1 行目に数列 (2〜16 個、0〜20)。2 行目から「sum l r」を 1 行ずつ (A[l] から A[r] までの和。両端を含む)。',
    presets: [
        {
            name: '基本の例',
            text:
                '3 1 4 1 5 9 2 6\n' +
                'sum 1 6\n' +
                'sum 2 3\n' +
                'sum 4 7\n' +
                'sum 5 5',
        },
        {
            name: '長い数列',
            text:
                '2 7 1 8 2 8 1 8 2 8 4 5\n' +
                'sum 3 10\n' +
                'sum 8 11\n' +
                'sum 6 7',
        },
        {
            name: '短い数列',
            text:
                '5 2 8\n' +
                'sum 0 2\n' +
                'sum 0 1',
        },
    ],
    random() {
        const len = Viz.rand(8, 12);
        const arrayText = Viz.randomArray(len, 0, 9);
        const qs = [];
        for (let i = 0; i < 3; i++) {
            const l = Viz.rand(0, len - 1);
            const r = Viz.rand(l, len - 1);
            qs.push(`sum ${l} ${r}`);
        }
        return arrayText + '\n' + qs.join('\n');
    },
    parse(text) {
        return Viz.parseQueries(text, {
            forms: ['sum l r'],
            array: { min: 2, max: 16, lo: 0, hi: 20 },
            maxQ: 6,
        });
    },
    run({ a, queries }, step) {
        const A = a;
        const N = A.length;
        // number of levels: smallest L >= 1 with 2^L >= N
        let L = 0;
        while ((1 << L) < N) L++;
        const T = Array.from({ length: L }, () => Array(N).fill(null));
        const answers = [];

        // state tracking
        const activeRows = Array.from({ length: L }, () => Array(N).fill(false));
        const doneRows = Array.from({ length: L }, () => Array(N).fill(false));
        const rangeSet = new Set();

        function clearActive() {
            for (let k = 0; k < L; k++) {
                for (let i = 0; i < N; i++) {
                    activeRows[k][i] = false;
                }
            }
        }

        function views() {
            const rows = [];
            for (let k = 0; k < L; k++) {
                const cells = T[k].map((v, i) => {
                    if (v === null) return null;
                    let st = '';
                    if (doneRows[k][i]) st += 'done';
                    else if (activeRows[k][i]) st += 'active';
                    else if (k === 0 && rangeSet.has(i)) st += 'range';
                    return st ? { v, state: st } : v;
                });
                rows.push({ name: `段 ${k}`, cells });
            }
            return [
                {
                    type: 'table',
                    name: 'T',
                    head: Array.from({ length: N }, (_, i) => i),
                    rows,
                },
                { type: 'list', name: '答え', items: answers.map(v => ({ v })) },
            ];
        }


        // build base: level 0
        for (let i = 0; i < N; i++) T[0][i] = A[i];
        step(['base'], '段 0 は数列そのもの。', views());

        // build higher levels
        for (let k = 1; k < L; k++) {
            const block = 1 << (k + 1);
            const half = 1 << k;
            for (let m = half; m < N; m += block) { // left part
                let sum = 0;
                const s = Math.max(0, m - half);
                clearActive();
                for (let i = m - 1; i >= s; i--) {
                    sum += A[i];
                    T[k][i] = sum;
                    activeRows[k][i] = true;
                }
                rangeSet.clear();
                step(
                    ['build', 'left'],
                    `段 ${k}: 真ん中 ${m} から左へ、${m - 1} から ${s} まで累積する。`,
                    views()
                );
            }
            for (let m = half; m < N; m += block) { // right part
                let sum = 0;
                const e = Math.min(N - 1, m + half - 1);
                clearActive();
                for (let i = m; i <= e; i++) {
                    sum += A[i];
                    T[k][i] = sum;
                    activeRows[k][i] = true;
                }
                rangeSet.clear();
                step(
                    ['build', 'right'],
                    `段 ${k}: 真ん中 ${m} から右へ、${m} から ${e} まで累積する。`,
                    views()
                );
            }
        }

        // function to get msb index
        function msb(x) {
            let k = 0;
            while (x >= 2) {
                x >>= 1;
                k++;
            }
            return k;
        }

        // answer queries
        for (const { kind, args } of queries) {
            const [l, r] = args;
            if (kind === 'sum') {
                if (l === r) {
                    const res = A[l];
                    answers.push(res);
                    clearActive();
                    rangeSet.clear();
                    for (let i = l; i <= r; i++) rangeSet.add(i);
                    step(
                        ['one'],
                        `l = r = ${l} なので、答えは A[${l}] = ${res}。`,
                        views()
                    );
                } else {
                    const k = msb(l ^ r);
                    const res = T[k][l] + T[k][r];
                    answers.push(res);
                    clearActive();
                    rangeSet.clear();
                    for (let i = l; i <= r; i++) rangeSet.add(i);
                    step(
                        ['level'],
                        `${l} XOR ${r} = ${l ^ r}。いちばん上の 1 は ${k} 桁目 (0 から数える) なので、段 ${k} を使う。`,
                        views()
                    );
                    doneRows[k][l] = true;
                    doneRows[k][r] = true;
                    rangeSet.clear();
                    step(
                        ['ans'],
                        `T[${k}][${l}] + T[${k}][${r}] = ${T[k][l]} + ${T[k][r]} = ${res}。`,
                        views()
                    );
                }
            }
        }

        step([], '全部の質問に答えた。', views());
        return answers;
    },
});
