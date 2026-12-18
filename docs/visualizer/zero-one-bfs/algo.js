Viz.define({
    inputHelp: '1 行目に「頂点数 辺数」、続けて辺「u v コスト」を 1 行ずつ (0-indexed、有向、コストは 0 か 1)。出発点は頂点 0。',
    presets: [
        {
            name: '基本の例',
            text: '7 11\n0 1 1\n0 2 0\n2 1 0\n1 3 1\n2 4 1\n3 5 0\n4 3 0\n4 6 1\n5 6 0\n3 4 0\n2 3 1',
            pos: [[80, 220], [220, 90], [220, 350], [370, 150], [450, 350], [530, 90], [640, 220]],
        },
        {
            name: '全部コスト 1',
            text: '6 7\n0 1 1\n0 2 1\n1 3 1\n2 3 1\n3 4 1\n2 4 1\n4 5 1',
        },
        {
            name: '到達不可能な頂点あり',
            text: '6 6\n0 1 1\n1 2 0\n2 0 0\n3 4 1\n4 5 0\n0 2 1',
        },
    ],
    random() {
        const n = Viz.rand(7, 9);
        const m = Viz.rand(n + 2, n + 5);
        return Viz.randomGraph({
            n,
            m,
            weighted: true,
            minW: 0,
            maxW: 1,
            loops: false,
        });
    },
    parse(text) {
        return Viz.parseGraph(text, {
            maxN: 14,
            maxM: 30,
            weighted: true,
            minW: 0,
            maxW: 1,
            loops: false,
        });
    },
    run({ n, edges }, step) {
        // Build adjacency list
        const adj = Array.from({ length: n }, () => []);
        edges.forEach((e, id) => adj[e.u].push({ to: e.v, w: e.w, id }));
        // State variables
        const dist = Array(n).fill(Infinity);
        const prevEdge = Array(n).fill(-1);
        const fixed = Array(n).fill(false);
        const inDeque = Array(n).fill(false);
        const D = [];
        let cur = -1;      // currently processed vertex
        let nowEdge = -1;  // currently inspected edge

        dist[0] = 0;
        D.push(0);
        inDeque[0] = true;

        /** Build all views from the current state */
        function views() {
            const graph = {
                type: 'graph',
                name: 'グラフ',
                directed: true,
                nodes: dist.map((d, v) => ({
                    sub: d === Infinity ? '∞' : d,
                    state:
                        (fixed[v] ? 'done' : inDeque[v] ? 'active' : '') +
                        (v === cur ? ' cur' : ''),
                    group: 0,
                })),
                edges: edges.map((e, id) => ({
                    u: e.u,
                    v: e.v,
                    label: e.w,
                    state: (prevEdge[e.v] === id ? 'use' : '') + (id === nowEdge ? ' now' : ''),
                })),
            };
            const table = {
                type: 'table',
                name: '距離',
                head: Array.from({ length: n }, (_, i) => i),
                rows: [
                    {
                        name: '距離',
                        cells: dist.map(d => (d === Infinity ? '∞' : d)),
                    },
                ],
            };
            const list = {
                type: 'list',
                name: 'D (左が前)',
                items: D.slice(),
            };
            return [graph, table, list];
        }

        // 初期状態
        step(['init'], '出発点 0 の距離を 0、ほかは ∞ とする。D に 0 を入れる。', views());

        while (D.length > 0) {
            const v = D.shift();
            inDeque[v] = false;
            if (fixed[v]) {
                cur = -1;
                step(['old'], `D の先頭から ${v} を取り出す。もう確定しているので捨てる。`, views());
                continue;
            }
            // 確定
            fixed[v] = true;
            cur = v;
            step(['pop'], `D の先頭から ${v} を取り出す。最短距離は ${dist[v]} に確定する。`, views());
            cur = -1;

            for (const { to: u, w, id } of adj[v]) {
                nowEdge = id;
                if (dist[v] + w < dist[u]) {
                    const old = dist[u];
                    dist[u] = dist[v] + w;
                    prevEdge[u] = id;
                    if (w === 0) {
                        D.unshift(u);
                        inDeque[u] = true;
                        step(['front'], `辺 ${v} → ${u} (コスト 0): dist[${u}] を ${old === Infinity ? '∞' : old} から ${dist[u]} に更新し、D の前に入れる。`, views());
                    } else {
                        D.push(u);
                        inDeque[u] = true;
                        step(['back'], `辺 ${v} → ${u} (コスト 1): dist[${u}] を ${old === Infinity ? '∞' : old} から ${dist[u]} に更新し、D の後ろに入れる。`, views());
                    }
                } else {
                    step(['edge'], `辺 ${v} → ${u} (コスト ${w}): dist[${u}] = ${dist[u]} より短くならない。`, views());
                }
                nowEdge = -1;
            }
        }

        const listStr = dist.map(d => (d === Infinity ? '∞' : d)).join(', ');
        step(['end'], `D が空になった。最短距離は ${listStr}。`, views());

        return dist.map(d => (d === Infinity ? null : d));
    },
});
