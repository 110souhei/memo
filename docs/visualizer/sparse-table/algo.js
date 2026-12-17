// docs/visualizer/sparse-table/algo.js
/*
  title: Sparse Table
  lead: 長さが 2 のべき乗の区間の最小値を全部作っておき、どんな区間の最小値も 2 つを見るだけで答える。
  source: DataStructure/sparse-table.hpp
  complexity: 構築 O(N log N), 1 回の質問 O(1)

  ... (the rest of the page documentation) ...
*/

Viz.define({
    inputHelp: '1 行目に数列 (12 個まで、0〜99)。2 行目から「min l r」を 1 行ずつ (A[l] から A[r-1] までの最小値) で入力してください。',

    // 規定の preset
    presets: [
        {
            name: '基本の例',
            text:
                '5 3 8 6 2 7 4 9 1 5\n' +
                'min 0 4\n' +
                'min 2 9\n' +
                'min 5 8\n' +
                'min 3 4',
        },
        {
            name: '同じ値',
            text:
                '4 4 2 2 6 6\n' +
                'min 0 6\n' +
                'min 1 5\n' +
                'min 4 6',
        },
        {
            name: '短い数列',
            text:
                '3 1 2\n' +
                'min 0 2\n' +
                'min 1 3\n' +
                'min 0 3',
        },
    ],

    random() {
        const N = Viz.rand(2, 12);
        const arr = [];
        for (let i = 0; i < N; ++i) arr.push(Viz.rand(0, 99));
        const q = Viz.rand(1, 8);
        const lines = [arr.join(' ')];
        for (let i = 0; i < q; ++i) {
            const l = Viz.rand(0, N - 1);
            const r = Viz.rand(l + 1, N);
            lines.push(`min ${l} ${r}`);
        }
        return lines.join('\n');
    },

    parse(text) {
        const res = Viz.parseQueries(text, {
            forms: ['min l r'],
            array: { min: 1, max: 12, lo: 0, hi: 99 },
            maxQ: 8,
        });

        const { a, queries } = res;
        const N = a.length;
        queries.forEach((q, idx) => {
            if (q.kind !== 'min')
                Viz.fail(`第 ${idx + 1} 行目に「min l r」を入力してください`);
            const [l, r] = q.args;
            if (l < 0 || l >= r || r > N)
                Viz.fail(`0 ≦ l < r ≦ ${N} にしてください`);
        });
        return res;
    },

    run({ a, queries }, step) {
        const N = a.length;
        const K = Math.floor(Math.log2(N));
        const T = Array.from({ length: K + 1 }, () => Array(N).fill(null));

        // base row
        for (let i = 0; i < N; ++i) T[0][i] = a[i];

        // state holders for view rendering
        let curCell = null;          // {k, i}
        let activeCells = null;      // [[{k,i}, ...]]
        let usedCells = [];          // 答えに使ったマス
        let rangeL = null, rangeR = null;
        const answers = [];

        function makeRows() {
            const rows = [];
            for (let k = 0; k <= K; ++k) {
                const name = `k = ${k} (長さ ${1 << k})`;
                const cells = [];
                for (let i = 0; i < N; ++i) {
                    const val = T[k][i];
                    const stateTokens = [];
                    if (usedCells.some(c => c.k === k && c.i === i)) stateTokens.push('done');
                    if (
                        curCell &&
                        curCell.k === k &&
                        curCell.i === i
                    )
                        stateTokens.push('cur');
                    if (activeCells) {
                        for (const ac of activeCells) {
                            if (ac.k === k && ac.i === i) stateTokens.push('active');
                        }
                    }
                    if (
                        rangeL !== null && !stateTokens.length &&
                        k === 0 &&
                        i >= rangeL &&
                        i < rangeR
                    )
                        stateTokens.push('range');
                    cells.push(
                        val === null ? null : {
                            v: val,
                            state: stateTokens.join(' '),
                        }
                    );
                }
                rows.push({ name, cells });
            }
            return rows;
        }

        function views() {
            return [
                {
                    type: 'table',
                    name: 'T[k][i] (位置 i から長さ 2^k の最小値)',
                    head: Array.from({ length: N }, (_, i) => i),
                    rows: makeRows(),
                },
                {
                    type: 'list',
                    name: '答え',
                    items: answers.map(v => ({ v, state: 'done', group: 0 })),
                },
            ];
        }

        // initial state
        step(['base'], '長さ 1 の区間の最小値は、数列そのもの。', views());

        // build sparse table
        for (let k = 1; k <= K; ++k) {
            const len = 1 << k;
            const half = 1 << (k - 1);
            for (let i = 0; i + len <= N; ++i) {
                const a1 = T[k - 1][i];
                const a2 = T[k - 1][i + half];
                const c = Math.min(a1, a2);
                curCell = { k, i };
                activeCells = [
                    { k: k - 1, i },
                    { k: k - 1, i: i + half },
                ];
                T[k][i] = c;
                step(
                    ['build', 'cell'],
                    `T[${k}][${i}] = min(${a1}, ${a2}) = ${c}。区間 [${i}, ${i + len}) の最小値。`,
                    views()
                );
                curCell = null;
                activeCells = null;
            }
        }

        // answer queries
        for (const q of queries) {
            const [l, r] = q.args;
            const d = r - l;
            const k = Math.floor(Math.log2(d));
            const p = 1 << k;
            const cell1 = T[k][l];
            const cell2 = T[k][r - p];
            const ans = Math.min(cell1, cell2);
            rangeL = l;
            rangeR = r;
            step(
                ['len'],
                `区間 [${l}, ${r}) の長さは ${d}。2^${k} = ${p} が ${d} 以下の最大なので、k = ${k}。`,
                views()
            );
            answers.push(ans);
            usedCells = [{ k, i: l }, { k, i: r - p }];
            step(
                ['ans'],
                `区間 [${l}, ${l + p}) の最小値は ${cell1}、[${r - p}, ${r}) の最小値は ${cell2}。答えは min(${cell1}, ${cell2}) = ${ans}。`,
                views()
            );
            rangeL = rangeR = null;
            usedCells = [];
        }

        step([], '全部の質問に答えた。', views());
        return answers;
    },
});
