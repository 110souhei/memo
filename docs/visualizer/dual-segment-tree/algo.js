/**
 * 双対セグメント木 (区間に足して 1 点を取る)
 * ソース: DataStructure/dual-segment-tree.hpp
 */
Viz.define({
    inputHelp:
        '1 行目に数列 (8 個まで、0〜9)。2 行目から「add l r x」(A[l] から A[r-1] に x を足す) か「get i」(A[i] の値) を 1 行ずつ。',
    presets: [
        {
            name: '基本の例',
            text: [
                '3 1 4 1 5 9 2 6',
                'add 1 7 2',
                'get 3',
                'add 0 4 -1',
                'get 0',
                'get 6',
            ].join('\n'),
        },
        {
            name: '全体に足す',
            text: [
                '5 5 5 5',
                'add 0 4 3',
                'get 2',
                'add 1 2 1',
                'get 1',
            ].join('\n'),
        },
        {
            name: '端の区間',
            text: [
                '1 2 3 4 5 6',
                'add 5 6 4',
                'get 5',
                'add 0 1 4',
                'get 0',
            ].join('\n'),
        },
    ],
    random() {
        const N = 8;
        const base = Array.from({ length: N }, () => Viz.rand(0, 9));
        const M = 4;
        const lines = [base.join(' ')];
        for (let q = 0; q < M; q++) {
            if (Viz.rand(0, 1) === 0) {
                const l = Viz.rand(0, N - 1);
                const r = Viz.rand(l + 1, N);
                const x = Viz.rand(-5, 5);
                lines.push(`add ${l} ${r} ${x}`);
            } else {
                const i = Viz.rand(0, N - 1);
                lines.push(`get ${i}`);
            }
        }
        return lines.join('\n');
    },
    parse(text) {
        const res = Viz.parseQueries(text, {
            forms: ['add l r x', 'get i'],
            array: { min: 1, max: 8, lo: 0, hi: 9 },
            maxQ: 6,
        });
        const N = res.a.length;
        for (const q of res.queries) {
            if (q.kind === 'add') {
                const [l, r, x] = q.args;
                if (l < 0 || r > N || l >= r) {
                    throw Viz.fail(`0 ≦ l < r ≦ ${N} にしてください`);
                }
                if (x < -9 || x > 9) {
                    throw Viz.fail('x は -9〜9 にしてください');
                }
            } else {
                const [i] = q.args;
                if (i < 0 || i >= N) {
                    throw Viz.fail(`i は 0 以上 ${N - 1} 以下にしてください`);
                }
            }
        }
        return res;
    },
    run({ a: baseA, queries }, step) {
        const N = baseA.length;
        let size = 1;
        while (size < N) size <<= 1;

        // SegTree structures
        const memo = new Int32Array(2 * size); // index 0 unused
        for (let k = size; k < 2 * size; k++) memo[k] = 0;
        const left = new Int32Array(2 * size);
        const right = new Int32Array(2 * size);
        for (let k = size; k < 2 * size; k++) {
            left[k] = k - size;
            right[k] = k - size + 1;
        }
        for (let k = size - 1; k >= 1; k--) {
            left[k] = left[k << 1];
            right[k] = right[(k << 1) | 1];
        }

        for (let i = 0; i < N; i++) memo[size + i] = baseA[i];
        const active = new Set(); // nodes updated in current add
        const done = new Set(); // nodes on the path of the current get
        let curLeaf = null, range = null;
        const answers = [];

        function calcActual() {
            const actual = [];
            for (let i = 0; i < N; i++) {
                let sum = 0;
                for (let cur = size + i; cur >= 1; cur >>= 1) sum += memo[cur];
                actual.push({ v: sum, state: range && range[0] <= i && i < range[1] ? 'range' : '' });
            }
            return actual;
        }

        function views() {
            const nodes = [];
            for (let k = 1; k < 2 * size; k++) {
                const state = [];
                if (active.has(k)) state.push('active');
                if (done.has(k)) state.push('done');
                if (curLeaf === k) state.push('cur');
                nodes.push({
                    parent: Math.floor(k / 2) - 1,
                    label: k >= size && k - size >= N ? '-' : String(memo[k]),
                    sub: `[${left[k]}, ${right[k]})`,
                    state: state.join(' '),
                });
            }
            return [
                { type: 'tree', name: 'メモ (下は区間)', nodes },
                { type: 'table', name: '数列 A (実際の値)', head: [...Array(N).keys()], rows: [{ name: 'A', cells: calcActual() }] },
                { type: 'list', name: '答え', items: answers.map(v => ({ v, state: 'done' })), vertical: true },
            ];
        }

        for (const q of queries) {
            active.clear(); done.clear(); curLeaf = null; range = null;
            if (q.kind === 'add') {
                const [l0, r0, x] = q.args;
                range = [l0, r0];
                step(['add'], `add ${l0} ${r0} ${x}: [${l0}, ${r0}) をちょうど覆う頂点を探す。`, views());
                const touch = (k, key) => {
                    memo[k] += x;
                    active.add(k);
                    step([key], `頂点 ${k} の区間 [${left[k]}, ${right[k]}) は全部入るので、メモに ${x} を足して ${memo[k]}。`, views());
                };
                for (let l = l0 + size, r = r0 + size; l < r; l >>= 1, r >>= 1) {
                    if (l & 1) touch(l++, 'left');
                    if (r & 1) touch(--r, 'right');
                }
            } else {
                const [i] = q.args;
                const leaf = size + i;
                const values = [];
                for (let cur = leaf; cur >= 1; cur >>= 1) {
                    values.push(memo[cur]);
                    done.add(cur);
                }
                const total = values.reduce((s, v) => s + v, 0);
                answers.push(total);
                curLeaf = leaf;
                step(['get'], `get ${i}: 葉から根までのメモは ${values.map(v => (v < 0 ? `(${v})` : v)).join(' + ')} = ${total}。`, views());
            }
        }
        active.clear(); done.clear(); curLeaf = null; range = null;
        step([], '全部の操作が終わった。', views());
        return answers;
    },
});
