Viz.define({
    inputHelp: '1 行目に「頂点数 辺数」、続けて足す順に有向辺「u v」を 1 行ずつ (0-indexed、7 頂点、10 辺まで)。',
    presets: [
        {
            name: '基本の例',
            text: '6 9\n0 1\n1 2\n2 0\n3 4\n2 3\n4 5\n5 3\n4 1\n5 0',
            pos: [[110,110],[110,330],[290,220],[450,220],[610,330],[610,110]]
        },
        {
            name: '最後につながる',
            text: '4 5\n0 1\n1 2\n2 3\n0 2\n3 0',
            pos: [[180,110],[180,330],[540,330],[540,110]]
        },
        {
            name: '閉路がない (DAG)',
            text: '4 4\n0 1\n1 2\n0 2\n2 3',
            pos: [[120,220],[300,90],[420,330],[610,220]]
        },
    ],
    random() {
        return Viz.randomGraph({ n: 6, m: 9 });
    },
    parse(text) {
        const g = Viz.parseGraph(text, { maxN: 7, maxM: 10 });
        if (!g.edges.length) Viz.fail('辺は 1 本以上書いてください');
        return g;
    },
    run({ n, edges }, step) {
        const M = edges.length, ids = edges.map((_, i) => i), t = Array(M).fill(null), low = Array(M).fill(0), high = Array(M).fill(M + 1);
        const calls = [], single = Array.from({ length: n }, (_, v) => v);
        let E = [], added = 0, comp = single, fixed = [];     // comp[v]: 成分の一番小さい頂点
        const names = list => list.map(i => `e${i}`).join(', ') || 'なし';
        const views = () => {
            const big = [...new Set(comp)].filter(c => comp.filter(x => x === c).length > 1).sort((a, b) => a - b);
            const mark = state => i => ({ state: E.includes(i) ? state : '' });
            return [
                {
                    type: 'graph', name: 'グラフ', directed: true,
                    nodes: comp.map(c => big.includes(c) ? { state: 'done', group: big.indexOf(c) } : { state: '' }),
                    edges: edges.map(({ u, v }, i) => ({ u, v, label: `e${i}`, state: [i < added ? 'use' : '', E.includes(i) ? 'now' : ''].join(' ').trim() })),
                },
                {
                    type: 'table', name: 'solve の範囲', head: ids.map(i => `e${i}`),
                    rows: [
                        { name: '下限 l', cells: ids.map(i => ({ v: low[i], ...mark('range')(i) })) },
                        { name: '上限 r', cells: ids.map(i => ({ v: high[i], ...mark('range')(i) })) },
                        { name: 't', cells: ids.map(i => t[i] === null ? null : { v: t[i], state: fixed.includes(i) ? 'active' : '' }) },
                    ],
                },
                { type: 'list', name: '呼び出し', items: calls.map(([l, r]) => `[${l}, ${r})`), vertical: true },
            ];
        };
        // 辺 e0〜e(m-1) だけのグラフの強連結成分
        const scc = m => {
            const reach = single.map(v => {
                const seen = new Set([v]);
                for (const x of seen) for (let i = 0; i < m; i++) if (edges[i].u === x) seen.add(edges[i].v);
                return seen;
            });
            return single.map(v => single.find(w => reach[v].has(w) && reach[w].has(v)));
        };

        const solve = (l, r, set) => {
            calls.push([l, r]);
            E = set;
            for (const i of set) {
                low[i] = l;
                high[i] = r;
            }
            if (r - l === 1) {
                for (const i of set) t[i] = l;
                fixed = set;
                added = 0;
                comp = single;
                step(['solve', 'leaf'], `solve(${l}, ${r}): ${names(set)} の t は ${l}。${l === M ? '最後まで同じ成分にならない。' : ''}`, views());
                fixed = [];
            } else {
                const m = (l + r) >> 1;
                added = m;
                comp = scc(m);
                const inner = set.filter(i => i < m && comp[edges[i].u] === comp[edges[i].v]), rest = set.filter(i => !inner.includes(i));
                step(['solve', 'scc', 'split'], `solve(${l}, ${r}): ${m > 1 ? `e0〜e${m - 1}` : 'e0'} を足したグラフで、両端が同じ成分の辺は ${names(inner)} (前半へ)。残りは ${names(rest)} (後半へ)。`, views());
                if (inner.length) solve(l, m, inner);
                if (rest.length) solve(m, r, rest);
            }
            calls.pop();
        };
        solve(0, M + 1, ids);

        comp = [...single];
        E = [];
        const count = () => new Set(comp).size;
        for (const time of [...new Set(t)].filter(x => x < M).sort((a, b) => a - b)) {
            E = ids.filter(i => t[i] === time);
            for (const i of E) {
                const a = comp[edges[i].u], b = comp[edges[i].v];
                comp = comp.map(c => c === a || c === b ? Math.min(a, b) : c);
            }
            added = time + 1;
            step(['merge'], `時刻 ${time}: ${names(E)} の両端を併合する。強連結成分は ${count()} 個。`, views());
        }
        E = [];
        added = M;
        step(['merge'], `e${M - 1} まで足し終えた。強連結成分は ${[...new Set(comp)].map(c => `{${single.filter(v => comp[v] === c).join(', ')}}`).join(' ')}。`, views());
        return t;
    },
});
