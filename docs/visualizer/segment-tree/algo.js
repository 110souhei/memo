Viz.define({
    inputHelp: '1 行目に数列 (8 個まで、0〜99)。2 行目から操作を 1 行ずつ: 「set p x」は A[p] を x にする、「min l r」は A[l] から A[r-1] までの最小値。',
    presets: [
        {
            name: '基本の例',
            text: '5 3 8 6 2 7 4 9\nmin 1 7\nset 4 10\nmin 2 6\nmin 0 8',
        },
        {
            name: '端の区間',
            text: '4 1 3 9 5 6 2 8\nmin 3 4\nmin 5 8\nmin 1 5',
        },
        {
            name: '葉が余る',
            text: '7 2 5 9 4\nmin 0 5\nset 1 8\nmin 1 4',
        },
    ],
    random() {
        const N = Viz.rand(1, 8);
        const arr = Viz.randomArray(N, 0, 99);
        const Q = Viz.rand(1, 6);
        const ops = [];
        for (let i = 0; i < Q; i++) {
            if (Viz.rand(0, 1) === 0) {
                const p = Viz.rand(0, N - 1);
                const x = Viz.rand(0, 99);
                ops.push(`set ${p} ${x}`);
            } else {
                const l = Viz.rand(0, N - 1);
                const r = Viz.rand(l + 1, N);
                ops.push(`min ${l} ${r}`);
            }
        }
        return `${arr}\n${ops.join('\n')}`;
    },

    parse(text) {
        return Viz.parseQueries(text, {
            forms: ['set p x', 'min l r'],
            array: { min: 1, max: 8, lo: 0, hi: 99 },
            maxQ: 6,
        });
    },

    run({ a, queries }, step) {
        const N = a.length;
        a = a.slice();

        // size is the smallest power of two >= N
        let size = 1;
        while (size < N) size <<= 1;

        // array t of tree nodes
        const t = Array(2 * size).fill(Infinity);
        const leafIdx = (p) => size + p;

        // leaf values
        for (let i = 0; i < N; i++) t[leafIdx(i)] = a[i];

        // build from bottom
        for (let k = size - 1; k >= 1; k--) {
            t[k] = Math.min(t[2 * k], t[2 * k + 1]);
        }

        // state arrays per vertex
        const active = Array(t.length).fill(false);
        const done = Array(t.length).fill(false);
        const cur = Array(t.length).fill(false);
        const answers = [];

        let queryInfo = null; // {l, r} for current min query or null
        let curAns = Infinity;

        // helper to format Infinity
        const fmt = (v) => (v === Infinity ? '∞' : String(v));

        function views() {
            // tree view
            const nodes = [];
            for (let i = 1; i < t.length; i++) {
                const arrayIdx = i - 1; // index in nodes array
                const parentIdx = arrayIdx === 0 ? -1 : Math.floor((arrayIdx - 1) / 2);
                const label = t[i] === Infinity ? '∞' : String(t[i]);
                nodes.push({
                    parent: parentIdx,
                    label,
                    sub: `${i}`,
                    state:
                        (active[i] ? ' active' : '') +
                        (done[i] ? ' done' : '') +
                        (cur[i] ? ' cur' : ''),
                    group: 0,
                });
            }
            // array table
            const rows = [
                {
                    name: 'A',
                    cells: a.map((v, idx) => ({
                        v,
                        state: queryInfo && idx >= queryInfo.l && idx < queryInfo.r
                            ? 'range'
                            : '',
                    })),
                },
            ];

            // list ans (current min while running or after finished)
            const listAns = queryInfo && curAns !== Infinity ? [curAns] : [];

            // list answers so far
            const listAnswers = [...answers];

            return [
                {
                    type: 'tree',
                    name: 't (頂点の番号は上から順)',
                    nodes,
                },
                { type: 'table', name: '数列 A', head: [...Array(N).keys()], rows },
                { type: 'list', name: 'ans', items: listAns, vertical: false },
                { type: 'list', name: '答え', items: listAnswers.map(v => ({ v, state: 'done' })) },
            ];
        }

        // initial build step
        step(['build'], '数列を葉に置き、下から順に 2 つの子の最小値を書く。', views());

        // process queries
        for (const q of queries) {
            active.fill(false);
            done.fill(false);
            cur.fill(false);
            if (q.kind === 'set') {
                const [p, x] = q.args;
                const k = leafIdx(p);
                active[k] = true;
                t[k] = x;
                a[p] = x;
                step(['set'], `A[${p}] を ${x} にする。葉は頂点 ${k}。`, views());
                let kk = Math.floor(k / 2);
                while (kk >= 1) {
                    active[kk] = true;
                    const aVal = t[2 * kk];
                    const bVal = t[2 * kk + 1];
                    const c = Math.min(aVal, bVal);
                    t[kk] = c;
                    cur.fill(false);
                    cur[kk] = true;
                    step(
                        ['up'],
                        `頂点 ${kk}: min(${fmt(aVal)}, ${fmt(bVal)}) = ${fmt(c)}。`,
                        views()
                    );
                    kk = Math.floor(kk / 2);
                }
            } else if (q.kind === 'min') {
                const [l0, r0] = q.args;
                let odd;
                queryInfo = { l: l0, r: r0 };
                let l = leafIdx(l0), r = leafIdx(r0);
                curAns = Infinity;
                step(
                    ['lr'],
                    `区間 [${l0}, ${r0}) の最小値を求める。葉の番号で ${l} から ${r} の手前まで。`,
                    views()
                );
                while (l < r) {
                    odd = l % 2 === 1 || r % 2 === 1;
                    if (l % 2 === 1) {
                        cur[l] = true;
                        done[l] = true;
                        const val = t[l];
                        curAns = Math.min(curAns, val);
                        step(
                            ['left'],
                            `l = ${l} は奇数なので、頂点 ${l} の値 ${fmt(val)} を使う。`,
                            views()
                        );
                        cur[l] = false;
                        l += 1;
                    }
                    if (r % 2 === 1) {
                        const rBefore = r;
                        const used = r - 1;
                        cur[used] = true;
                        done[used] = true;
                        const val = t[used];
                        curAns = Math.min(curAns, val);
                        step(
                            ['right'],
                            `r = ${rBefore} は奇数なので、頂点 ${used} の値 ${fmt(val)} を使う。`,
                            views()
                        );
                        cur[used] = false;
                        r -= 1;
                    }
                    const lVal = l, rVal = r;
                    l = Math.floor(l / 2);
                    r = Math.floor(r / 2);
                    if (l < r || !odd) step(
                        ['half'],
                        `l = ${lVal}, r = ${rVal} は偶数なので、上の段に任せる。次は l = ${l}, r = ${r}。`,
                        views()
                    );
                }
                answers.push(curAns);
                step(
                    ['ret'],
                    `区間 [${l0}, ${r0}) の最小値は ${curAns}。`,
                    views()
                );
                queryInfo = null;
                curAns = Infinity;
            }
        }

        return answers;
    },
});
