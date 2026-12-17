Viz.define({
    inputHelp: '1 行目に数列の長さ N (16 まで)。2 行目から操作を 1 行ずつ: 「add i x」は A[i] に x を足す、「sum i」は A[1] から A[i] までの和 (1 から数える)。',
    presets: [
        {
            name: '基本の例',
            text: '12\nadd 3 5\nadd 5 2\nadd 8 4\nsum 7\nsum 12\nadd 1 3\nsum 6',
        },
        {
            name: '2 のべき乗まで',
            text: '16\nadd 1 1\nadd 7 2\nadd 13 3\nsum 16\nsum 15',
        },
        {
            name: '引き算にも使う',
            text: '10\nadd 4 7\nadd 6 5\nadd 4 -3\nsum 4\nsum 9',
        },
    ],
    random() {
        const n = 12;
        const lines = [String(n)];
        for (let i = 0; i < 6; i++) {
            if (i < 3) {
                const idx = Viz.rand(1, n);
                const x = Viz.rand(1, 9);
                lines.push(`add ${idx} ${x}`);
            } else {
                if (Viz.rand(0, 1) === 0) {
                    const idx = Viz.rand(1, n);
                    const x = Viz.rand(-99, 99);
                    lines.push(`add ${idx} ${x}`);
                } else {
                    const idx = Viz.rand(1, n);
                    lines.push(`sum ${idx}`);
                }
            }
        }
        return lines.join('\n');
    },
    parse(text) {
        const lines = text.split('\n').map(l => l.trim());
        let p = 0;
        while (p < lines.length && lines[p] === '') p++;
        if (p >= lines.length) Viz.fail('1 行目に数列の長さ N (1〜16) を書いてください');
        const n = parseInt(lines[p], 10);
        if (Number.isNaN(n) || n < 1 || n > 16) Viz.fail('N は 1 以上 16 以下にしてください');
        const rest = lines.slice(p + 1).join('\n');
        const { queries } = Viz.parseQueries(rest, { forms: ['add i x', 'sum i'], maxQ: 10 });
        for (const q of queries) {
            if (q.kind === 'add') {
                const [i, x] = q.args;
                if (i < 1 || i > n) Viz.fail(`i は 1 以上 ${n} 以下にしてください`);
                if (x < -99 || x > 99) Viz.fail('x は -99〜99 にしてください');
            } else if (q.kind === 'sum') {
                const [i] = q.args;
                if (i < 1 || i > n) Viz.fail(`i は 1 以上 ${n} 以下にしてください`);
            }
        }
        return { n, queries };
    },
    run({ n, queries }, step) {
        const A = Array(n + 1).fill(0), bit = Array(n + 1).fill(0), answers = [];
        const ids = Array.from({ length: n }, (_, k) => k + 1);
        const low = i => i & -i, span = i => `[${i - low(i) + 1}, ${i}]`;
        let cur = 0, s = null, marked = [], mark = '';
        const views = () => [
            {
                type: 'table', name: 'BIT', head: ids,
                rows: [
                    { name: 'A', cells: ids.map(i => ({ v: A[i], state: i > cur - low(cur) && i <= cur ? 'range' : '' })) },
                    { name: '2 進', cells: ids.map(i => i.toString(2)) },
                    { name: 'lsb', cells: ids.map(low) },
                    { name: 'BIT', cells: ids.map(i => ({ v: bit[i], state: (marked.includes(i) ? mark : '') + (i === cur ? ' cur' : '') })) },
                ],
            },
            { type: 'list', name: 's', items: s === null ? [] : [s] },
            { type: 'list', name: '答え', items: answers.map(v => ({ v, state: 'done' })) },
        ];
        step(['init'], 'A も BIT もすべて 0。', views());
        for (const { kind, args: [p, x] } of queries) {
            marked = []; cur = 0; s = null;
            if (kind === 'add') {
                mark = 'active';
                A[p] += x;
                for (let i = p; i <= n; i += low(i)) {
                    bit[i] += x; marked.push(i); cur = i;
                    const next = i + low(i);
                    step(['aloop', 'add', 'anext'], (i === p ? `add ${p} ${x}。` : '') +
                        `i = ${i}: BIT[${i}] に ${x} を足して ${bit[i]}。${i} は区間 ${span(i)} の担当。` +
                        (next <= n ? `次は ${i} + ${low(i)} = ${next}。` : `次は ${next} で、${n} を超えるので終わり。`), views());
                }
            } else {
                mark = 'done'; s = 0;
                step(['sinit'], `sum ${p}: A[1] から A[${p}] までの和を求める。`, views());
                for (let i = p; i > 0; i -= low(i)) {
                    s += bit[i]; marked.push(i); cur = i;
                    const next = i - low(i);
                    step(['sloop', 'sum', 'snext'], `i = ${i}: 区間 ${span(i)} の和 BIT[${i}] = ${bit[i]} を足して s = ${s}。` +
                        (next ? `次は ${i} - ${low(i)} = ${next}。` : '次は 0 なので終わり。'), views());
                }
                answers.push(s); cur = 0;
                step(['ret'], `A[1] から A[${p}] までの和は ${s}。`, views());
            }
        }
        marked = []; cur = 0; s = null;
        step([], '全部の操作が終わった。', views());
        return answers;
    },
});
