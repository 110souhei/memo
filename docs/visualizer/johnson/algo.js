Viz.define({
    inputHelp: '1 行目に「頂点数 辺数」、続けて有向辺「u v 重み」を 1 行ずつ (0-indexed、重みは -9〜9)。',
    presets: [
        {
            name: '基本の例',
            text: '5 7\n0 1 4\n0 2 2\n1 3 -3\n2 1 1\n2 4 6\n3 4 2\n4 0 3',
        },
        {
            name: '負の辺が多い',
            text: '4 5\n0 1 -2\n1 2 -1\n0 2 2\n2 3 -4\n3 1 6',
        },
        {
            name: '負の閉路',
            text: '3 3\n0 1 1\n1 2 -3\n2 0 1',
        },
    ],
    random() {
        const n = Viz.rand(4, 7);
        const m = Viz.rand(n, Math.min(n * 3, 14));
        return Viz.randomGraph({ n, m, weighted: true, minW: -2, maxW: 9, loops: false });
    },
    parse(text) { return Viz.parseGraph(text, { maxN: 7, maxM: 14, weighted: true, minW: -9, maxW: 9, loops: false }); },
    run({ n, edges }, step) {
        const es = edges.map(e => ({ ...e, w2: null }));
        const h = Array(n).fill(0);
        const dists = Array.from({ length: n }, () => Array(n).fill(null));

        const computed = Array(n).fill(false);
        function makeViews(cur = -1, done = [], treeEdges = []) {
            const graph = {
                type: 'graph',
                name: 'グラフ',
                directed: true,
                nodes: Array.from({ length: n }, (_, v) => ({
                    sub: `h=${h[v]}`,
                    state: v === cur ? 'cur' : done.includes(v) ? 'done' : '',
                })),
                edges: es.map(e => ({
                    u: e.u,
                    v: e.v,
                    label: e.w2 === null ? `${e.w}` : `${e.w} → ${e.w2}`,
                    state: treeEdges.includes(e) ? 'use' : '',
                })),
            };

            const table = {
                type: 'table',
                name: '最短距離 d(行 → 列)',
                head: Array.from({ length: n }, (_, i) => i.toString()),
                rows: Array.from({ length: n }, (_, s) => ({
                    name: `${s}`,
                    cells: dists[s].map(v => (computed[s] ? { v: v === null ? '∞' : v, state: s === cur ? 'active' : '' } : null)),
                })),
            };

            return [graph, table];
        }

        step(['super'], 'すべての頂点に h = 0 を置く。', makeViews());

        let changed = true;
        let round = 0;
        while (changed && round < n) {
            changed = false;
            const changes = [];
            round++;
            for (const e of es) {
                const u = e.u, v = e.v, w = e.w;
                if (h[v] > h[u] + w) {
                    h[v] = h[u] + w;
                    changes.push(`h(${v}) = ${h[v]}`);
                    changed = true;
                }
            }
            if (changed) {
                const msg = `${round} 回目: ${changes.join(', ')} に更新する。`;
                step(['bf'], msg, makeViews());
            }
        }

        if (round === n && changed) {
            step(['neg'], `${n} 回目でも更新が起きるので、負の閉路がある。最短距離は決まらない。`, makeViews());
            return 'negative cycle';
        }

        for (const e of es) {
            e.w2 = e.w + h[e.u] - h[e.v];
        }
        step(['reweight'], '更新が止まった。辺の重みを w + h(u) − h(v) に付け替える。どれも 0 以上になる。', makeViews());

        const INF = 1e18;

        for (let s = 0; s < n; s++) {
            const dist = Array(n).fill(INF);
            const prev = Array(n).fill(null);
            const inQ = Array(n).fill(true);
            dist[s] = 0;

            while (true) {
                let u = -1;
                let du = INF;
                for (let i = 0; i < n; i++) if (inQ[i] && dist[i] < du) {
                    du = dist[i];
                    u = i;
                }
                if (u === -1) break;
                inQ[u] = false;
                for (const e of es) {
                    if (e.u !== u) continue;
                    const v = e.v;
                    const nd = dist[u] + e.w2;
                    if (nd < dist[v]) {
                        dist[v] = nd;
                        prev[v] = e;
                    }
                }
            }

            const doneSet = [];
            for (let t = 0; t < n; t++) {
                if (dist[t] === INF) dists[s][t] = null;
                else {
                    const real = dist[t] - h[s] + h[t];
                    dists[s][t] = real !== Infinity ? real : null;
                }
                if (dist[t] < INF) doneSet.push(t);
            }

            computed[s] = true;
            step(['dijkstra'], `頂点 ${s} から Dijkstra 法。付け替えた重みでの距離を、d = d' − h(${s}) + h(t) で元に戻す。`, makeViews(s, doneSet, prev.filter(e => e)));
        }

        step(['end'], '全点対の最短距離が求まった。', makeViews());
        return dists;
    },
});
