Viz.define({
    inputHelp: '1 行目に数列 (12 個まで、1〜9)。2 行目から「count l r」を 1 行ずつ (A[l] から A[r-1] の中の違う値の個数)。',
    presets: [
        {
            name: '基本の例',
            text: '1 2 1 3 2 4 1 3 5 2\ncount 6 10\ncount 0 4\ncount 3 9\ncount 1 6\ncount 5 8',
        },
        {
            name: '短い区間',
            text: '3 3 1 2 2 1 4\ncount 4 6\ncount 0 2\ncount 2 5\ncount 5 7',
        },
        {
            name: '同じ左端',
            text: '5 1 5 2 5 3 5 4\ncount 0 8\ncount 0 3\ncount 0 5',
        },
    ],
    random() {
        const a = Array.from({ length: 10 }, () => Viz.rand(1, 5)).join(' ');
        const qs = Array.from({ length: 4 }, () => {
            const l = Viz.rand(0, 9);
            const r = Viz.rand(l + 1, 10);
            return `count ${l} ${r}`;
        }).join('\n');
        return `${a}\n${qs}`;
    },
    parse(text) {
        return Viz.parseQueries(text, {
            forms: ['count l r'],
            array: { min: 1, max: 12, lo: 1, hi: 9 },
            maxQ: 8,
        });
    },
    run({ a, queries }, step) {
        const N = a.length;
        const Q = queries.length;
        const width = Math.max(1, Math.ceil(N / Math.sqrt(Q)));

        // Check bounds of queries
        for (const q of queries) {
            const l = q.args[0];
            const r = q.args[1];
            if (l < 0 || l >= r || r > N) {
                Viz.fail(`0 ≦ l < r ≦ ${N} にしてください`);
            }
        }

        // Prepare sorted queries
        const sorted = queries.map((q, idx) => ({
            l: q.args[0],
            r: q.args[1],
            block: Math.floor(q.args[0] / width),
            origIdx: idx,
            answer: null,
        })).sort((x, y) => {
            if (x.block !== y.block) return x.block - y.block;
            if (x.r !== y.r) return x.r - y.r;
            return x.origIdx - y.origIdx;
        });

        // State variables
        const freq = Array(10).fill(0); // 1..9
        let distinct = 0;
        let L = 0, R = 0;
        let cur = -1;
        let moves = 0;
        let processingIdx = -1; // index in sorted array of current query
        const answers = Array(Q).fill(null);

        // Helpers
        function add(i) {
            const val = a[i];
            freq[val]++;
            if (freq[val] === 1) distinct++;
            moves++;
        }
        function del(i) {
            const val = a[i];
            freq[val]--;
            if (freq[val] === 0) distinct--;
            moves++;
        }

        // Build views
        function views() {
            // Main array view
            const headA = Array.from({ length: N }, (_, i) => i);
            const rowsA = [
                {
                    name: 'A',
                    cells: headA.map((v, i) => ({
                        v,
                        state: (() => {
                            let s = '';
                            if (i >= L && i < R) s += 'range';
                            if (i === cur) s += ' cur';
                            return s || undefined;
                        })(),
                    })),
                },
            ];

            // Sorted queries view
            const headQ = ['l', 'r', 'ブロック', '答え'];
            const rowsQ = sorted.map((q, idx) => {
                const cellState = (idx < processingIdx) ? 'done' : (idx === processingIdx ? 'active' : undefined);
                const toCell = v => ({ v, state: cellState });
                return {
                    name: `質問 ${q.origIdx + 1}`,
                    cells: [toCell(q.l), toCell(q.r), toCell(q.block), toCell(q.answer)],
                };
            });

            // Distinct count view
            const distinctVals = Array.from(new Set(a)).sort((x, y) => x - y);
            const headC = distinctVals;
            const rowC = {
                name: '個数',
                cells: distinctVals.map(v => freq[v]),
            };

            // Result list view
            const list = {
                type: 'list',
                name: '違う値の個数',
                items: answers.map(v => ({ v })),
                vertical: true,
            };

            return [
                { type: 'table', name: '数列 A', head: headA, rows: rowsA },
                { type: 'table', name: '質問 (並べた順)', head: headQ, rows: rowsQ },
                { type: 'table', name: 'count', head: headC, rows: [rowC] },
                list,
            ];
        }

        // Initial step after sorting
        step(['sort'],
            `質問を、l のブロック (幅 ${width}) と r の順に並べる。区間は空から始める。`,
            views()
        );

        // Initialisation step
        step(['init'],
            `L ← R ← 0、count は全て 0、答えは 0。`,
            views()
        );

        // Process each query
        for (let sIdx = 0; sIdx < sorted.length; sIdx++) {
            const q = sorted[sIdx];
            processingIdx = sIdx;
            step(['query'],
                `質問 ${q.origIdx + 1}: 区間 [${q.l}, ${q.r}) へ動かす。`,
                views()
            );

            // Move L to l (add left)
            while (L > q.l) {
                L--;
                cur = L;
                add(L);
                step(['add'],
                    `A[${L}] = ${a[L]} を入れる。count は ${freq[a[L]]} になり、違う値は ${distinct} 個。`,
                    views()
                );
            }
            // Move R to r (add right)
            while (R < q.r) {
                cur = R;
                add(R);
                R++;
                step(['add'],
                    `A[${R - 1}] = ${a[R - 1]} を入れる。count は ${freq[a[R - 1]]} になり、違う値は ${distinct} 個。`,
                    views()
                );
            }
            // Move L to l (delete left)
            while (L < q.l) {
                cur = L;
                del(L);
                L++;
                step(['del'],
                    `A[${L - 1}] = ${a[L - 1]} を出す。count は ${freq[a[L - 1]]} になり、違う値は ${distinct} 個。`,
                    views()
                );
            }
            // Move R to r (delete right)
            while (R > q.r) {
                R--;
                cur = R;
                del(R);
                step(['del'],
                    `A[${R}] = ${a[R]} を出す。count は ${freq[a[R]]} になり、違う値は ${distinct} 個。`,
                    views()
                );
            }

            // Answer this query
            q.answer = distinct;
            answers[q.origIdx] = distinct;
            step(['ans'],
                `区間が [${q.l}, ${q.r}) になった。答えは ${distinct}。`,
                views()
            );
        }

        // Final step
        processingIdx = sorted.length;
        step([],
            `全部の質問に答えた。端を動かした回数は ${moves} 回。`,
            views()
        );

        return answers;
    },
});
