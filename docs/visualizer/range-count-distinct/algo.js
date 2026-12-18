/* range-count-distinct.js - Visualizer for static range count distinct */
Viz.define({
    inputHelp: '1 行目に数列 (最大10個、1〜5)。2 行目以降は「count l r」(A[l]〜A[r-1] の値の種類数) を 1 行ずつ記述してください。',
    presets: [
        {
            name: '基本の例',
            text:
                '1 2 1 3 2 2 4 1\ncount 0 4\ncount 2 6\ncount 1 8\ncount 5 6',
        },
        {
            name: '全部同じ',
            text: '3 3 3 3 3\ncount 0 5\ncount 1 3',
        },
        {
            name: '全部違う',
            text: '1 2 3 4 5\ncount 0 5\ncount 2 4',
        },
    ],
    random() {
        const n = 9;
        const A = Array.from({ length: n }, () => Viz.rand(1, 4));
        let txt = `${A.join(' ')}\n`;
        for (let i = 0; i < 3; i++) {
            const l = Viz.rand(0, n - 1);
            const r = Viz.rand(l + 1, n);
            txt += `count ${l} ${r}\n`;
        }
        return txt.trim();
    },
    parse(text) {
        return Viz.parseQueries(text, {
            forms: ['count l r'],
            array: { min: 1, max: 10, lo: 1, hi: 5 },
            maxQ: 5,
        });
    },
    run({ a, queries }, step) {
        const N = a.length;
        const Q = queries.length;

        /* prev: compute p */
        let p = Array(N).fill(0);
        const last = new Map();
        for (let i = 0; i < N; ++i) {
            const v = a[i];
            if (last.has(v)) p[i] = last.get(v) + 1;
            else p[i] = 0;
            last.set(v, i);
        }

        /* sort: sort queries by r */
        let sorted = queries.map((q, idx) => ({
            idx,
            l: q.args[0],
            r: q.args[1],
        }));
        sorted.sort((x, y) => x.r - y.r);

        /* BIT (Fenwick) helpers */
        function Fenwick(n) {
            this.n = n;
            this.bit = Array(n + 1).fill(0);
        }
        Fenwick.prototype.add = function (i, delta) {
            for (++i; i <= this.n; i += i & -i) this.bit[i] += delta;
        };
        Fenwick.prototype.sum = function (i) {
            let s = 0;
            for (; i > 0; i -= i & -i) s += this.bit[i];
            return s;
        };
        let bit = new Fenwick(N);
        let freq = Array(N).fill(0);
        let added = Array(N).fill(false);

        /* answers */
        let ans = Array(Q);
        let ansList = Array(Q).fill('');
        let curAdd = null; // current added index for step
        let curL = -1, curR = -1; // the query being answered

        function views() {
            /* 数列テーブル */
            const numRows = [
                {
                    name: 'a',
                    cells: a.map((v, i) => ({ v, state: curL >= 0 && curL <= i && i < curR ? 'range' : '' })),
                },
                {
                    name: 'p',
                    cells: p.map((v, i) => {
                        const c = { v, state: '' };
                        if (curAdd !== null && i === curAdd) c.state = 'active';
                        return c;
                    }),
                },
                {
                    name: '足した',
                    cells: added.map((flag, i) => {
                        if (!flag) return null;
                        const c = { v: '✓', state: 'done' };
                        if (curAdd !== null && i === curAdd) c.state = 'active';
                        return c;
                    }),
                },
            ];
            const numberTable = {
                type: 'table',
                name: '数列',
                head: [...Array(N).keys()],
                rows: numRows,
            };

            /* BITテーブル */
            const bitRows = [
                {
                    name: '個数',
                    cells: freq.map((cnt, i) => {
                        const c = { v: cnt, state: '' };
                        if (curAdd !== null && p[curAdd] === i) c.state = 'active';
                        if (curL >= 0 && i <= curL) c.state = 'range';
                        return c;
                    }),
                },
            ];
            const bitTable = {
                type: 'table',
                name: 'BIT が数える個数 (位置 k に足した数)',
                head: [...Array(N).keys()],
                rows: bitRows,
            };

            /* 答えリスト */
            const listView = {
                type: 'list',
                name: '答え',
                items: ansList,
                vertical: true,
            };

            return [numberTable, bitTable, listView];
        }


        /* prev */
        step(
            ['prev'],
            `各位置の p を求める: ${p.join(' ')}。`,
            views()
        );

        /* sort */
        step(
            ['sort'],
            `質問を右端の小さい順に並べる: ${sorted
                .map(q => `[${q.l}, ${q.r})`)
                .join(', ')}。`,
            views()
        );

        /* add / answer */
        let qPtr = 0;
        for (let i = 0; i < N; ++i) {
            /* add step */
            const pi = p[i];
            bit.add(pi, 1);
            freq[pi] += 1;
            added[i] = true;
            curAdd = i;
            step(
                ['add'],
                `i = ${i}: a[${i}] = ${a[i]}。位置 p[${i}] = ${pi} に 1 を足す。`,
                views()
            );
            curAdd = null;

            /* answer queries with r == i+1 */
            while (qPtr < Q && sorted[qPtr].r === i + 1) {
                const { idx, l, r } = sorted[qPtr];
                const c = bit.sum(l + 1);
                const res = c - l;
                ans[idx] = res;
                ansList[idx] = `[${l}, ${r}): ${res}`;
                curL = l;
                curR = r;
                step(
                    ['answer'],
                    `[${l}, ${r}): p が ${l} 以下の位置は ${c} 個。${l} を引いて ${res} 種類。`,
                    views()
                );
                curL = -1;
                qPtr += 1;
            }
        }

        /* 最後のステップ（全質問に答えた） */
        step(
            [],
            `全部の質問に答えた。`,
            views()
        );

        return ans;
    },
});
