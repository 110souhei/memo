Viz.define({
    inputHelp: '1 行目に「変数の数 制約の数」、続けて制約「u v w」(x_v - x_u ≤ w) を 1 行ずつ (0-indexed、w は -9〜20) 。',
    presets: [
        {
            name: '基本の例',
            text: '5 7\n0 1 4\n0 2 6\n1 2 1\n2 3 3\n1 3 7\n3 4 2\n4 1 -1',
        },
        {
            name: '負の重み',
            text: '4 4\n0 1 5\n1 2 -3\n0 2 4\n2 3 2',
        },
        {
            name: '矛盾する',
            text: '3 3\n0 1 2\n1 2 -4\n2 1 3',
        },
    ],
    random() {
        return Viz.randomGraph({ n: 5, m: 7, weighted: true, minW: -2, maxW: 9 });
    },
    parse(text) {
        return Viz.parseGraph(text, {
            maxN: 8,
            maxM: 14,
            weighted: true,
            minW: -9,
            maxW: 20,
        });
    },
    run({ n, edges }, step) {
        const INF = Infinity;
        const d = Array(n).fill(INF);
        d[0] = 0;
        let cur = -1;
        let nowEdge = -1;

        function views() {
            return [
                {
                    type: 'graph',
                    name: '制約のグラフ (辺 u → v は x_v - x_u ≤ w)',
                    directed: true,
                    nodes: d.map((v, i) => ({
                        sub: v === INF ? '∞' : '' + v,
                        state:
                            (v !== INF ? 'active' : '') +
                            (i === cur ? ' cur' : ''),
                    })),
                    edges: edges.map((e, i) => ({
                        u: e.u,
                        v: e.v,
                        label: '' + e.w,
                        state: i === nowEdge ? 'now' : '',
                    })),
                },
                {
                    type: 'table',
                    name: 'd (x_v - x_0 の最大値)',
                    head: Array.from({ length: n }, (_, i) => i),
                    rows: [
                        {
                            name: 'd',
                            cells: d.map(v => (v === INF ? null : v)),
                        },
                    ],
                },
            ];
        }

        step(['init'], 'd[0] = 0、ほかは ∞ とする。', views());

        for (let k = 1; k < n; ++k) {
            let changed = false;
            step(['round'], `${k} 回目: 全部の制約を順に見る。`, views());
            for (let i = 0; i < edges.length; ++i) {
                const e = edges[i];
                if (d[e.u] !== INF && d[e.u] + e.w < d[e.v]) {
                    const old = d[e.v];
                    d[e.v] = d[e.u] + e.w;
                    cur = e.v;
                    nowEdge = i;
                    changed = true;
                    const oldStr = old === INF ? '∞' : '' + old;
                    const newStr = d[e.v] === INF ? '∞' : '' + d[e.v];
                    step(
                        ['relax'],
                        `x${e.v} - x${e.u} ≤ ${e.w}: d[${e.v}] を ${oldStr} から ${newStr} に下げる。`,
                        views()
                    );
                    cur = -1;
                    nowEdge = -1;
                }
            }
            if (!changed) {
                step(['round'], `${k} 回目は何も変わらなかったので、ここで終わり。`, views());
                break;
            }
        }

        // negative cycle check
        for (let i = 0; i < edges.length; ++i) {
            const e = edges[i];
            if (d[e.u] !== INF && d[e.u] + e.w < d[e.v]) {
                step(
                    ['check'],
                    `x${e.v} - x${e.u} ≤ ${e.w} がまだ守れない。制約が矛盾している。`,
                    views()
                );
                return null;
            }
        }

        step(['check'], 'もう下げられる制約はない。', views());

        const answer = d.map(v => (v === INF ? null : v));
        step(
            ['end'],
            `x_v - x_0 の最大値は ${answer.map(v => (v === null ? '∞' : v)).join(', ')}。`,
            views()
        );
        return answer;
    },
});
