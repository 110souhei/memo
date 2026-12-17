Viz.define({
    inputHelp: '1 行目に「頂点数 辺数」、続けて辺「u v コスト」を 1 行ずつ (0-indexed、有向)。出発点は頂点 0。',
    presets: [
        {
            name: '基本の例',
            text: '7 11\n0 1 4\n0 2 1\n2 1 2\n1 3 5\n2 3 8\n2 4 10\n3 4 2\n3 5 6\n4 5 1\n4 6 5\n5 6 2',
            pos: [[80,220],[220,90],[220,350],[370,220],[500,350],[500,90],[640,220]],
        },
        {
            name: '何度も更新される',
            text: '5 7\n0 4 20\n0 1 1\n1 4 15\n1 2 1\n2 4 10\n2 3 1\n3 4 1',
        },
        {
            name: '届かない頂点がある',
            text: '6 6\n0 1 2\n1 2 3\n2 0 1\n3 4 1\n4 5 2\n3 1 4',
        },
    ],
    random() {
        const n = Viz.rand(7, 9);
        const m = Viz.rand(n + 3, n + 6);
        return Viz.randomGraph({
            n,
            m,
            weighted: true,
            minW: 1,
            maxW: 20,
            loops: true,
        });
    },
    parse(text) {
        return Viz.parseGraph(text, { maxN: 12, maxM: 30, weighted: true, minW: 0, maxW: 99 });
    },
    run({ n, edges }, step) {
        const adj = Array.from({ length: n }, () => []);
        edges.forEach((e, id) => adj[e.u].push({ to: e.v, w: e.w, id }));
        const dist = Array(n).fill(Infinity);
        const prevEdge = Array(n).fill(-1);
        const fixed = Array(n).fill(false);
        let Q = []; // sorted by distance then vertex
        let cur = -1;     // current popped vertex
        let nowEdge = -1; // id of the edge currently examined

        function pushQ(d, v) {
            const idx = Q.findIndex(([d0, v0]) =>
                d < d0 || (d === d0 && v < v0)
            );
            if (idx === -1) Q.push([d, v]);
            else Q.splice(idx, 0, [d, v]);
        }

        function views() {
            const nodes = Array.from({ length: n }, (_, v) => ({
                sub: dist[v] === Infinity ? '∞' : dist[v].toString(),
                state:
                    (fixed[v] ? 'done' : Q.some(([_, vv]) => vv === v) ? 'active' : '') +
                    (v === cur ? ' cur' : ''),
            }));
            const edgesView = edges.map((e, i) => ({
                u: e.u,
                v: e.v,
                state: (prevEdge[e.v] === i ? 'use' : '') + (i === nowEdge ? ' now' : ''),
                label: e.w.toString(),
            }));
            const tableRows = [
                {
                    name: 'dist',
                    cells: dist.map(d => (d === Infinity ? '∞' : d)),
                },
                {
                    name: '前の頂点',
                    cells: prevEdge.map(id => (id === -1 ? null : edges[id].u)),
                },
            ];
            const listQ = {
                type: 'list',
                name: 'Q (左が最小)',
                items: Q.map(([d, v]) => `(${d}, ${v})`),
            };
            return [
                { type: 'graph', name: 'グラフ', directed: true, nodes, edges: edgesView },
                { type: 'table', name: '距離', head: Array.from({ length: n }, (_, i) => i), rows: tableRows },
                listQ,
            ];
        }

        // init
        dist[0] = 0;
        pushQ(0, 0);
        step(['init'], '出発点 0 の距離を 0、ほかは ∞ とし、Q に (0, 0) を入れる。', views());

        while (Q.length) {
            // pop min
            const [d, v] = Q.shift();
            cur = v;
            if (d > dist[v]) {
                step(['pop', 'old'], `(${d}, ${v}) を取り出す。dist[${v}] は ${dist[v]} なので、古い情報として捨てる。`, views());
                continue;
            }
            fixed[v] = true;
            step(['pop'], `(${d}, ${v}) を取り出す。頂点 ${v} の最短距離は ${d} に確定する。`, views());
            // examine outgoing edges
            for (const { to: u, w, id } of adj[v]) {
                nowEdge = id;
                const newDist = dist[v] + w;
                const oldDist = dist[u];
                if (newDist < oldDist) {
                    dist[u] = newDist;
                    prevEdge[u] = id;
                    pushQ(newDist, u);
                    step(['edge', 'relax'],
                        `辺 ${v} → ${u} (コスト ${w}): dist[${v}] + ${w} = ${newDist} < dist[${u}] (${oldDist === Infinity ? '∞' : oldDist}) なので、dist[${u}] を ${newDist} に更新する。`,
                        views());
                } else {
                    step(['edge'],
                        `辺 ${v} → ${u} (コスト ${w}): dist[${v}] + ${w} = ${newDist} は dist[${u}] = ${oldDist} 以上なので、更新しない。`,
                        views());
                }
                nowEdge = -1;
            }
        }

        cur = -1;
        const distances = dist.map(d => (d === Infinity ? '∞' : d)).join(', ');
        step(['end'],
            `Q が空になった。最短距離は ${distances}。`,
            views());
        return dist.map(d => (d === Infinity ? null : d));
    },
});
