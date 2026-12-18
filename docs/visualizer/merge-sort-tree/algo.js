Viz.define({
    inputHelp: '1 行目に数列 (8 個まで、0〜20)。2 行目から「count l r x」(A[l] から A[r - 1] の中で x 未満の値を数える) を 1 行ずつ。',
    presets: [
        {
            name: '基本の例',
            text: '5 2 8 1 9 3 7 4\ncount 1 6 5\ncount 0 8 8\ncount 3 5 2',
        },
        {
            name: '同じ値',
            text: '4 4 2 4\ncount 0 4 4\ncount 1 3 5',
        },
        {
            name: '短い数列',
            text: '7 3 5\ncount 0 3 6\ncount 2 3 5',
        },
    ],
    random() {
        const n = Viz.rand(1, 8);
        const vals = Array.from({ length: n }, () => Viz.rand(0, 20));
        const queries = [0, 1].map(() => {
            const l = Viz.rand(0, n - 1);
            return { kind: 'count', args: [l, Viz.rand(l + 1, n), Viz.rand(0, 21)] };
        });
        const text = [
            vals.join(' '),
            ...queries.map(q => `count ${q.args.join(' ')}`),
        ].join('\n');
        return text;
    },
    parse(text) {
        const res = Viz.parseQueries(text, {
            forms: ['count l r x'],
            array: { min: 1, max: 8, lo: 0, hi: 20 },
            maxQ: 4,
        });
        const N = res.a.length;
        for (const { args: [l, r, x] } of res.queries) {
            if (!(0 <= l && l < r && r <= N)) Viz.fail(`0 ≦ l < r ≦ ${N} にしてください`);
            if (!(0 <= x && x <= 21)) Viz.fail('x は 0〜21 にしてください');
        }
        return res;
    },
    run({ a, queries }, step) {
        const N = a.length;
        const size = 1 << Math.ceil(Math.log2(N));
        const tree = Array.from({ length: 2 * size }, () => null);
        const start = new Int32Array(2 * size);
        const end = new Int32Array(2 * size);

        // helpers
        function merge(arr1, arr2) {
            const res = [];
            let i = 0, j = 0;
            while (i < arr1.length && j < arr2.length) {
                if (arr1[i] <= arr2[j]) res.push(arr1[i++]);
                else res.push(arr2[j++]);
            }
            while (i < arr1.length) res.push(arr1[i++]);
            while (j < arr2.length) res.push(arr2[j++]);
            return res;
        }
        function lowerBound(arr, val) {
            let l = 0, r = arr.length;
            while (l < r) {
                const mid = (l + r) >> 1;
                if (arr[mid] < val) l = mid + 1;
                else r = mid;
            }
            return l;
        }
        function formatList(arr) {
            return arr.length ? `[${arr.join(' ')}]` : '[]';
        }
        function getInterval(k) {
            const depth = 31 - Math.clz32(k), width = size >> depth;
            const l = (k - (1 << depth)) * width;
            return [l, l + width];
        }
        // precompute intervals
        for (let k = 1; k < 2 * size; k++) {
            const [l, r] = getInterval(k);
            start[k] = l;
            end[k] = r;
        }

        let activeNode = -1;
        let curNode = -1;
        let visitedDone = new Set();
        let qRange = null;
        const answers = [];

        function views() {
            const nodes = [];
            for (let k = 1; k < 2 * size; k++) {
                const arr = tree[k];
                let label = arr === null ? '…' : arr.length ? arr.join(' ') : '空';
                const stateParts = [];
                if (k === activeNode) stateParts.push('active');
                if (visitedDone.has(k)) stateParts.push('done');
                if (k === curNode) stateParts.push('cur');
                nodes.push({
                    parent: k > 1 ? Math.floor(k / 2) - 1 : -1,
                    label,
                    sub: `[${start[k]}, ${end[k]})`,
                    state: stateParts.join(' '),
                });
            }
            const edges = [];
            for (let k = 2; k < 2 * size; k++) {
                edges.push({ u: Math.floor(k / 2) - 1, v: k - 1 });
            }
            return [
                {
                    type: 'tree',
                    name: 'Merge Sort Tree (下は区間)',
                    nodes,
                    edges,
                },
                {
                    type: 'table',
                    name: '数列',
                    head: Array.from({ length: N }, (_, i) => i),
                    rows: [{ name: 'a', cells: a.map((v, i) => ({ v, state: qRange && qRange[0] <= i && i < qRange[1] ? 'range' : '' })) }],
                },
                {
                    type: 'list',
                    name: '答え',
                    vertical: true,
                    items: answers.map(v => ({ v, state: 'done' })),
                },
            ];
        }

        for (let i = 0; i < size; i++) tree[size + i] = i < N ? [a[i]] : [];
        step(['build'], `葉に値を 1 個ずつ置く。`, views());
        // build inner nodes
        for (let k = size - 1; k >= 1; k--) {
            const lch = 2 * k;
            const rch = 2 * k + 1;
            tree[k] = merge(tree[lch], tree[rch]);
            activeNode = k;
            step(['build'], `頂点 ${k}: ${formatList(tree[lch])} と ${formatList(tree[rch])} をマージして ${formatList(tree[k])}。`, views());
            activeNode = -1;
        }

        // process queries
        for (const { kind, args } of queries) {
            const [lq0, rq0, x0] = args.map(Number);
            const lq = lq0;
            const rq = rq0;
            const x = x0;
            curNode = -1;
            visitedDone = new Set();
            qRange = [lq, rq];
            step(['query'], `count ${lq} ${rq} ${x}: A[${lq}] から A[${rq - 1}] の中で ${x} 未満の値を数える。`, views());

            function dfs(k) {
                const l = start[k];
                const r = end[k];
                if (r <= lq || rq <= l) {
                    curNode = k;
                    step(['out'], `頂点 ${k} [${l}, ${r}) は区間の外なので 0 個。`, views());
                    curNode = -1;
                    return 0;
                }
                if (lq <= l && r <= rq) {
                    curNode = k;
                    const cnt = lowerBound(tree[k], x);
                    visitedDone.add(k);
                    step(['in'], `頂点 ${k} [${l}, ${r}) は全部入る。${formatList(tree[k])} を二分探索して、${x} 未満は ${cnt} 個。`, views());
                    curNode = -1;
                    return cnt;
                } else {
                    curNode = k;
                    step(['part'], `頂点 ${k} [${l}, ${r}) は一部だけ重なるので、2 つの子を調べる。`, views());
                    const left = dfs(2 * k);
                    const right = dfs(2 * k + 1);
                    curNode = -1;
                    return left + right;
                }
            }

            const total = dfs(1);
            step(['query'], `合わせて ${total} 個。`, views());
            answers.push(total);
        }

        return answers;
    },
});
