Viz.define({
    inputHelp: 'N × N の行列 (N は 2〜5、値は -9〜9 の整数)。',
    presets: [
        {
            name: '基本の例',
            text: '2 3 1\n4 1 5\n3 2 6',
        },
        {
            name: '入れ替えが要る',
            text: '0 2 1 3\n1 0 4 2\n3 1 0 5\n2 2 1 1',
        },
        {
            name: '行列式が 0',
            text: '1 2 3\n4 5 6\n7 8 9',
        },
        {
            name: '大きめ',
            text: '3 1 4 1 5\n9 2 6 5 3\n5 8 9 7 9\n3 2 3 8 4\n6 2 6 4 3',
        },
    ],
    random() {
        const n = Viz.rand(3, 4);
        const rows = [];
        for (let i = 0; i < n; i++) {
            const row = [];
            for (let j = 0; j < n; j++) row.push(Viz.rand(-5, 9));
            rows.push(row.join(' '));
        }
        return rows.join('\n');
    },
    parse(text) {
        const a = Viz.intLines(text, '値は -9〜9 の整数にしてください');
        if (a.length < 2 || a.length > 5 || a.some(r => r.length !== a.length)) Viz.fail('行列を N 行 N 列で書いてください (N は 2〜5)');
        if (a.some(r => r.some(v => v < -9 || v > 9))) Viz.fail('値は -9〜9 の整数にしてください');
        return a;
    },

    run(input, step) {
        const a = input.map(r => [...r]), n = a.length;
        let k = -1, updated = false, prev = 1, swaps = 0, example = [];
        const br = v => v < 0 ? `(${v})` : `${v}`;
        const state = (i, j) => {
            if (k < 0) return '';
            if (i < k) return 'done';
            if (j < k) return 'off';
            if (i === k && j === k) return 'active';
            return updated && i > k && j > k ? 'range' : '';
        };
        const views = () => [
            { type: 'table', name: '行列', head: a.map((_, j) => j), rows: a.map((r, i) => ({ name: `${i}`, cells: r.map((v, j) => ({ v, state: state(i, j) })) })) },
            { type: 'list', name: '1 つ前のピボット', items: [prev] },
            { type: 'list', name: '計算の例 (右下の成分)', items: example },
        ];
        step(['init'], 'prev = 1 から始める。', views());
        for (k = 0; k < n - 1; k++) {
            updated = false;
            example = [];
            if (a[k][k] === 0) {
                const r = a.findIndex((row, i) => i > k && row[k] !== 0);
                if (r < 0) {
                    step(['pivot', 'swap'], `列 ${k} の残りが全部 0。行列式は 0。`, views());
                    return 0;
                }
                [a[k], a[r]] = [a[r], a[k]];
                swaps++;
                step(['pivot', 'swap'], `${k} 行目のピボットが 0 なので、${r} 行目と入れ替える。符号が変わる。`, views());
            } else {
                step(['pivot'], `${k} 行目のピボットは ${a[k][k]}。`, views());
            }
            const p = a[k][k], m = n - 1 - k, e = n - 1;
            const text = `(${br(a[e][e])} × ${br(p)} − ${br(a[e][k])} × ${br(a[k][e])}) ÷ ${br(prev)}`;
            for (let i = k + 1; i < n; i++) for (let j = k + 1; j < n; j++) a[i][j] = (a[i][j] * p - a[i][k] * a[k][j]) / prev || 0;
            updated = true;
            example = [`${text} = ${a[e][e]}`];
            step(['update'], `右下の ${m * m} 個を更新した。どれも ${prev} でちょうど割り切れる。`, views());
            prev = p;
            step(['next'], `次の段では ${p} で割る。`, views());
        }
        updated = false;
        example = [];
        const v = a[n - 1][n - 1], det = (swaps % 2 ? -v : v) || 0;
        step(['end'], `右下の数は ${v}。行の入れ替えは ${swaps} 回なので、行列式は ${det}。`, views());
        return det;
    },
});
