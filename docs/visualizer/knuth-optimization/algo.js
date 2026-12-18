Viz.define({
    inputHelp: '山の大きさを 1 行に書く (2〜8 個、1〜20)。',
    presets: [
        { name: '基本の例', text: '10 15 20 5' },
        { name: '6 個', text: '3 1 4 1 5 9' },
        { name: '同じ大きさ', text: '5 5 5 5 5' },
    ],
    random() {
        const len = Viz.rand(5, 8);
        return Viz.randomArray(len, 1, 20);
    },
    parse(text) {
        let a;
        if (Array.isArray(text)) {
            // if input already parsed to an array, use it directly
            a = text;
        } else if (typeof text === 'string') {
            const tokens = text.trim().split(/\s+/);
            const n = tokens.length;
            if (n < 2 || n > 8) return Viz.fail('入力は 2〜8 個の整数でなければなりません');
            a = [];
            for (let t of tokens) {
                const val = parseInt(t, 10);
                if (isNaN(val) || val < 1 || val > 20) return Viz.fail('各値は 1〜20 の整数でなければなりません');
                a.push(val);
            }
        } else {
            return Viz.fail('入力が文字列または配列ではありません');
        }
        return a;
    },
    run(a, step) {
        const N = a.length;
        const pref = [0];
        for (let v of a) pref.push(pref[pref.length - 1] + v);

        const dp = Array.from({ length: N + 1 }, () => Array(N + 1).fill(null));
        const opt = Array.from({ length: N + 1 }, () => Array(N + 1).fill(null));

        let curI = -1, curJ = -1, bestK = -1;
        let tries = 0, full = 0;

        // helper to build tables
        const tableDP = () => {
            const rows = [];
            for (let i = 0; i < N; i++) {
                const cells = [];
                for (let j = 1; j <= N; j++) {
                    const v = dp[i][j];
                    let state = '';
                    if (curI === i && curJ === j) state = 'cur';
                    else if (bestK !== -1 &&
                        ((curI === i && j === bestK) ||
                         (curI === bestK && curJ === j))) state = 'active';
                    if (v === null || v === undefined) cells.push(null);
                    else if (state) cells.push({ v, state });
                    else cells.push(v);
                }
                rows.push({ name: `i = ${i}`, cells });
            }
            return {
                type: 'table',
                name: 'dp[i][j] (区間 [i, j) を 1 つにする費用)',
                head: Array.from({ length: N }, (_, i) => i + 1),
                rows,
            };
        };

        const tableOpt = () => {
            const rows = [];
            for (let i = 0; i < N; i++) {
                const cells = [];
                for (let j = 1; j <= N; j++) {
                    const v = opt[i][j];
                    let state = '';
                    if (curI === i && curJ === j) state = 'cur';
                    else if ((curI === i && j === curJ - 1) ||
                        (i === curI + 1 && curJ === j)) state = 'range';
                    if (v === null || v === undefined) cells.push(null);
                    else if (state) cells.push({ v, state });
                    else cells.push(v);
                }
                rows.push({ name: `i = ${i}`, cells });
            }
            return {
                type: 'table',
                name: 'opt[i][j]',
                head: Array.from({ length: N }, (_, i) => i + 1),
                rows,
            };
        };

        const listTries = () => ({
            type: 'list',
            name: '試した回数',
            items: [tries.toString()],
        });

        const views = () => [tableDP(), tableOpt(), listTries()];

        // base case
        for (let i = 0; i < N; i++) {
            dp[i][i + 1] = 0;
            opt[i][i + 1] = i + 1;
        }
        curI = -1; curJ = -1; bestK = -1;
        step(['init'], '長さ 1 の区間は費用 0。その opt は区間の右端にしておく。', views());

        // main DP
        for (let len = 2; len <= N; len++) {
            for (let i = 0; i + len <= N; i++) {
                const j = i + len;
                let lo = opt[i][j - 1];
                let hi = opt[i + 1][j];
                if (lo < i + 1) lo = i + 1;
                if (hi > j - 1) hi = j - 1;
                const cnt = hi - lo + 1;
                tries += cnt;
                let best = -1;
                let minVal = Infinity;
                const w = pref[j] - pref[i];
                for (let k = lo; k <= hi; k++) {
                    const val = dp[i][k] + dp[k][j] + w;
                    if (val < minVal) {
                        minVal = val;
                        best = k;
                    }
                }
                dp[i][j] = minVal;
                opt[i][j] = best;
                curI = i; curJ = j; bestK = best;
                const msg = `区間 [${i}, ${j}): k を ${lo} から ${hi} まで試す (${cnt} 個)。最小は k = ${best} で、${dp[i][best]} + ${dp[best][j]} + ${w} = ${minVal}。`;
                step(['len', 'range', 'best'], msg, views());
            }
        }

        // compute full naive tries
        for (let len = 2; len <= N; len++) {
            for (let i = 0; i + len <= N; i++) {
                const j = i + len;
                full += j - i - 1;
            }
        }

        // final step
        curI = -1; curJ = -1; bestK = -1;
        step(['end'], `答えは ${dp[0][N]}。k を試した回数は ${tries} 回 (全部試すと ${full} 回)。`, views());

        return dp[0][N];
    },
});
