Viz.define({
    inputHelp: '1 行目に N (12 まで)、続けて「add l r x」([l, r) に x を足す)「sum l r」([l, r) の和) を 1 行ずつ (7 行まで)。最初は全部 0。',
    presets: [
        {
            name: '基本の例',
            text: '10\nadd 2 7 3\nsum 0 5\nadd 4 10 2\nsum 3 8'
        },
        {
            name: '引き算もある',
            text: '8\nadd 0 8 5\nadd 2 4 -3\nsum 1 5\nsum 2 4'
        },
        {
            name: '1 か所ずつ',
            text: '6\nadd 0 1 4\nadd 5 6 7\nsum 0 6\nsum 1 5'
        }
    ],
    random() {
        const N = Viz.rand(8, 12);
        const ops = [];
        for (let i = 0; i < 4; i++) {
            const l = Viz.rand(0, N - 1);
            const r = Viz.rand(l + 1, N);
            const x = Viz.rand(-5, 9);
            ops.push(`add ${l} ${r} ${x}`);
        }
        const l = Viz.rand(0, N - 1);
        const r = Viz.rand(l + 1, N);
        ops.push(`sum ${l} ${r}`);
        return `${N}\n${ops.join('\n')}`;
    },
    parse(text) {
        const lines = text.split('\n').map(l => l.trim()).filter(l => l), N = +lines[0];
        if (!/^\d+$/.test(lines[0] || '') || N < 1 || N > 12) Viz.fail('1 行目に N を書いてください (1〜12)');
        const q = lines.slice(1).map(l => l.match(/^(?:add (\d+) (\d+) (-?\d+)|sum (\d+) (\d+))$/));
        if (q.length < 1 || q.length > 7 || q.some(m => !m)) Viz.fail('操作は「add l r x」か「sum l r」の形で 1〜7 行書いてください');
        return { N, ops: q.map(m => {
            const op = m[1] !== undefined ? { kind: 'add', l: +m[1], r: +m[2], x: +m[3] } : { kind: 'sum', l: +m[4], r: +m[5], x: 0 };
            if (op.l >= op.r || op.r > N) Viz.fail(`0 ≦ l < r ≦ ${N} にしてください`);
            if (Math.abs(op.x) > 9) Viz.fail('x は -9〜9 の整数にしてください');
            return op;
        }) };
    },

    run({ N, ops }, step) {
        const b = [0, 1].map(() => Array(N + 1).fill(0)), arr = Array(N).fill(0), res = [], br = v => v < 0 ? `(${v})` : `${v}`;
        let boxes = [], state = '', op = null;
        const idx = Array.from({ length: N }, (_, i) => i);
        const views = () => [
            { type: 'table', name: '2 本の BIT', head: idx.map(i => i + 1), rows: ['b0', 'b1'].map((name, t) => ({ name, cells: idx.map(i => ({ v: b[t][i + 1], state: boxes.includes(i + 1) ? state : '' })) })) },
            { type: 'table', name: '数列 (確かめ用)', head: idx, rows: [{ name: '値', cells: idx.map(i => ({ v: arr[i], state: op && i >= op.l && i < op.r ? 'cur' : '' })) }] },
            { type: 'list', name: '答え', vertical: true, items: res },
        ];
        const add = (i, c0, c1) => {
            boxes = [];
            state = 'active';
            for (let k = i + 1; k <= N; k += k & -k) { b[0][k] += c0; b[1][k] += c1; boxes.push(k); }
        };
        const prefix = i => {
            let c0 = 0, c1 = 0;
            boxes = [];
            state = 'range';
            for (let k = i; k > 0; k -= k & -k) { c0 += b[0][k]; c1 += b[1][k]; boxes.push(k); }
            return [c0, c1, c0 + c1 * i];
        };
        const out = [];
        step([], '数列は全部 0。', views());
        for (op of ops) {
            const { kind, l, r, x } = op;
            if (kind === 'add') {
                for (let i = l; i < r; i++) arr[i] += x;
                add(l, -x * l || 0, x);
                step(['add'], `[${l}, ${r}) に ${x} を足す。場所 ${l}: b0 に ${-x * l || 0}、b1 に ${x} を足す。`, views());
                add(r, x * r, -x || 0);
                step(['addr'], r === N ? `右端が列の終わりなので、場所 ${r} には何も足さなくてよい。` : `場所 ${r}: b0 に ${x * r || 0}、b1 に ${-x || 0} を足す。`, views());
            } else {
                const [c0, c1, P] = prefix(r);
                step(['sum', 'prefix'], `先頭 ${r} 個の和 = ${c0} + ${br(c1)} × ${r} = ${P}。`, views());
                let Q = 0;
                if (l > 0) {
                    const [d0, d1, q] = prefix(l);
                    Q = q;
                    step(['prefix'], `先頭 ${l} 個の和 = ${d0} + ${br(d1)} × ${l} = ${q}。`, views());
                }
                boxes = [];
                out.push(P - Q);
                res.push(`[${l}, ${r}) の和 = ${P - Q}`);
                step(['sum'], l > 0 ? `[${l}, ${r}) の和は ${P} − ${br(Q)} = ${P - Q}。` : `[0, ${r}) の和は、そのまま ${P}。`, views());
            }
        }
        return out;
    },
});
