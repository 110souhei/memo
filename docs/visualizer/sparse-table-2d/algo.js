// docs/visualizer/sparse-table-2d/algo.js
Viz.define({
    inputHelp: '1 行目に「H W」を書いてください (H は 1〜5、W は 1〜8) / 表は ${H} 行、1 行に ${W} 個書いてください (0〜9) / 質問は「min r1 r2 c1 c2」の形にしてください / 0 ≦ r1 < r2 ≦ ${H}、0 ≦ c1 < c2 ≦ ${W} にしてください / 質問は 1〜4 個にしてください.',
    presets: [
        {
            name: '基本の例',
            text: '4 6\n5 3 8 6 2 7\n4 9 1 5 6 3\n7 2 6 8 4 9\n3 5 4 2 7 1\nmin 0 3 1 5\nmin 1 4 0 3\nmin 0 4 0 6',
        },
        {
            name: '1 行だけ',
            text: '1 8\n6 2 7 4 9 1 8 3\nmin 0 1 2 7\nmin 0 1 0 3',
        },
        {
            name: '1 マス',
            text: '2 2\n4 7\n1 9\nmin 1 2 1 2\nmin 0 2 0 2',
        }
    ],
    random() {
        const H = Viz.rand(1, 5);
        const W = Viz.rand(1, 8);
        const lines = [`${H} ${W}`];
        for (let r = 0; r < H; r++) {
            const row = Array.from({ length: W }, () => Viz.rand(0, 9)).join(' ');
            lines.push(row);
        }
        const Q = Viz.rand(1, 4);
        for (let q = 0; q < Q; q++) {
            const r1 = Viz.rand(0, H - 1);
            const r2 = Viz.rand(r1 + 1, H);
            const c1 = Viz.rand(0, W - 1);
            const c2 = Viz.rand(c1 + 1, W);
            lines.push(`min ${r1} ${r2} ${c1} ${c2}`);
        }
        return lines.join('\n');
    },
    parse(text) {
        const lines = text.trim().split(/\n/).map(l => l.trim()).filter(l => l.length > 0);
        if (lines.length < 2) throw Viz.fail('入力に不足があります。');
        const [HStr, WStr] = lines[0].split(/\s+/);
        const H = parseInt(HStr, 10), W = parseInt(WStr, 10);
        if (!Number.isInteger(H) || !Number.isInteger(W) || H < 1 || H > 5 || W < 1 || W > 8)
            throw Viz.fail('1 行目に「H W」を正しく書いてください (H は 1〜5、W は 1〜8)');
        if (lines.length < 1 + H + 1) throw Viz.fail('表の行数が足りません。');
        const a = [];
        for (let r = 0; r < H; r++) {
            const vals = lines[1 + r].split(/\s+/).map(v => parseInt(v, 10));
            if (vals.length !== W) throw Viz.fail(`行 ${r+1} の列数が ${W} ではありません。`);
            for (const v of vals) {
                if (!Number.isInteger(v) || v < 0 || v > 9) throw Viz.fail(`行 ${r+1} の値が 0〜9 ではありません。`);
            }
            a.push(vals);
        }
        const queries = [];
        for (let i = 1 + H; i < lines.length; i++) {
            const parts = lines[i].split(/\s+/);
            if (parts[0] !== 'min' || parts.length !== 5)
                throw Viz.fail(`行 ${i+1} が「min r1 r2 c1 c2」の形式ではありません。`);
            const r1 = parseInt(parts[1], 10);
            const r2 = parseInt(parts[2], 10);
            const c1 = parseInt(parts[3], 10);
            const c2 = parseInt(parts[4], 10);
            if ([r1, r2, c1, c2].some(v => !Number.isInteger(v)))
                throw Viz.fail(`行 ${i+1} の数字が整数ではありません。`);
            if (!(0 <= r1 && r1 < r2 && r2 <= H &&
                  0 <= c1 && c1 < c2 && c2 <= W))
                throw Viz.fail(`行 ${i+1} の範囲が不正です。`);
            queries.push([r1, r2, c1, c2]);
        }
        if (queries.length < 1 || queries.length > 4)
            throw Viz.fail('質問は 1〜4 個にしてください。');
        return { a, queries };
    },
    run({ a, queries }, step) {
        const H = a.length, W = a[0].length;
        const logH = Math.floor(Math.log2(H)), logW = Math.floor(Math.log2(W));

        /*  2 次元スパーステーブルを構築  */
        const t = Array.from({ length: logH + 1 }, () => Array.from({ length: logW + 1 }, () => null));

        // level (0,0)：表そのもの
        t[0][0] = a.map(row => row.slice());
        let curI = 0, curJ = 0;
        let queryInfo = null;
        const answers = [];

        function views() {
            const aView = {
                type: 'table',
                name: '表 A',
                head: Array.from({ length: W }, (_, c) => c),
                rows: Array.from({ length: H }, (_, r) => ({
                    name: `${r}`,
                    cells: Array.from({ length: W }, (_, c) => {
                        if (queryInfo && r >= queryInfo.r1 && r < queryInfo.r2 &&
                            c >= queryInfo.c1 && c < queryInfo.c2) {
                            return { v: a[r][c], state: 'range' };
                        }
                        return a[r][c];
                    })
                }))
            };
            const rowsS = H - (1 << curI) + 1;
            const colsS = W - (1 << curJ) + 1;
            const segView = {
                type: 'table',
                name: '段の値 (区画の最小値)',
                head: Array.from({ length: colsS }, (_, c) => c),
                rows: Array.from({ length: rowsS }, (_, r) => ({
                    name: `${r}`,
                    cells: Array.from({ length: colsS }, (_, c) => {
                        const val = t[curI][curJ][r][c];
                        let st = '';
                        if (queryInfo) {
                            const answerPos = queryInfo.ansPos;
                            if (r === answerPos.r && c === answerPos.c) st = 'active';
                            else {
                                const corners = [
                                    { r: queryInfo.r1, c: queryInfo.c1 },
                                    { r: queryInfo.r1, c: queryInfo.c2 - (1 << curJ) },
                                    { r: queryInfo.r2 - (1 << curI), c: queryInfo.c1 },
                                    { r: queryInfo.r2 - (1 << curI), c: queryInfo.c2 - (1 << curJ) }
                                ];
                                for (const p of corners) {
                                    if (r === p.r && c === p.c) { st = 'cur'; break; }
                                }
                            }
                        }
                        return { v: val, state: st };
                    })
                }))
            };
            const listView = {
                type: 'list',
                name: '答え',
                items: answers.map(v => v),
                vertical: true
            };
            return [aView, segView, listView];
        }

        // 初期状態
        step([], '段 (0, 0) は表そのもの (1 × 1 の区画)。', views());

        /*  各段を構築  */
        for (let i = 0; i <= logH; i++) {
            for (let j = 0; j <= logW; j++) {
                if (i === 0 && j === 0) continue;
                const height = H - (1 << i) + 1;
                const width = W - (1 << j) + 1;
                const arr = Array.from({ length: height }, () => Array(width).fill(0));
                if (j > 0) {
                    const half = 1 << (j - 1);
                    for (let r = 0; r < height; r++) {
                        for (let c = 0; c < width; c++) {
                            arr[r][c] = Math.min(t[i][j - 1][r][c], t[i][j - 1][r][c + half]);
                        }
                    }
                } else { // j == 0, i > 0
                    const half = 1 << (i - 1);
                    for (let r = 0; r < height; r++) {
                        for (let c = 0; c < width; c++) {
                            arr[r][c] = Math.min(t[i - 1][j][r][c], t[i - 1][j][r + half][c]);
                        }
                    }
                }
                t[i][j] = arr;
                curI = i; curJ = j;
                const hpow = 1 << i, wpow = 1 << j;
                const isHorizontal = j > 0;
                step(['build'], `段 (${i}, ${j}): 縦 ${hpow} × 横 ${wpow} の区画の最小値を、${isHorizontal ? '横に並んだ' : '縦に並んだ'} 2 つの区画から求める。`, views());
            }
        }

        /*  クエリ処理  */
        for (const [r1, r2, c1, c2] of queries) {
            const height = r2 - r1, width = c2 - c1;
            const i = Math.floor(Math.log2(height));
            const j = Math.floor(Math.log2(width));
            const hpow = 1 << i, wpow = 1 << j;
            const corners = [
                { r: r1, c: c1 },
                { r: r1, c: c2 - wpow },
                { r: r2 - hpow, c: c1 },
                { r: r2 - hpow, c: c2 - wpow }
            ];
            // compute min without using spread
            let minVal = Infinity;
            let minIndex = 0;
            for (let idx = 0; idx < 4; idx++) {
                const p = corners[idx];
                const v = t[i][j][p.r][p.c];
                if (v < minVal) {
                    minVal = v;
                    minIndex = idx;
                }
            }
            const ansPos = corners[minIndex];
            queryInfo = { r1, r2, c1, c2, ansPos };
            curI = i; curJ = j;
            answers.push(minVal);
            step(['query', 'corner'], `min ${r1} ${r2} ${c1} ${c2}: 段 (${i}, ${j}) の、縦 ${hpow} × 横 ${wpow} の区画 4 つの最小値 ${corners.map(p => t[i][j][p.r][p.c]).join(', ')} から、答えは ${minVal}。`, views());
            queryInfo = null;
        }

        step([], '全部の質問に答えた。', views());
        return answers;
    }
});
