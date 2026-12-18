Viz.define({
    inputHelp: '文字列を 1 行に 1 つずつ書く (英数字 6 文字まで、7 個まで)。',
    presets: [
        {
            name: '基本の例',
            text: 'cat\ncar\ncard\ndog\ndo\ncart',
        },
        {
            name: '同じ文字列',
            text: 'aba\naba\nab\nabab',
        },
        {
            name: '共通部分なし',
            text: 'ab\nba\ncd',
        },
    ],
    random() {
        const words = [];
        for (let i = 0; i < 5; i++) {
            words.push(Viz.randomWord(Viz.rand(2, 4), 'ab'));
        }
        return words.join('\n');
    },
    parse(text) {
        return Viz.parseWords(text, { min: 1, max: 7, maxLen: 6 });
    },
    run(words, step) {
        // Node structure: {label, parent, next(Map), count, end}
        const nodes = [{ label: '根', parent: -1, next: new Map(), count: 0, end: false }];
        let cur = -1;           // current node index
        let nowEdge = -1;       // node index whose edge is "now"
        let total = 0;          // answer
        const processed = [];   // words already finished

        function views() {
            const actSet = new Set();
            let p = cur;
            while (p !== -1) {
                actSet.add(p);
                p = nodes[p].parent;
            }
            const treeNodes = nodes.map((n, i) => ({
                label: n.label,
                sub: n.count > 0 ? String(n.count) : '',
                state: (() => {
                    let st = '';
                    if (actSet.has(i)) {
                        st += 'active';
                        if (i === cur) st += ' cur';
                    }
                    if (n.end && !actSet.has(i)) st += ' done';
                    return st;
                })(),
                group: 0,
                parent: n.parent,
                edgeState: i === nowEdge ? 'now' : '',
                edgeLabel: '',
            }));
            return [
                {
                    type: 'tree',
                    name: 'Trie',
                    directed: false,
                    nodes: treeNodes,
                },
                {
                    type: 'list',
                    name: '文字列',
                    items: processed,
                },
                {
                    type: 'list',
                    name: '答え',
                    items: [total],
                },
            ];
        }

        // Initial state
        step(['init'], '根だけの木から始める。答えは 0。', views());

        for (const s of words) {
            // Start new word
            cur = 0;
            nowEdge = -1;
            step(['word'], `「${s}」を加える。根から始める。`, views());

            for (const c of s) {
                const curNode = nodes[cur];
                const nextIdx = curNode.next.get(c);
                let newCnt;
                if (nextIdx !== undefined) {
                    // Existing child
                    cur = nextIdx;
                    nowEdge = cur;
                    newCnt = nodes[cur].count;
                    total += newCnt;
                    nodes[cur].count = newCnt + 1;
                    step(['char', 'go', 'count'],
                        `文字 ${c} の子があるので進む。前に通った ${newCnt} 本を答えに足して ${total}。`,
                        views());
                } else {
                    // Create new child
                    const newIdx = nodes.length;
                    nodes.push({
                        label: c,
                        parent: cur,
                        next: new Map(),
                        count: 0,
                        end: false,
                    });
                    curNode.next.set(c, newIdx);
                    cur = newIdx;
                    nowEdge = cur;
                    newCnt = nodes[cur].count;   // 0
                    total += newCnt;
                    nodes[cur].count = newCnt + 1;
                    step(['char', 'new', 'count'],
                        `文字 ${c} の子がないので、新しい頂点を作る。`,
                        views());
                }
            }
            // Mark end of word
            nodes[cur].end = true;
            step(['mark'], `「${s}」の終わりの印をつける。`, views());
            // Word finished
            processed.push(s);
            cur = -1;
            nowEdge = -1;
        }
        step(['end'], `全部の組の、先頭から一致する長さの合計は ${total}。`, views());
        return total;
    },
});
