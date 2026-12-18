Viz.define({
    inputHelp: '1 行目に数列 (8 個まで、0〜50)。2 行目から「add l r x」(A[l] から A[r-1] に x を足す) か 「min l r」(A[l] から A[r-1] の最小値) を 1 行ずつ。',
    presets: [
        {
            name: '基本の例',
            text: `5 3 8 6 2 7 4 9
add 0 6 3
min 3 8
add 2 4 -5
min 0 3`
        },
        {
            name: '全体に足す',
            text: `4 1 7 3
add 0 4 10
min 1 3
add 1 2 -8
min 0 4`
        },
        {
            name: '細かい区間',
            text: `6 2 9 4 1 8 5 3
add 1 7 2
min 1 2
min 6 8`
        }
    ],
    random() {
        const N = Viz.rand(1, 8);
        const arr = [];
        for (let i = 0; i < N; i++) arr.push(Viz.rand(0, 20));
        const Q = 3;
        const ops = [];
        for (let i = 0; i < Q; i++) {
            if (Viz.rand(0, 1) === 0) {
                const l = Viz.rand(0, N - 1);
                const r = Viz.rand(l + 1, N);
                const x = Viz.rand(-50, 50);
                ops.push(`add ${l} ${r} ${x}`);
            } else {
                const l = Viz.rand(0, N - 1);
                const r = Viz.rand(l + 1, N);
                ops.push(`min ${l} ${r}`);
            }
        }
        return [arr.join(' '), ...ops].join('\n');
    },
    parse(text) {
        const p = Viz.parseQueries(text, {
            forms: ['add l r x', 'min l r'],
            array: { min: 1, max: 8, lo: 0, hi: 50 },
            maxQ: 6
        });
        const N = p.a.length;
        for (const q of p.queries) {
            const [l, r, x] = q.args;
            if (!(0 <= l && l < r && r <= N)) Viz.fail(`0 ≦ l < r ≦ ${N} にしてください`);
            if (q.kind === 'add' && (x < -50 || x > 50)) Viz.fail('x は -50〜50 にしてください');
        }
        return p;
    },
    run({ a, queries }, step) {
        const N = a.length;
        let size = 1;
        while (size < N) size <<= 1;
        const t = new Array(2 * size).fill(Infinity);
        const lazy = new Array(2 * size).fill(0);
        const f = x => (x === Infinity ? '∞' : x);
        for (let i = 0; i < N; i++) t[size + i] = a[i];
        for (let k = size - 1; k >= 1; k--) t[k] = Math.min(t[2 * k], t[2 * k + 1]);

        const answers = [];
        let mark = new Map(); // vertex -> 'active' | 'done'
        let cur = -1, ql = -1, qr = -1;

        function views() {
            const nodes = [];
            for (let k = 1; k < 2 * size; k++) {
                const z = lazy[k];
                const st = [mark.get(k), k === cur ? 'cur' : ''].filter(Boolean).join(' ');
                nodes.push({ parent: k === 1 ? -1 : Math.floor(k / 2) - 1, label: f(t[k]), sub: z === 0 ? null : z > 0 ? `+${z}` : `${z}`, state: st });
            }
            const cells = [];
            for (let i = 0; i < N; i++) {
                let v = t[size + i];
                for (let p = (size + i) >> 1; p >= 1; p >>= 1) v += lazy[p];
                cells.push(ql <= i && i < qr ? { v, state: 'range' } : v);
            }
            return [
                { type: 'tree', name: 't (下の数字は lazy)', nodes },
                { type: 'table', name: '数列 A (いまの本当の値)', head: [...Array(N).keys()], rows: [{ name: 'A', cells }] },
                { type: 'list', name: '答え', items: answers.map(v => ({ v, state: 'done' })) },
            ];
        }

        function push(k) {
            const z = lazy[k];
            for (const c of [2 * k, 2 * k + 1]) { t[c] += z; lazy[c] += z; }
            lazy[k] = 0;
            return z;
        }
        const outside = (l, r) => r <= ql || qr <= l;
        function partly(k, l, r, key) {
            const m = (l + r) >> 1;
            const at = [key];
            if (key === 'push') at.push('down');
            if (outside(l, m) || outside(m, r)) at.push('out');
            const head = `頂点 ${k} の区間 [${l}, ${r}) は一部だけ重なる。`;
            cur = k;
            if (lazy[k] !== 0) {
                const z = push(k);
                step(at, `${head}lazy の ${z} を子に伝えてから下る。`, views());
            } else step(at, `${head}伝える lazy はないので、そのまま下る。`, views());
            return m;
        }

        function add(k, l, r, x) {
            if (outside(l, r)) return;
            if (ql <= l && r <= qr) {
                t[k] += x; lazy[k] += x;
                mark.set(k, 'active'); cur = k;
                step(['cover'], `頂点 ${k} の区間 [${l}, ${r}) は全部入るので、値と lazy に ${x} を足す。`, views());
                return;
            }
            const m = partly(k, l, r, 'push');
            add(2 * k, l, m, x);
            add(2 * k + 1, m, r, x);
            t[k] = Math.min(t[2 * k], t[2 * k + 1]);
            cur = k;
            step(['pull'], `頂点 ${k}: min(${f(t[2 * k])}, ${f(t[2 * k + 1])}) = ${f(t[k])}。`, views());
        }

        function query(k, l, r) {
            if (outside(l, r)) return Infinity;
            if (ql <= l && r <= qr) {
                mark.set(k, 'done'); cur = k;
                step(['qcover'], `頂点 ${k} の区間 [${l}, ${r}) は全部入るので、${f(t[k])} を使う。`, views());
                return t[k];
            }
            const m = partly(k, l, r, 'qdown');
            return Math.min(query(2 * k, l, m), query(2 * k + 1, m, r));
        }

        step([], '葉に数列を置き、下から順に最小値を書く。lazy は全部 0。', views());
        for (const q of queries) {
            mark = new Map();
            [ql, qr] = q.args;
            if (q.kind === 'add') add(1, 0, size, q.args[2]);
            else {
                const m = query(1, 0, size);
                answers.push(m);
                cur = -1;
                step(['ret'], `区間 [${ql}, ${qr}) の最小値は ${m}。`, views());
            }
        }
        mark = new Map(); cur = -1; ql = qr = -1;
        step([], '全部の操作が終わった。', views());
        return answers;
    }
});
