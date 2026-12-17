Viz.define({
    inputHelp: '1 行目に「行数 列数」(6 まで)、続けて表、そのあとに「sum x1 y1 x2 y2」を 1 行ずつ (行は x1 以上 x2 未満、列は y1 以上 y2 未満)。',
    presets: [
        {
            name: '基本の例',
            text: '4 5\n3 1 4 1 5\n9 2 6 5 3\n5 8 9 7 9\n3 2 3 8 4\nsum 1 1 3 4\nsum 0 0 2 2\nsum 2 3 4 5'
        },
        {
            name: '全部 1 の表',
            text: '3 4\n1 1 1 1\n1 1 1 1\n1 1 1 1\nsum 0 1 3 3\nsum 1 0 2 4'
        },
        {
            name: '1 行だけ',
            text: '1 6\n2 7 1 8 2 8\nsum 0 2 1 5\nsum 0 0 1 6'
        }
    ],
    random() {
        const h = 4, w = 5;
        const lines = [];
        lines.push(`${h} ${w}`);
        for (let i = 0; i < h; i++) {
            const row = [];
            for (let j = 0; j < w; j++) row.push(Viz.rand(0, 9));
            lines.push(row.join(' '));
        }
        const q = 3;
        for (let k = 0; k < q; k++) {
            const x1 = Viz.rand(0, h - 1);
            const x2 = Viz.rand(x1 + 1, h);
            const y1 = Viz.rand(0, w - 1);
            const y2 = Viz.rand(y1 + 1, w);
            lines.push(`sum ${x1} ${y1} ${x2} ${y2}`);
        }
        return lines.join('\n');
    },
    parse(text) {
        const lines = text.trim().split(/\n/).map(l => l.trim()).filter(l => l);
        if (lines.length === 0) {
            Viz.fail('1 行目は「行数 列数」を 1〜6 の整数で書いてください');
        }
        const [hStr, wStr] = lines[0].split(/\s+/);
        const h = parseInt(hStr, 10);
        const w = parseInt(wStr, 10);
        if (isNaN(h) || isNaN(w) || h < 1 || h > 6 || w < 1 || w > 6) {
            Viz.fail('1 行目は「行数 列数」を 1〜6 の整数で書いてください');
        }
        if (lines.length < 1 + h) {
            Viz.fail(`表は ${h} 行書いてください`);
        }
        const a = [];
        for (let i = 0; i < h; i++) {
            const parts = lines[1 + i].split(/\s+/).map(Number);
            const line = i + 2;
            if (parts.length !== w) {
                Viz.fail(`${line} 行目には 0〜99 の整数を ${w} 個書いてください`);
            }
            if (parts.some(v => !Number.isInteger(v) || v < 0 || v > 99)) {
                Viz.fail(`${line} 行目には 0〜99 の整数を ${w} 個書いてください`);
            }
            a.push(parts);
        }
        const queries = [];
        for (let i = 1 + h; i < lines.length; i++) {
            const parts = lines[i].split(/\s+/);
            if (parts[0] !== 'sum' || parts.length !== 5) {
                Viz.fail(`第 ${i + 1} 行目は "sum x1 y1 x2 y2" の形式で書いてください`);
            }
            const x1 = parseInt(parts[1], 10);
            const y1 = parseInt(parts[2], 10);
            const x2 = parseInt(parts[3], 10);
            const y2 = parseInt(parts[4], 10);
            if ([x1, y1, x2, y2].some(v => isNaN(v))) {
                Viz.fail(`第 ${i + 1} 行目の数値が不正です`);
            }
            queries.push({ kind: 'sum', args: [x1, y1, x2, y2] });
        }
        if (queries.length < 1 || queries.length > 6) Viz.fail('質問は 1〜6 個にしてください');
        for (const { args: [x1, y1, x2, y2] } of queries) {
            if (x1 < 0 || x1 >= x2 || x2 > h || y1 < 0 || y1 >= y2 || y2 > w) {
                Viz.fail(`0 ≦ x1 < x2 ≦ ${h}, 0 ≦ y1 < y2 ≦ ${w} にしてください`);
            }
        }
        return { h, w, a, queries };
    },
    run({ h, w, a, queries }, step) {
        const S = Array.from({ length: h + 1 }, (_, i) => Array.from({ length: w + 1 }, (_, j) => (i && j ? null : 0)));
        const answers = [];
        let marks = {}, inA = () => ''; // marks: 'i,j' → S のマスの状態
        const views = () => [
            {
                type: 'table', name: 'S (左上からの和)', head: S[0].map((_, j) => j),
                rows: S.map((row, i) => ({ name: i, cells: row.map((v, j) => (v === null ? null : { v, state: marks[`${i},${j}`] || '' })) })),
            },
            {
                type: 'table', name: 'A', head: a[0].map((_, j) => j),
                rows: a.map((row, i) => ({ name: i, cells: row.map((v, j) => ({ v, state: inA(i, j) })) })),
            },
            { type: 'list', name: '答え', items: answers.map(v => ({ v, state: 'done' })) },
        ];
        step(['init'], '0 行目と 0 列目は 0。', views());
        for (let i = 0; i < h; i++) {
            for (let j = 0; j < w; j++) {
                const v = S[i][j + 1] + S[i + 1][j] - S[i][j] + a[i][j];
                S[i + 1][j + 1] = v;
                marks = { [`${i + 1},${j + 1}`]: 'cur', [`${i},${j + 1}`]: 'active', [`${i + 1},${j}`]: 'active', [`${i},${j}`]: 'alt' };
                inA = (x, y) => (x === i && y === j ? 'cur' : '');
                step(['build'], `S[${i + 1}][${j + 1}] = ${S[i][j + 1]} + ${S[i + 1][j]} - ${S[i][j]} + ${a[i][j]} = ${v}。`, views());
            }
        }
        for (const { args: [x1, y1, x2, y2] } of queries) {
            const v = S[x2][y2] - S[x1][y2] - S[x2][y1] + S[x1][y1];
            answers.push(v);
            marks = { [`${x2},${y2}`]: 'active', [`${x1},${y1}`]: 'active', [`${x1},${y2}`]: 'alt', [`${x2},${y1}`]: 'alt' };
            inA = (x, y) => (x >= x1 && x < x2 && y >= y1 && y < y2 ? 'range' : '');
            step(['query'], `行 ${x1}〜${x2 - 1}、列 ${y1}〜${y2 - 1} の和: ${S[x2][y2]} - ${S[x1][y2]} - ${S[x2][y1]} + ${S[x1][y1]} = ${v}。`, views());
        }
        marks = {}; inA = () => '';
        step([], '全部の質問に答えた。', views());
        return answers;
    },
});
