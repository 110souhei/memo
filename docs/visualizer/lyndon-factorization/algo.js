Viz.define({
    // 入力形式：1 行に英数字文字列（長さ 1〜18）
    inputHelp: '1 行目に文字列（英数字、18 文字まで）を入力してください。',
    presets: [
        { name: '基本の例', text: 'abcababcaab' },
        { name: '全部同じ文字', text: 'aaaa' },
        { name: '1 つの Lyndon 文字列', text: 'aabab' },
        { name: '大きい順', text: 'edcba' },
    ],
    // ランダムな入力（長さ 12、英字 'ab'）
    random() { return Viz.randomWord(12, 'ab'); },
    // 文字列を取得
    parse(text) {
        const w = Viz.parseWords(text, { min: 1, max: 1, maxLen: 18 });
        if (w.length !== 1) Viz.fail('文字列を 1 つだけ入力してください。');
        return w[0];
    },
    // Duval のアルゴリズムで Lyndon 分解
    run(s, step) {
        const N = s.length;
        let i = 0;
        const factors = [];                // [{start,end}]
        const groupNext = () => (factors.length % 8);

        // ビューを生成する関数
        function views() {
            const head = [];
            for (let idx = 0; idx < N; idx++) head.push(idx);
            const rowS = [];
            const rowPos = [];

            for (let idx = 0; idx < N; idx++) {
                const char = s[idx];
                let state = '';
                let group = 0;

                // 既に分解された範囲
                for (let fi = 0; fi < factors.length; fi++) {
                    const [st, ed] = factors[fi];
                    if (idx >= st && idx < ed) {
                        state = 'done';
                        group = fi % 8;
                        break;
                    }
                }

                // アクティブ範囲 i .. j-1（未決定部分）
                if (state !== 'done' && idx >= i && idx < j) {
                    state = state ? `${state} active` : 'active';
                }
                // cur 位置
                if (state && state !== 'done' &&
                    (idx === k || (j < N && idx === j))) {
                    state = state ? `${state} cur` : 'cur';
                }

                rowS.push({ v: char, state, group });

                // 位置ラベル
                if (idx === i) rowPos.push('i');
                else if (idx === k) rowPos.push('k');
                else if (j < N && idx === j) rowPos.push('j');
                else rowPos.push(null);
            }

            return [
                {
                    type: 'table',
                    name: 's',
                    head,
                    rows: [
                        { name: 's', cells: rowS },
                        { name: '位置', cells: rowPos },
                    ],
                },
                {
                    type: 'list',
                    name: '分解',
                    vertical: true,
                    items: factors.map(([st, ed]) => s.slice(st, ed)),
                },
            ];
        }

        // 初期状態
        let j = 1, k = 0;
        step([], `「${s}」を先頭から切り分ける。`, views());

        while (i < N) {
            j = i + 1;
            k = i;
            step(['start'], `i = ${i} から読み始める。j = ${i + 1}、k = ${i}。`, views());

            // inner loop
            while (j < N && s.charCodeAt(k) <= s.charCodeAt(j)) {
                const a = s.charAt(k);
                const b = s.charAt(j);
                if (s.charCodeAt(k) < s.charCodeAt(j)) {
                    step(['loop', 'greater', 'next'],
                        `s[${k}] = ${a} < s[${j}] = ${b}。ここまで全体が 1 つの Lyndon 文字列になるので、k を ${i} に戻す。`,
                        views());
                    k = i;
                } else {
                    step(['loop', 'equal', 'next'],
                        `s[${k}] = s[${j}] = ${a}。くり返しの続きなので、k も 1 つ進める。`,
                        views());
                    k++;
                }
                j++;
            }

            // 切断
            if (j === N) {
                step(['cut'], `終わりまで読んだので切る。`, views());
            } else {
                step(['cut'],
                    `s[${k}] = ${s.charAt(k)} > s[${j}] = ${s.charAt(j)} なので切る。`,
                    views());
            }

            const len = j - k;
            const extracts = [];
            while (i <= k) {
                extracts.push(s.slice(i, i + len));
                factors.push([i, i + len]);
                i += len;
            }
            step(['cut'],
                `長さ ${len} の${extracts.map(f => `「${f}」`).join("、")}を切り出す。`,
                views());
        }

        step(['end'],
            `Lyndon 分解は ${factors.map(([st, ed]) => s.slice(st, ed)).join(' | ')}。`,
            views());
        return factors.map(([st, ed]) => s.slice(st, ed));
    },
});
