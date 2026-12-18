// -*- mode: js; indent-tabs-mode: nil; js-indent-level: 4 -*-
//  Gauss elimination visualizer

(() => {
// ---------- fraction helpers ----------
function gcd(a, b) {
    a = Math.abs(a); b = Math.abs(b);
    while (b !== 0) { const t = a % b; a = b; b = t; }
    return a;
}
function make(p, q) {
    if (q < 0) { p = -p; q = -q; }
    if (p === 0) return [0, 1];
    const g = gcd(p, q);
    return [p / g, q / g];
}
function mul(a, b) { return make(a[0] * b[0], a[1] * b[1]); }
function div(a, b) { return make(a[0] * b[1], a[1] * b[0]); }
function sub(a, b) { return make(a[0] * b[1] - b[0] * a[1], a[1] * b[1]); }
function str(a) {
    return a[1] === 1 ? String(a[0]) : `${a[0]}/${a[1]}`;
}

// ---------- visualization definition ----------
Viz.define({
    inputHelp: '1 行目に式と変数の数 N (4 まで)、続けて 1 行に 1 つの式の係数と右辺を書く (-9〜9 の整数)。',
    presets: [
        {
            name: '解が 1 つ',
            text: '3\n2 1 -1 8\n-3 -1 2 -9\n-2 1 2 -3',
        },
        {
            name: '入れ替えが要る',
            text: '3\n0 2 1 5\n1 1 1 4\n2 1 3 9',
        },
        {
            name: '解が無数',
            text: '3\n1 2 1 2\n1 2 2 3\n2 4 3 5',
        },
        {
            name: '解がない',
            text: '2\n1 -2 3\n2 -4 5',
        },
    ],
    random() {
        const n = 3;
        const rows = [String(n)];
        for (let i = 0; i < n; i++) {
            const vals = [];
            for (let j = 0; j < n + 1; j++) {
                vals.push(Viz.rand(-5, 5));
            }
            rows.push(vals.join(' '));
        }
        return rows.join('\n');
    },
    parse(text) {
        const lines = text.trim().split(/\r?\n/);
        if (lines.length === 0) throw Viz.fail('1 行目に式の数 N を書いてください');
        const n = parseInt(lines[0], 10);
        if (isNaN(n) || n < 1 || n > 4) throw Viz.fail('1 行目に式の数 N を書いてください');
        if (lines.length - 1 !== n) throw Viz.fail(`式は ${n} 行書いてください`);
        const a = [];
        for (let i = 0; i < n; i++) {
            const parts = lines[i + 1].trim().split(/\s+/).map(Number);
            if (parts.length !== n + 1) throw Viz.fail(`${i + 2} 行目には -9〜9 の整数を ${n + 1} 個書いてください`);
            for (const p of parts) if (isNaN(p) || p < -9 || p > 9) throw Viz.fail(`${i + 2} 行目には -9〜9 の整数を ${n + 1} 個書いてください`);
            a.push(parts);
        }
        return { n, a };
    },
    run({ n, a: a0 }, step) {
        const a = a0.map(r => r.map(v => make(v, 1)));
        // state variables
        let row = 0;
        let col = 0;
        const pivotRows = new Array(n).fill(-1); // table of pivot row indices per column
        const solutionList = []; // list view items

        // helper to build current views
        function views() {
            const grid = a.map((rowArr, i) => ({
                name: `式 ${i + 1}`,
                cells: rowArr.map((cell, j) => {
                    const tokens = [];
                    const addToken = t => { if (!tokens.includes(t)) tokens.push(t); };
                    if (j < col) addToken('off');
                    if (j === col) addToken('range');
                    if (i === row && col < n) addToken('active');
                    if (pivotRows[col] === i) addToken('active');
                    if (pivotRows[col] === i && j === col) addToken('cur');
                    return { v: str(cell), state: tokens.join(' ') || undefined };
                })
            }));
            return [
                {
                    type: 'table',
                    name: '拡大係数行列',
                    head: Array.from({ length: n + 1 }, (_, j) => j < n ? `x${j + 1}` : '右辺'),
                    rows: grid,
                },
                {
                    type: 'list',
                    name: '解',
                    items: solutionList,
                }
            ];
        }

        // ----- start -----
        step(['start'], `${n} 個の式を表にする。`, views());

        // main loop
        while (row < n && col < n) {
            const xname = `x${col + 1}`;
            // find pivot
            let r = -1;
            for (let i = row; i < n; i++) {
                if (a[i][col][0] !== 0) { r = i; break; }
            }
            if (r === -1) {
                // free variable
                step(['col', 'find', 'free'],
                    `${xname} の列には、${row + 1} 行目から下に 0 でないマスがない。${xname} は自由に決められる。`,
                    views()
                );
                pivotRows[col] = -1;
                col++;
                continue;
            }
            // pivot found
            if (r !== row) {
                // swap rows
                [a[row], a[r]] = [a[r], a[row]];
                step(['col', 'find', 'swap'],
                    `${xname} の列で 0 でない式 ${r + 1} を選び、式 ${row + 1} と入れ替える。`,
                    views()
                );
            } else {
                step(['col', 'find'],
                    `${xname} の列で、式 ${row + 1} のマス ${str(a[row][col])} をピボットにする。`,
                    views()
                );
            }

            // scale to make pivot 1
            const pivot = a[row][col];
            if (!(pivot[0] === 1 && pivot[1] === 1)) {
                step(['scale'],
                    `式 ${row + 1} を ${str(pivot)} で割り、ピボットを 1 にする。`,
                    views()
                );
                const inv = div(make(1, 1), pivot);
                for (let j = col; j <= n; j++) {
                    a[row][j] = mul(a[row][j], inv);
                }
            }

            pivotRows[col] = row;

            // elimination
            let elimMsg = `ほかの式から ${xname} を消す。`;
            let changed = false;
            for (let i = 0; i < n; i++) {
                if (i === row) continue;
                if (a[i][col][0] !== 0) {
                    const factor = a[i][col];
                    for (let j = col; j <= n; j++) {
                        a[i][j] = sub(a[i][j], mul(factor, a[row][j]));
                    }
                    changed = true;
                }
            }
            if (!changed) elimMsg = `ほかの式には ${xname} がないので、そのまま。`;
            step(['elim', 'next'], elimMsg, views());

            row++;
            col++;
        }

        // final analysis
        let incons = false;
        for (let i = 0; i < n; i++) {
            let allZero = true;
            for (let j = 0; j < n; j++) {
                if (a[i][j][0] !== 0) { allZero = false; break; }
            }
            if (allZero && a[i][n][0] !== 0) { incons = true; break; }
        }
        const freeVars = pivotRows.filter(p => p === -1).length;
        let kind = '';
        if (incons) kind = 'none';
        else if (freeVars > 0) kind = 'many';
        else kind = 'one';

        let xs = [];
        if (kind === 'one') {
            for (let c = 0; c < n; c++) {
                const r = pivotRows[c];
                xs.push(str(a[r][n]));
            }
            solutionList.push(...xs.map((v, i) => ({ v: `x${i + 1} = ${v}`, state: 'done', group: 0 })));
        }

        // end step with final message
        let endMsg = '';
        if (kind === 'one') {
            const vals = [];
            for (let c = 0; c < n; c++) {
                const r = pivotRows[c];
                vals.push(`x${c + 1} = ${str(a[r][n])}`);
            }
            endMsg = `解は 1 つ: ${vals.join(', ')}。`;
        } else if (kind === 'none') {
            endMsg = '左辺が 0 で右辺が 0 でない式が残ったので、解はない。';
        } else {
            endMsg = '自由な変数があるので、解は無数にある。';
        }
        step(['end'], endMsg, views());

        return { rank: pivotRows.filter(p => p !== -1).length, kind, x: kind === 'one' ? xs : null };
    },
});
})();
