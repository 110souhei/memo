// docs/visualizer/suffix-automaton/algo.js
Viz.define({
    inputHelp: '英小文字の文字列を 1 つ (8 文字まで) 入力してください。',
    presets: [
        { name: '基本の例', text: 'abcbc' },
        { name: '同じ文字',   text: 'aaaa' },
        { name: '複製が起きる', text: 'abbb' },
    ],
    random() {
        const len = Viz.rand(4, 6);
        return Viz.randomWord(len, 'ab');
    },
    parse(text) {
        const words = Viz.parseWords(text, { min: 1, max: 1, maxLen: 8 });
        if (!/^[a-z]+$/.test(words[0])) {
            Viz.fail('英小文字で書いてください');
        }
        return words[0];
    },
    run(text, step) {
        // ----------  状態と必要データ ----------
        const states = [{ len: 0, link: -1, next: new Map() }];   // {len, link, next: Map}
        const transitions = []; // {from, to, char}
        let nowEdges = []; // transitions that are "now" in the current step

        function setTransition(from, char, to) {
            const t = transitions.find(t => t.from === from && t.char === char);
            if (t) {
                t.to = to;
            } else {
                transitions.push({ from, to, char });
            }
        }

        // ----------  ビュー構築 ----------
        function views(curIndices, activeIdx, countStrLen) {
            const nodes = states.map((s, i) => {
                let st = '';
                if (curIndices.includes(i)) st += 'cur';
                if (activeIdx === i) st += (st ? ' ' : '') + 'active';
                return { label: i, sub: s.len, state: st.trim(), group: 0 };
            });

            const edges = [];
            for (const t of transitions) {
                const isNow = nowEdges.some(e => e.from === t.from && e.char === t.char);
                edges.push({ u: t.from, v: t.to, label: t.char, state: isNow ? 'now' : '' });
            }
            for (let i = 1; i < states.length; i++) {
                const l = states[i].link;
                if (l >= 0) edges.push({ u: i, v: l, state: 'alt' });
            }

            const table = {
                type: 'table',
                name: 's',
                head: [...Array(countStrLen).keys()].map(i => String(i + 1)),
                rows: [
                    { name: 's', cells: text.slice(0, countStrLen).split('') },
                ],
            };

            return [
                { type: 'graph', name: 'オートマトン', directed: true, nodes, edges },
                table,
                {
                    type: 'list',
                    name: '異なる部分文字列の個数',
                    vertical: true,
                    items: [{ v: count, state: 'done', group: 0 }],
                },
            ];
        }

        // ----------  アルゴリズム実装 ----------
        let last = 0;
        let count = 0;
        let processedLen = 0; // number of characters processed

        step(['init'], '状態 0 (空文字列) だけから始める。', views([], null, processedLen));

        for (const c of text) {
            // ----  新しい状態を作る ----
            const curIdx = states.length;
            const lenCur = states[last].len + 1;
            states.push({ len: lenCur, link: -1, next: new Map() });

            processedLen++; // we have added a character
            step(['new'], `文字 ${c} を足す。状態 ${curIdx} (len ${lenCur}) を作る。`, views([curIdx], null, processedLen));

            // ----  walk: missing transitions ----
            let p = last;
            nowEdges = [];
            while (p !== -1 && !states[p].next.has(c)) {
                states[p].next.set(c, curIdx);
                setTransition(p, c, curIdx);
                nowEdges = [{ from: p, char: c }];
                step(['walk'], `状態 ${p} には ${c} の遷移がないので、${c} → ${curIdx} を張る。`, views([curIdx], p, processedLen));
                p = states[p].link;
            }

            // ----  link の決定 ----
            if (p === -1) {
                states[curIdx].link = 0;
                nowEdges = [];
                step(['root'], `link をたどり終えたので、link[${curIdx}] = 0。`, views([curIdx], null, processedLen));
            } else {
                const q = states[p].next.get(c);
                if (states[p].len + 1 === states[q].len) {
                    states[curIdx].link = q;
                    nowEdges = [];
                    step(['same'], `状態 ${p} の ${c} の遷移先は ${q}。len が ${states[p].len} + 1 = ${states[q].len} なので、link[${curIdx}] = ${q}。`, views([curIdx], p, processedLen));
                } else {
                    const cloneIdx = states.length;
                    const cloneState = {
                        len: states[p].len + 1,
                        link: states[q].link,
                        next: new Map(states[q].next),
                    };
                    states.push(cloneState);
                    states[curIdx].link = cloneIdx;
                    states[q].link = cloneIdx;

                    const changed = [];
                    let p2 = p;
                    while (p2 !== -1 && states[p2].next.get(c) === q) {
                        setTransition(p2, c, cloneIdx);
                        changed.push(p2);
                        p2 = states[p2].link;
                    }
                    nowEdges = changed.map(idx => ({ from: idx, char: c }));
                    step(['clone'], `状態 ${p} の ${c} の遷移先 ${q} は len が ${states[q].len} で合わない。複製 ${cloneIdx} (len ${states[cloneIdx].len}) を作り、遷移を付け替える。`, views([curIdx, cloneIdx], p, processedLen));
                }
            }

            // ----  last を更新 ----
            last = curIdx;
            count = states.reduce((acc, s, i) => {
                if (i === 0) return acc;
                return acc + s.len - states[s.link].len;
            }, 0);
            nowEdges = [];
            step(['last'], `last を ${curIdx} にする。異なる部分文字列は ${count} 個。`, views([curIdx], null, processedLen));
        }

        return count;
    },
});
