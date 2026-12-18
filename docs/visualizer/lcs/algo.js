Viz.define({
    inputHelp: '1 行目に S、2 行目に T を半角の英数字で書く (12 文字まで)。',
    presets: [
        {
            name: '基本の例',
            text: 'axyb\nabyxb',
        },
        {
            name: 'EDPC の入力例 2',
            text: 'aa\nxayaz',
        },
        {
            name: '長めの例',
            text: 'agcat\ngactac',
        },
        {
            name: '共通の文字がない',
            text: 'abc\nxyz',
        },
    ],
    random() {
        const len = Viz.rand(5, 7);
        const w1 = Viz.randomWord(len, 'abcd');
        const w2 = Viz.randomWord(len, 'abcd');
        return `${w1}\n${w2}`;
    },
    parse(text) {
        const [s, t] = Viz.parseWords(text, { min: 2, max: 2, maxLen: 12 });
        return { s, t };
    },
    run({ s, t }, step) {
        const n = s.length, m = t.length;
        // dp[i][j]
        const dp = Array.from({ length: n + 1 }, () => Array(m + 1).fill(null)); // まだ計算していないマスは空欄

        let curPos = null; // いま見ているマス
        let rangePos = []; // 値のもとになるマス
        const visited = new Set(); // 復元で通ったマス
        const lcs = []; // 見つかった文字

        // 現在の変数からビューを作る
        function views() {
            const rows = [];
            const heads = [''].concat(Array.from(t).map(c => c));
            for (let i = 0; i <= n; i++) {
                const cells = [];
                for (let j = 0; j <= m; j++) {
                    const key = `${i}|${j}`;
                    const val = dp[i][j];
                    let state = '';
                    if (curPos && curPos.i === i && curPos.j === j) state = visited.has(key) ? 'done cur' : 'cur';
                    else if (visited.has(key)) state = 'done';
                    else if (rangePos.some(p => p.i === i && p.j === j)) state = 'range';
                    const cell = {
                        v: val,
                        state,
                    };
                    cells.push(cell);
                }
                rows.push({ name: i === 0 ? '' : s[i - 1], cells });
            }

            const listView = {
                type: 'list',
                name: 'LCS',
                items: lcs.map(v => ({ v, state: 'done' })),
            };

            return [
                { type: 'table', name: 'dp', head: heads, rows },
                listView,
            ];
        }

        // 表を埋める
        step([], `S = ${s}、T = ${t}。dp の表を上の行から順に埋める。`, views());
        for (let i = 0; i <= n; i++) dp[i][0] = 0;
        dp[0].fill(0);
        step(['init'], `どちらかが空なら、共通部分列の長さは 0。`, views());
        for (let i = 1; i <= n; i++) {
            for (let j = 1; j <= m; j++) {
                curPos = { i, j };
                rangePos = [];
                const si = s[i - 1];
                const tj = t[j - 1];
                if (si === tj) {
                    dp[i][j] = dp[i - 1][j - 1] + 1;
                    rangePos.push({ i: i - 1, j: j - 1 });
                    step(['same'], `S[${i}] = T[${j}] = ${si} が同じなので、左上の ${dp[i - 1][j - 1]} に 1 を足して ${dp[i][j]}。`, views());
                } else {
                    dp[i][j] = Math.max(dp[i - 1][j], dp[i][j - 1]);
                    rangePos.push({ i: i - 1, j }, { i, j: j - 1 });
                    step(['diff'], `S[${i}] = ${si} と T[${j}] = ${tj} が違うので、上の ${dp[i - 1][j]} と左の ${dp[i][j - 1]} の大きい方で ${dp[i][j]}。`, views());
                }
            }
        }

        // 復元
        let i = n, j = m;
        rangePos = [];
        curPos = { i, j };
        visited.add(`${i}|${j}`);
        step(['trace'], `表が埋まった。LCS の長さは ${dp[n][m]}。右下から逆にたどる。`, views());

        while (i > 0 && j > 0) {
            const si = s[i - 1];
            const tj = t[j - 1];
            if (si === tj) {
                lcs.unshift(si);
                visited.add(`${i}|${j}`);
                step(['take'], `S[${i}] = T[${j}] = ${si} なので LCS に入れて、左上へ。`, views());
                i--; j--;
            } else if (dp[i - 1][j] >= dp[i][j - 1]) {
                visited.add(`${i}|${j}`);
                step(['up'], `文字が違い、上の値が左以上なので、上へ。`, views());
                i--;
            } else {
                visited.add(`${i}|${j}`);
                step(['left'], `文字が違い、左の値の方が大きいので、左へ。`, views());
                j--;
            }
            curPos = { i, j };
        }

        visited.add(`${i}|${j}`);
        curPos = { i, j };
        const lcsStr = lcs.join('');
        const msg = lcsStr
            ? `端に着いたので終わり。LCS は「${lcsStr}」で、長さは ${lcsStr.length}。`
            : `共通部分列は空。長さは 0。`;
        step([], msg, views());
        return lcsStr;
    },
});
