Viz.define({
    inputHelp: '1 行目に「H W」(8 まで)、続けて「add x y v」「sum x1 y1 x2 y2」(1-indexed、両端を含む) を 1 行ずつ。',
    presets: [
        {
            name: '基本の例',
            text: '8 8\nadd 3 2 5\nadd 5 5 3\nadd 3 7 4\nsum 2 2 6 6\nadd 1 1 2\nsum 1 1 8 8',
        },
        {
            name: '小さい表',
            text: '4 4\nadd 1 1 1\nadd 2 3 4\nadd 4 4 2\nsum 2 2 4 4\nsum 1 1 2 3',
        },
        {
            name: '1 行だけ',
            text: '1 8\nadd 1 3 5\nadd 1 6 2\nsum 1 2 1 6',
        },
    ],
    random() {
        const h = 7, w = 8, lines = [`${h} ${w}`];
        const add = () => lines.push(`add ${Viz.rand(1, h)} ${Viz.rand(1, w)} ${Viz.rand(1, 9)}`);
        const sum = () => {
            const x = Viz.rand(1, h), y = Viz.rand(1, w);
            lines.push(`sum ${x} ${y} ${Viz.rand(x, h)} ${Viz.rand(y, w)}`);
        };
        for (let i = 0; i < 4; i++) add();
        sum();
        add();
        sum();
        return lines.join('\n');
    },
    parse(text) {
        const lines = text.split('\n').map(l => l.trim()).filter(l => l);
        const size = (lines[0] || '').match(/^(\d+)\s+(\d+)$/);
        const h = size ? +size[1] : 0, w = size ? +size[2] : 0;
        if (h < 1 || h > 8 || w < 1 || w > 8) Viz.fail('1 行目に「H W」を書いてください (どちらも 1〜8)');
        const queries = lines.slice(1).map(line => {
            const [kind, ...rest] = line.split(/\s+/);
            if (!(kind === 'add' && rest.length === 3 || kind === 'sum' && rest.length === 4) || rest.some(s => !/^-?\d+$/.test(s))) {
                Viz.fail('質問は「add x y v」か「sum x1 y1 x2 y2」の形にしてください');
            }
            const args = rest.map(Number), xs = kind === 'add' ? [args[0]] : [args[0], args[2]], ys = kind === 'add' ? [args[1]] : [args[1], args[3]];
            if (xs.some(x => x < 1 || x > h) || ys.some(y => y < 1 || y > w)) Viz.fail(`x は 1〜${h}、y は 1〜${w} にしてください`);
            if (kind === 'add' && Math.abs(args[2]) > 9) Viz.fail('v は -9〜9 にしてください');
            if (kind === 'sum' && (args[0] > args[2] || args[1] > args[3])) Viz.fail('x1 ≦ x2、y1 ≦ y2 にしてください');
            return { kind, args };
        });
        if (queries.length < 1 || queries.length > 10) Viz.fail('質問は 1〜10 個にしてください');
        return { h, w, queries };
    },
    run({ h, w, queries }, step) {
        const low = i => i & -i;
        const table = () => Array.from({ length: h + 1 }, () => Array(w + 1).fill(0));
        const bit = table(), a = table(), answers = [];
        let touched = [], point = null, box = null, calc = [];

        const rows = (t, state) => Array.from({ length: h }, (_, i) => ({
            name: `${i + 1}`,
            cells: Array.from({ length: w }, (_, j) => ({ v: t[i + 1][j + 1], state: state(i + 1, j + 1) })),
        }));
        const head = Array.from({ length: w }, (_, j) => j + 1);
        const views = () => [
            { type: 'table', name: 'bit', head, rows: rows(bit, (i, j) => touched.some(c => c[0] === i && c[1] === j) ? 'active' : '') },
            {
                type: 'table', name: '表 A', head,
                rows: rows(a, (i, j) => point && point[0] === i && point[1] === j ? 'cur'
                    : box && box[0] <= i && i <= box[2] && box[1] <= j && j <= box[3] ? 'range' : ''),
            },
            { type: 'list', name: '計算', items: calc, vertical: true },
            { type: 'list', name: '答え', items: answers },
        ];
        step([], `${h} 行 ${w} 列の表を 0 で始める。`, views());

        for (const { kind, args } of queries) {
            calc = [];
            if (kind === 'add') {
                const [x, y, v] = args;
                point = [x, y];
                box = null;
                a[x][y] += v;
                for (let i = x; i <= h; i += low(i)) {
                    touched = [];
                    for (let j = y; j <= w; j += low(j)) {
                        bit[i][j] += v;
                        touched.push([i, j]);
                    }
                    step(['add', 'addj'], `add ${x} ${y} ${v}: ${i} 行目の ${touched.map(c => c[1]).join(', ')} 列目に ${v} を足す。`, views());
                }
                continue;
            }
            const [x1, y1, x2, y2] = args;
            let ans = 0, expr = '';
            point = null;
            for (const [x, y, sign] of [[x2, y2, 1], [x1 - 1, y2, -1], [x2, y1 - 1, -1], [x1 - 1, y1 - 1, 1]]) {
                if (!x || !y) continue;
                let s = 0;
                touched = [];
                for (let i = x; i; i -= low(i)) for (let j = y; j; j -= low(j)) {
                    s += bit[i][j];
                    touched.push([i, j]);
                }
                box = [1, 1, x, y];
                ans += sign * s;
                expr += expr ? ` ${sign > 0 ? '+' : '−'} ${s < 0 ? `(${s})` : s}` : s;
                calc.push(`S(${x}, ${y}) = ${s}`);
                step(['sum', 'sumj'], `S(${x}, ${y}): ${touched.map(c => `bit[${c[0]}][${c[1]}]`).join(', ')} を足して ${s}。`, views());
            }
            touched = [];
            box = [x1, y1, x2, y2];
            answers.push(ans);
            step(['rect'], `長方形の和は ${expr} = ${ans}。`, views());
        }
        touched = [];
        point = box = null;
        calc = [];
        step([], '全部の質問に答えた。', views());
        return answers;
    },
});
