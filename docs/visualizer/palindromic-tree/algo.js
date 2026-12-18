// docs/visualizer/palindromic-tree/algo.js
Viz.define({
    // Input description
    inputHelp: '英小文字の文字列を 1 つ (10 文字まで)。',
    // Presets for the visualizer
    presets: [
        {
            name: '基本の例',
            text: 'abacaba',
        },
        {
            name: '同じ文字',
            text: 'aaaa',
        },
        {
            name: '偶数の回文',
            text: 'abbaab',
        },
        {
            name: 'もうある回文',
            text: 'abcabc',
        },
    ],
    // Random input generator
    random() {
        return Viz.randomWord(Viz.rand(5, 8), 'abc');
    },
    // Parser
    parse(text) {
        const words = Viz.parseWords(text, { min: 1, max: 1, maxLen: 10 });
        const word = words[0];
        if (!/^[a-z]+$/.test(word)) {
            Viz.fail('英小文字で書いてください');
        }
        return word;
    },
    // Main execution
    run(word, step) {
        const s = word;
        const n = s.length;
        // Node structure
        const nodes = [
            { len: -1, link: 0, pal: '-1', children: {}, parent: -1, edgeLabel: undefined },
            { len: 0,  link: 0, pal: '空', children: {}, parent: -1, edgeLabel: undefined },
        ];
        let last = 1;                // last node (longest palindrome suffix)
        let activeIdx = null;         // node created this step
        let curPos = -1;             // current position in string

        let curV = null;             // v of this step
        let found = null;            // node found or made in this step

        function views() {
            const treeNodes = nodes.map((node, i) => ({
                parent: node.parent,
                label: node.pal,
                sub: String(node.len),
                state: [i === activeIdx ? 'active' : '', i === curV ? 'cur' : ''].filter(Boolean).join(' '),
                edgeLabel: node.edgeLabel,
            }));
            const tree = {
                type: 'tree',
                name: '回文木 (下の数字は長さ)',
                nodes: treeNodes,
                links: curPos >= 0 ? [{ u: last, v: nodes[last].link, state: 'alt' }] : [],
            };
            const start = found !== null ? curPos - nodes[found].len + 1 : null;
            const cells = [...s].map((ch, i) => ({
                v: ch,
                state: i === curPos ? 'cur' : start !== null && start <= i && i <= curPos ? 'range' : '',
            }));
            const table = { type: 'table', name: 's', head: [...Array(n).keys()], rows: [{ name: 's', cells }] };
            const list = { type: 'list', name: '回文', items: nodes.slice(2).map(node => ({ v: node.pal, state: 'done' })), vertical: true };
            return [tree, table, list];
        }

        step(['init'], '根 -1 と根 0 から始める。', views());

        for (let i = 0; i < n; i++) {
            const c = s[i];
            curPos = i;
            found = null;
            let v = last;
            for (;;) {
                const j = i - nodes[v].len - 1;
                if (j >= 0 && s[j] === c) break;
                curV = v;
                step(['find'], j < 0 ? `「${nodes[v].pal}」の前に文字がないので、link をたどる。` : `s[${i}] = ${c}。「${nodes[v].pal}」の前の文字 s[${j}] は ${s[j]} で違うので、link をたどる。`, views());
                v = nodes[v].link;
            }
            curV = v;
            const childIdx = nodes[v].children[c];
            if (childIdx !== undefined) {
                last = found = childIdx;
                step(['find', 'exist', 'last'], `「${nodes[v].pal}」の前後に ${c} をつけた「${nodes[childIdx].pal}」はもうある。`, views());
                continue;
            }
            let linkIdx = 1;
            if (v !== 0) {
                let l = nodes[v].link;
                while (!(i - nodes[l].len - 1 >= 0 && s[i - nodes[l].len - 1] === c)) l = nodes[l].link;
                linkIdx = nodes[l].children[c];
            }
            const newIdx = nodes.length;
            nodes.push({ len: nodes[v].len + 2, link: linkIdx, pal: v === 0 ? c : c + (v === 1 ? '' : nodes[v].pal) + c, children: {}, parent: v, edgeLabel: c });
            nodes[v].children[c] = newIdx;
            activeIdx = last = found = newIdx;
            const linkStr = linkIdx === 1 ? '空' : nodes[linkIdx].pal;
            step(['find', 'new', 'link', 'last'], v === 0 ? `${c} 1 文字の「${c}」は新しい回文。link は「空」。` : `「${nodes[v].pal}」の前後に ${c} をつけた「${nodes[newIdx].pal}」は新しい回文。link は「${linkStr}」。`, views());
            activeIdx = null;
        }

        curV = null; found = null; curPos = n;
        const result = nodes.length - 2;
        step([], `異なる回文は ${result} 個。`, views());
        return result;
    },
});
