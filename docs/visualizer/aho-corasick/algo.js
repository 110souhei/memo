Viz.define({
    inputHelp: '1 行目に文字列 T (20 文字まで)、2 行目からパターンを 1 行に 1 つずつ書く (6 個まで、8 文字以内)。',
    presets: [
        {
            name: '基本の例',
            text: 'ushersheis\nhe\nshe\nhis\nhers',
        },
        {
            name: '入れ子のパターン',
            text: 'abcabcd\na\nab\nbc\nbca\nc',
        },
        {
            name: '1 個だけ (KMP と同じ)',
            text: 'aabaabaaab\naabaaa',
        },
    ],
    random() {
        const text = Viz.randomWord(12, 'abc');
        const patterns = [];
        for (let i = 0; i < 3; i++) {
            patterns.push(Viz.randomWord(Viz.rand(2, 4), 'abc'));
        }
        return [text, ...patterns].join('\n');
    },
    parse(text) {
        const words = Viz.parseWords(text, { min: 2, max: 7, maxLen: 20 });
        const patterns = words.slice(1);
        for (const p of patterns) {
            if (p.length > 8) Viz.fail('パターンは 8 文字以内にしてください');
        }
        return { text: words[0], words: patterns };
    },
    run({ text, words }, step) {
        const patterns = [...new Set(words)];
        // 頂点: 親、辺の文字、根からの文字列、子、失敗リンク (まだなら null)、ここで終わるパターンか
        const trie = [{ parent: -1, c: '', str: '', next: {}, fail: null, end: false }];
        let cur = 0, useEdge = -1, useLink = -1, pos = -1; // 使った辺と失敗リンク、読んでいる位置
        let hits = [];        // いまのステップで見つかった [開始位置, パターン, 頂点]
        const result = [];

        function views() {
            const hitLen = Math.max(0, ...hits.map(h => h[1].length));
            return [
                {
                    type: 'tree', name: 'トライ木と失敗リンク',
                    nodes: trie.map((v, i) => ({
                        parent: v.parent, edgeLabel: v.c, edgeState: i === useEdge ? 'now' : '',
                        state: (v.end ? 'done' : '') + (i === cur ? ' cur' : ''),
                        group: hits.some(h => h[2] === i) ? 1 : 0,
                    })),
                    links: trie.flatMap((v, i) => v.fail ? [{ u: i, v: v.fail, state: i === useLink ? 'alt now' : 'alt' }] : []),
                },
                {
                    type: 'table', name: 'T', head: [...text].map((_, i) => i),
                    rows: [{
                        name: 'T',
                        cells: [...text].map((v, i) => ({
                            v, group: 1,
                            state: (i <= pos && i > pos - hitLen ? 'done' : i < pos ? 'off' : '') + (i === pos ? ' cur' : ''),
                        })),
                    }],
                },
                {
                    type: 'list', name: '見つかったもの', vertical: true,
                    items: result.map(([s, w]) => ({ v: `${s}〜${s + w.length - 1}: ${w}`, state: 'done', group: 1 })),
                },
            ];
        }

        // トライ木を作る
        step([], 'パターンを順にトライ木に入れる。', views());
        for (const w of patterns) {
            const before = trie.length;
            cur = 0;
            for (const c of w) {
                if (trie[cur].next[c] === undefined) {
                    trie[cur].next[c] = trie.length;
                    trie.push({ parent: cur, c, str: trie[cur].str + c, next: {}, fail: null, end: false });
                }
                cur = trie[cur].next[c];
            }
            trie[cur].end = true;
            step(['trie'], `「${w}」を入れる。新しい頂点は ${trie.length - before} 個。`, views());
        }

        // 根から近い順に失敗リンクを張る
        const queue = Object.values(trie[0].next);
        trie[0].fail = 0;
        for (const v of queue) trie[v].fail = 0;
        cur = 0;
        step(['bfs', 'fail'], '深さ 1 の頂点の失敗リンクは、全部根を指す。', views());
        for (let k = 0; k < queue.length; k++) {
            const v = queue[k], { parent: p, c, str } = trie[v];
            queue.push(...Object.values(trie[v].next));
            if (p === 0) continue;
            let q = trie[p].fail;
            while (q !== 0 && trie[q].next[c] === undefined) q = trie[q].fail;
            const f = trie[v].fail = trie[q].next[c] ?? 0;
            cur = useLink = v;
            step(['bfs', 'fail'], f
                ? `頂点 ${v} (文字列「${str}」) の失敗リンクは、頂点 ${f} (「${trie[f].str}」) を指す。`
                : `頂点 ${v} (文字列「${str}」) の末尾で始まるものはないので、失敗リンクは根を指す。`, views());
        }

        // T を読む
        cur = 0;
        useLink = -1;
        step(['scan'], 'T を先頭から読む。根から始める。', views());
        for (pos = 0; pos < text.length; pos++) {
            const c = text[pos];
            while (cur !== 0 && trie[cur].next[c] === undefined) {
                const from = cur;
                useLink = from;
                cur = trie[from].fail;
                step(['back'], `頂点 ${from} から「${c}」で進めないので、失敗リンクで${cur ? `頂点 ${cur} ` : '根'}へ。`, views());
            }
            useLink = -1;
            const to = trie[cur].next[c];
            if (to !== undefined) cur = useEdge = to;
            step(['go'], to !== undefined ? `「${c}」を読んで頂点 ${cur} へ進む。` : `根から「${c}」で進めないので、根にとどまる。`, views());
            useEdge = -1;
            for (let v = cur; v !== 0; v = trie[v].fail) if (trie[v].end) hits.push([pos + 1 - trie[v].str.length, trie[v].str, v]);
            if (hits.length) {
                for (const [s, w] of hits) result.push([s, w]);
                step(['hit'], `頂点 ${cur} で${hits.map(h => `「${h[1]}」`).join('')}が見つかった。`, views());
                hits = [];
            }
        }
        step([], `T を読み終えた。見つかったのは全部で ${result.length} 個。`, views());
        return result;
    },
});
