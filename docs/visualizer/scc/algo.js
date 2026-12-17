Viz.define({
    inputHelp: '1 行目に「頂点数 辺数」、続けて辺「u v」を 1 行ずつ (0-indexed、自己ループも可)。',
    presets: [
        {
            name: '基本の例',
            text: '8 11\n0 1\n1 2\n2 0\n2 3\n3 4\n4 5\n5 3\n5 7\n1 6\n6 7\n7 6',
            pos: [[90, 215], [220, 340], [220, 90], [390, 90], [590, 80], [500, 210], [390, 350], [600, 350]],
        },
        {
            name: 'ACL Practice G の入力例',
            text: '6 7\n1 4\n5 2\n3 0\n5 5\n4 1\n0 3\n4 2',
            pos: [[130, 120], [330, 120], [500, 320], [130, 320], [330, 320], [600, 130]],
        },
        { name: '閉路がない (DAG)', text: '6 6\n0 1\n0 2\n1 3\n2 3\n3 4\n3 5' },
        { name: '全体が 1 つの成分', text: '6 7\n0 1\n1 2\n2 3\n3 4\n4 5\n5 0\n1 4' },
    ],
    random() {
        const n = Viz.rand(7, 9);
        return Viz.randomGraph({ n, m: Viz.rand(n + 2, n + 5) });
    },
    parse(text) {
        return Viz.parseGraph(text, { maxN: 14, maxM: 40, loops: true });
    },
    run({ n, edges }, step) {
        const adj = Array.from({ length: n }, () => []);
        edges.forEach((e, id) => adj[e.u].push({ to: e.v, id }));
        const ord = Array(n).fill(null), low = Array(n).fill(null), comp = Array(n).fill(null);
        const color = Array(n).fill(null);                // 成分が見つかった順番 (色に使う)
        const edgeState = Array(edges.length).fill('');   // 見終わった辺の種類。あとのステップでも残す
        const st = [], found = [];
        let now = 0, cur = -1, nowEdge = -1, finished = false;

        const set = vs => `{${[...vs].sort((a, b) => a - b).join(', ')}}`;

        // 現在の変数から、毎回同じ並びのビューを作る
        function views() {
            const order = finished ? [...found].reverse() : found;
            return [
                {
                    type: 'graph', name: 'グラフ', directed: true,
                    nodes: ord.map((o, v) => ({
                        sub: finished ? `成分${comp[v]}` : o === null ? '' : `${o}/${low[v]}`,
                        state: (color[v] !== null ? 'done' : o !== null ? 'active' : '') + (v === cur ? ' cur' : ''),
                        group: color[v] ?? 0,
                    })),
                    edges: edges.map((e, i) => ({ u: e.u, v: e.v, state: edgeState[i] + (i === nowEdge ? ' now' : '') })),
                },
                {
                    type: 'table', name: '配列', head: ord.map((_, v) => v),
                    rows: [{ name: 'ord', cells: ord }, { name: 'low', cells: low }, { name: '成分', cells: comp }],
                },
                { type: 'list', name: 'st (右が上)', items: st },
                {
                    type: 'list', name: '見つかった成分', vertical: true,
                    items: order.map((vs, i) => ({ v: (finished ? `成分 ${i}: ` : '') + set(vs), state: 'done', group: color[vs[0]] })),
                },
            ];
        }

        function enter(v) {
            ord[v] = low[v] = now++;
            st.push(v);
            cur = v;
        }

        function dfs(v) {
            for (const { to: u, id } of adj[v]) {
                nowEdge = id;
                cur = v;
                if (ord[u] === null) {
                    edgeState[id] = 'use';
                    enter(u);
                    step(['tree', 'enter'], `辺 ${v} → ${u}: ${u} は未訪問なので進む。ord = low = ${ord[u]} とし、st に積む。`, views());
                    dfs(u);
                    const old = low[v];
                    low[v] = Math.min(old, low[u]);
                    cur = v;
                    nowEdge = id;
                    step(['back'], `${u} の DFS が終わり、${v} に戻る。low[${v}] = min(${old}, low[${u}] = ${low[u]}) = ${low[v]}。`, views());
                } else if (color[u] === null) {
                    const old = low[v];
                    edgeState[id] = 'alt';
                    low[v] = Math.min(old, ord[u]);
                    step(['low'], `辺 ${v} → ${u}: ${u} は st にある。low[${v}] = min(${old}, ord[${u}] = ${ord[u]}) = ${low[v]}。`, views());
                } else {
                    edgeState[id] = 'skip';
                    step([], `辺 ${v} → ${u}: ${u} の成分は確定済みなので、何もしない。`, views());
                }
            }
            nowEdge = -1;
            cur = v;
            if (low[v] !== ord[v]) return;
            const vs = st.splice(st.indexOf(v));
            for (const u of vs) color[u] = found.length;
            found.push(vs);
            step(['pop'], `low[${v}] = ord[${v}] = ${ord[v]} なので、st を ${v} まで取り出す。${set(vs)} が 1 つの成分になる。`, views());
        }

        step([], '全頂点が未訪問。', views());
        for (let s = 0; s < n; s++) {
            if (ord[s] !== null) continue;
            enter(s);
            step(['root', 'enter'], `頂点 ${s} は未訪問なので DFS を始める。ord = low = ${ord[s]} とし、st に積む。`, views());
            dfs(s);
        }
        for (let v = 0; v < n; v++) comp[v] = found.length - 1 - color[v];
        finished = true;
        cur = -1;
        step(['finish'], `成分は行き先の側から見つかるので、番号を逆にするとトポロジカル順になる。成分は ${found.length} 個。`, views());
        return comp;
    },
});
