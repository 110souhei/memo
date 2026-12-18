Viz.define({
    inputHelp: '1 行に 1 つの式を、係数 (0 と 1 の列、8 文字まで) と右辺 (0 か 1) で書く (7 行まで)。',
    presets: [
        { name: '基本の例',
          text: '1100 1\n1110 0\n0111 1\n0011 0' },
        { name: '解がない',
          text: '110 1\n011 0\n101 0' },
        { name: '自由変数がある',
          text: '11010 1\n01101 0\n10111 1' },
        { name: 'ライツアウト',
          text: '11010 1\n11101 0\n01110 1\n10111 0\n01011 1' },
    ],
    random() {
        const n = 5;
        const m = 5;
        const lines = [];
        for (let i = 0; i < n; ++i) {
            let coeff = '';
            for (let j = 0; j < m; ++j) coeff += Viz.rand(0, 1);
            const rhs = Viz.rand(0, 1);
            lines.push(`${coeff} ${rhs}`);
        }
        return lines.join('\n');
    },
    parse(text) {
        const rows = text.split('\n').map(l => l.trim()).filter(l => l).map(l => l.match(/^([01]{1,8})\s+([01])$/));
        if (rows.some(r => !r)) Viz.fail('各行に、0 と 1 の列 (1〜8 文字) と右辺 (0 か 1) を空白で区切って書いてください');
        if (rows.length < 1 || rows.length > 7) Viz.fail('行は 1〜7 行にしてください');
        if (rows.some(r => r[1].length !== rows[0][1].length)) Viz.fail('どの行も同じ長さにしてください');
        return { a: rows.map(r => [...r[1]].map(Number)), b: rows.map(r => +r[2]) };
    },

    run({ a, b }, step) {
        const n = a.length, m = a[0].length, t = a.map((r, i) => [...r, b[i]]);
        const done = new Set(), pivots = [];
        let col = -1, row = -1, changed = [], sol = [];
        const state = (i, j) => {
            const s = [];
            if (i === row) s.push('active');
            else if (changed.includes(i)) s.push('range');
            else if (done.has(`${i},${j}`)) s.push('done');
            if (j === col) s.push('cur');
            return s.join(' ');
        };
        const views = () => [
            { type: 'table', name: '行列', head: [...a[0].map((_, j) => j), '右辺'], rows: t.map((r, i) => ({ name: `${i} 行目`, cells: r.map((v, j) => ({ v, state: state(i, j) })) })) },
            { type: 'list', name: '解', items: sol },
        ];
        let top = 0;
        for (let c = 0; c < m; c++) {
            col = c;
            row = -1;
            changed = [];
            const r = t.findIndex((x, i) => i >= top && x[c]);
            if (r < 0) {
                step(['find', 'none'], `列 ${c}: 使っていない行に 1 がない。x${c} は自由に決めてよい。`, views());
                continue;
            }
            [t[r], t[top]] = [t[top], t[r]];
            row = top;
            step(['find', 'swap'], `列 ${c}: ${r} 行目が 1。${r === top ? '入れ替えなくてよい。' : `${top} 行目と入れ替える。`}`, views());
            for (let i = 0; i < n; i++) if (i !== top && t[i][c]) {
                for (let j = 0; j <= m; j++) t[i][j] ^= t[top][j];
                changed.push(i);
            }
            step(['xor'], changed.length ? `${top} 行目を ${changed.join(', ')} 行目に XOR する。` : `ほかの行の列 ${c} は全部 0 なので、何もしない。`, views());
            done.add(`${top},${c}`);
            pivots.push(c);
            top++;
        }
        col = row = -1;
        changed = [];
        if (t.some((r, i) => i >= top && r[m])) {
            sol = ['解なし'];
            step(['check', 'end'], '左側が全部 0 で右辺が 1 の行がある。解はない。', views());
            return null;
        }
        const x = Array(m).fill(0);
        pivots.forEach((c, i) => { x[c] = t[i][m]; });
        sol = x.map((v, c) => `x${c} = ${v}`);
        step(['check', 'end'], `解は ${sol.join('、')}。${top < m ? '自由な変数は 0 にした。' : ''}`, views());
        return x;
    },
});
