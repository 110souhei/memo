Viz.define({
    inputHelp: '1 行目に頂点 0, 1, 2, ... の行き先を順に書く (10 頂点まで)。2 行目以降は「go v k」または「v k」を 1 行ずつ (v は 0 以上 n−1 未満、k は 0〜1000)。',
    presets: [
        {
            name: '基本の例',
            text: '3 0 1 4 5 6 3 2\n7 13\n2 1000',
            pos: [[90, 215], [220, 340], [220, 90], [390, 90], [590, 80], [500, 210], [390, 350], [600, 350]]
        },
        {
            name: '1 つの輪',
            text: '1 2 3 4 5 6 0\n0 10\n3 365',
        },
        {
            name: '自分に戻る頂点',
            text: '1 2 2 1 3\n4 2\n0 9',
        }
    ],
    random() {
        const n = 8;
        const a = Array.from({ length: n }, () => Viz.rand(0, n - 1));
        const q = 2;
        let txt = a.join(' ');
        for (let i = 0; i < q; ++i) {
            const v = Viz.rand(0, n - 1);
            const k = Viz.rand(1, 60);
            txt += `\ngo ${v} ${k}`;
        }
        return txt;
    },
    parse(text) {
        const lines = text.trim().split(/\n/);
        const a = Viz.parseArray(lines[0], { min: 1, max: 10, lo: 0, hi: 9 });
        const n = a.length;
        const queries = [];
        for (let i = 1; i < lines.length; ++i) {
            const m = /^\s*(?:go\s+)?(\d+)\s+(\d+)\s*$/.exec(lines[i]); // accept optional 'go'
            if (!m) Viz.fail(`行 ${i + 1} を解釈できません`);
            const v = +m[1], k = +m[2];
            if (v < 0 || v >= n) Viz.fail(`頂点の番号は 0 以上 ${n - 1} 以下にしてください`);
            if (k < 0 || k > 1000) Viz.fail('k は 0〜1000 にしてください');
            queries.push({ kind: 'go', args: [v, k] });
        }
        for (let i = 0; i < a.length; ++i) {
            if (a[i] < 0 || a[i] >= n) {
                Viz.fail(`行き先は 0 以上 ${n - 1} 以下にしてください`);
            }
        }
        return { a, queries };
    },
    run({ a, queries }, step) {
        const n = a.length;
        const maxK = Math.max(...queries.map(q => q.args[1]), 0);
        const LOG = Math.max(1, Math.floor(Math.log2(maxK)) + 1);
        const nxt = Array.from({ length: LOG }, () => Array(n).fill(null));

        const doneNodes = Array(n).fill(false);

        function views(curNode, bitIdx, usedRow, usedCol, answersSoFar) {
            const tableRows = [];
            for (let j = 0; j < LOG; ++j) {
                const row = [];
                for (let v = 0; v < n; ++v) {
                    const val = nxt[j][v];
                    if (j === usedRow && v === usedCol) {
                        row.push({ v: val === null ? '' : val, state: 'active', group: 0 });
                    } else {
                        row.push(val);
                    }
                }
                tableRows.push({ name: `j = ${j} (${2 ** j} 回)`, cells: row });
            }

            const bits = [];
            for (let j = LOG - 1; j >= 0; --j) {
                bits.push({
                    v: Math.floor(maxK / (1 << j)) % 2,
                    state: j === bitIdx ? 'active' : '',
                    group: 0
                });
            }

            const graphNodes = Array.from({ length: n }, (_, v) => ({
                sub: '',
                state: v === curNode
                    ? 'cur'
                    : doneNodes[v] ? 'done' : 'range',
                group: 0
            }));

            const graphEdges = a.map((to, v) => ({ u: v, v: to, state: '' }));
            if (bitIdx !== null && usedRow !== null && curNode !== null) {
                const target = nxt[usedRow][curNode];
                graphEdges.push({
                    u: curNode,
                    v: target === null ? -1 : target,
                    label: `${1 << usedRow} 回`,
                    state: 'now',
                    group: 0
                });
            }

            const graph = {
                type: 'graph',
                name: 'グラフ',
                directed: true,
                nodes: graphNodes,
                edges: graphEdges
            };

            const table = {
                type: 'table',
                name: 'nxt',
                head: Array.from({ length: n }, (_, i) => i),
                rows: tableRows
            };

            const bitsList = {
                type: 'list',
                name: 'k の 2 進表示',
                items: bits.map(b => ({ v: b.v, state: b.state, group: b.group }))
            };

            const ansList = {
                type: 'list',
                name: '答え',
                items: answersSoFar.map(v => ({ v }))
            };

            return [graph, table, bitsList, ansList];
        }


        // base
        for (let v = 0; v < n; ++v) nxt[0][v] = a[v];
        step(['base'], '1 回進んだ先は、行き先そのもの。', views(null, null, 0, null, []));

        // build
        for (let j = 1; j < LOG; ++j) {
            for (let v = 0; v < n; ++v) {
                nxt[j][v] = nxt[j - 1][nxt[j - 1][v]];
            }
            step(['build'], `2^${j} = ${2 ** j} 回進んだ先は、${2 ** (j - 1)} 回進んだ先から、さらに ${2 ** (j - 1)} 回進んだ先。`, views(null, null, j, null, []));
        }

        const answers = [];
        for (const { args } of queries) {
            let [v, k] = args;
            const origV = v;
            const origK = k;
            step([], `頂点 ${v} から ${k} 回進める。`, views(null, null, null, null, answers));
            for (let j = 0; j < LOG; ++j) {
                if (k & (1 << j)) {
                    const old = v;
                    v = nxt[j][v];
                    step(['bit1'], `k = ${origK} の桁 ${j} は 1。${old} から ${2 ** j} 回進んで ${v} へ。`, views(old, j, j, null, answers));
                } else {
                    step(['bit0'], `k = ${origK} の桁 ${j} は 0。進まない。`, views(v, j, null, null, answers));
                }
            }
            answers.push(v);
            doneNodes[v] = true;
            step(['ret'], `${origV} から ${origK} 回進んだ先は ${v}。`, views(v, null, null, null, answers));
        }

        step([], '全部の質問に答えた。', views(null, null, null, null, answers));
        return answers;
    },
});
