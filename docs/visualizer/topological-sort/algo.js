Viz.define({
    inputHelp: '1 行目に「頂点数 辺数」、続けて辺「u v」を 1 行ずつ (0-indexed、有向)。',
    presets: [
        {
            name: '基本の例',
            text: '7 8\n0 2\n1 2\n1 3\n2 4\n3 4\n3 5\n4 6\n5 6',
            pos: [[90, 110], [90, 320], [250, 130], [250, 320], [420, 170], [430, 340], [610, 240]],
        },
        {
            name: '閉路がある',
            text: '6 6\n0 1\n1 2\n2 3\n3 1\n0 4\n4 5',
            pos: [[90, 110], [90, 320], [250, 130], [250, 320], [410, 170], [510, 340]],
        },
        {
            name: '一本道',
            text: '5 6\n3 1\n1 4\n4 0\n0 2\n3 4\n1 2',
            pos: [[90, 110], [90, 320], [250, 130], [250, 320], [410, 170]],
        },
    ],
    random() {
        const n = Viz.rand(7, 9);
        return Viz.randomGraph({ n, m: Viz.rand(n + 1, n + 5), acyclic: true });
    },
    parse(text) {
        return Viz.parseGraph(text, { maxN: 12, maxM: 30, loops: false });
    },
    run({ n, edges }, step) {
        // adjacency list with edge ids
        const adj = Array.from({ length: n }, () => []);
        edges.forEach((e, id) => adj[e.u].push({ to: e.v, id }));

        // indegrees
        const deg = Array(n).fill(0);
        edges.forEach(e => deg[e.v]++);

        const queue = [];
        const answer = [];
        const orderIdx = Array(n).fill(-1);
        const skipped = Array(edges.length).fill(false); // edge skip state
        let cur = -1;
        let nowEdge = -1;

        function views() {
            return [
                {
                    type: 'graph',
                    name: 'グラフ',
                    directed: true,
                    nodes: Array.from({ length: n }, (_, v) => ({
                        sub: orderIdx[v] === -1 ? `残${deg[v]}` : `${orderIdx[v] + 1}番`,
                        state: (orderIdx[v] !== -1 ? 'done' : (queue.includes(v) ? 'active' : '')) + (v === cur ? ' cur' : ''),
                        group: 0,
                    })),
                    edges: edges.map((e, i) => ({
                        u: e.u,
                        v: e.v,
                        state: nowEdge === i ? 'now' : (skipped[i] ? 'skip' : ''),
                    })),
                },
                {
                    type: 'table',
                    name: '入次数',
                    head: [...Array(n).keys()],
                    rows: [{ name: 'deg', cells: deg }],
                },
                {
                    type: 'list',
                    name: 'キュー (左が先頭)',
                    items: queue,
                },
                {
                    type: 'list',
                    name: '答え',
                    items: answer,
                },
            ];
        }

        // initial state
        step([], '各頂点に入る辺の本数を数える。', views());

        // init
        const zeroDeg = [];
        for (let v = 0; v < n; v++) if (deg[v] === 0) {
            queue.push(v);
            zeroDeg.push(v);
        }
        if (zeroDeg.length === 0) {
            step(['init'], '入る辺がない頂点がない。', views());
        } else {
            step(['init'], `入る辺がない頂点 ${zeroDeg.join(', ')} をキューに入れる。`, views());
        }

        while (queue.length > 0) {
            const v = queue.shift();
            cur = v;
            answer.push(v);
            orderIdx[v] = answer.length - 1;
            step(['pop'], `頂点 ${v} を取り出し、答えの ${answer.length} 番目に置く。`, views());

            for (const { to: u, id } of adj[v]) {
                nowEdge = id;
                deg[u]--;
                const newDeg = deg[u];
                step(['edge'], `辺 ${v} → ${u} を消す。deg[${u}] は ${newDeg} になった。`, views());
                skipped[id] = true; // mark edge as skipped for subsequent steps
                if (newDeg === 0) {
                    queue.push(u);
                    step(['edge', 'push'], `辺 ${v} → ${u} を消す。deg[${u}] が 0 になったので、${u} をキューに入れる。`, views());
                }
                nowEdge = -1;
            }
            cur = -1;
        }

        if (answer.length === n) {
            step(['end'], `全頂点を並べ終えた: ${answer.join(', ')}。`, views());
            return answer;
        } else {
            const remaining = [...Array(n).keys()].filter(v => orderIdx[v] === -1);
            step(['end'], `キューが空になったが、頂点 ${remaining.join(', ')} が残っている。この中に閉路があるので、順序は存在しない。`, views());
            return null;
        }
    },
});
