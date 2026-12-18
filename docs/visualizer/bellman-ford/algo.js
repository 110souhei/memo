Viz.define({
    // 入力形式: 1 行目に「頂点数 辺数」、続けて辺「u v コスト」を 1 行ずつ (0-indexed、有向、7 頂点・12 辺まで、コストは -20〜99)。
    inputHelp: '1 行目に「頂点数 辺数」、続けて辺「u v コスト」を 1 行ずつ (0-indexed、有向、7 頂点・12 辺まで、コストは -20〜99)。出発点は頂点 0。',
    presets: [
        {
            name: '基本の例',
            text: '5 7\n3 4 2\n2 3 -3\n1 3 4\n1 2 -2\n0 2 6\n0 1 5\n4 1 8',
            pos: [[90, 220], [260, 90], [260, 350], [450, 220], [620, 220]],
        },
        {
            name: '負閉路がある',
            text: '4 5\n0 1 2\n1 2 3\n2 3 -4\n3 1 -1\n0 3 10',
        },
        {
            name: '1 回で終わる順番',
            text: '5 4\n0 1 3\n1 2 -1\n2 3 4\n3 4 -2',
        },
    ],
    random() {
        return Viz.randomGraph({ n: 5, m: 7, weighted: true, minW: -3, maxW: 12 });
    },
    parse(text) {
        return Viz.parseGraph(text, { maxN: 7, maxM: 12, weighted: true, minW: -20, maxW: 99, loops: true });
    },
    run({ n, edges }, step) {
        const INF = Infinity;
        const dist = Array(n).fill(INF);
        dist[0] = 0;

        const edgeState = Array(edges.length).fill('');
        const lastUseEdge = Array(n).fill(-1);
        let nowEdge = -1;
        let finished = false;

        const updateCounts = Array(n).fill(null);

        // helper to format numbers
        const fmt = v => (isFinite(v) ? v : '∞');

        let negativeCycle = false;
        step(['init'], '出発点 0 の距離を 0、ほかは ∞ とする。', views());

        for (let round = 1; round <= n; round++) {
            let updated = false;
            let roundUpdates = 0;

            for (let id = 0; id < edges.length; id++) {
                const { u, v, w } = edges[id];
                nowEdge = id;

                if (!isFinite(dist[u])) {
                    step(['round', 'edge'],
                        `${round} 回目、辺 ${u} → ${v} (コスト ${w}): ${u} にまだ届いていないので、何もしない。`,
                        views());
                } else {
                    const x = dist[u] + w;
                    if (x < dist[v]) {
                        const old = dist[v];
                        dist[v] = x;
                        updated = true;
                        roundUpdates++;
                        if (lastUseEdge[v] !== -1) edgeState[lastUseEdge[v]] = '';
                        lastUseEdge[v] = id;
                        edgeState[id] = 'use';
                        step(['round', 'edge', 'relax'],
                            `${round} 回目、辺 ${u} → ${v} (コスト ${w}): dist[${v}] を ${fmt(old)} から ${fmt(dist[v])} に更新する。`,
                            views());
                    } else {
                        step(['round', 'edge'],
                            `${round} 回目、辺 ${u} → ${v} (コスト ${w}): dist[${u}] + ${w} = ${x} は dist[${v}] = ${fmt(dist[v])} 以上なので、更新しない。`,
                            views());
                    }
                }

                nowEdge = -1;
            }

            updateCounts[round - 1] = roundUpdates;

            if (!updated) {
                finished = true;
                nowEdge = -1;
                const distStr = dist.map(v => (isFinite(v) ? v : '∞')).join(', ');
                step(['stop'],
                    `${round} 回目は 1 度も更新がなかった。最短距離は ${distStr}。`,
                    views());
                break;
            } else if (round === n) {
                negativeCycle = true;
                finished = true;
                step(['neg'],
                    `${n} 回目にも更新があったので、出発点から届く負閉路がある。最短距離は決まらない。`,
                    views());
                break;
            }
        }

        const res = negativeCycle
            ? 'negative cycle'
            : dist.map(v => (isFinite(v) ? v : null));
        return res;

        function views() {
            return [
                {
                    type: 'graph',
                    name: 'グラフ',
                    directed: true,
                    nodes: dist.map((d, i) => ({
                        sub: isFinite(d) ? d : '∞',
                        state: !isFinite(d) ? '' : (finished && !negativeCycle ? 'done' : 'active') + (nowEdge >= 0 && edges[nowEdge].v === i ? ' cur' : ''),
                        group: 0,
                    })),
                    edges: edges.map((e, i) => ({
                        u: e.u,
                        v: e.v,
                        label: e.w,
                        state: edgeState[i] + (i === nowEdge ? ' now' : ''),
                        group: 0,
                    })),
                },
                {
                    type: 'table',
                    name: '距離',
                    head: Array.from({ length: n }, (_, i) => i),
                    rows: [{ name: 'dist', cells: dist.map(v => (isFinite(v) ? v : '∞')) }],
                },
                {
                    type: 'table',
                    name: '更新の回数',
                    head: Array.from({ length: n }, (_, i) => i + 1),
                    rows: [{ name: '更新', cells: updateCounts }],
                },
            ];
        }
    },
});
