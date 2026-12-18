// docs/visualizer/dominator-tree/algo.js

Viz.define({
    inputHelp:
        '1 行目に「頂点数 辺数」、続けて有向辺「u v」を 1 行ずつ (0-indexed、自己ループ不可)。始点は 0 で、行きがけ順に番号を付ける。',
    presets: [
        {
            name: '基本の例',
            text: '7 8\n0 1\n1 2\n2 3\n1 4\n4 3\n0 5\n5 2\n3 6',
            pos: [
                [90, 120],
                [180, 120],
                [270, 120],
                [360, 120],
                [210, 240],
                [60, 240],
                [450, 120],
            ],
        },
        {
            name: '到達不能',
            text: '5 5\n0 1\n1 2\n0 2\n2 3\n4 3',
            pos: [
                [90, 120],
                [200, 120],
                [310, 120],
                [420, 120],
                [200, 240],
            ],
        },
        {
            name: 'ループ',
            text: '6 7\n0 1\n1 2\n2 3\n3 1\n2 4\n4 5\n5 2',
            pos: [
                [120, 120],
                [240, 120],
                [360, 120],
                [480, 120],
                [240, 240],
                [360, 240],
            ],
        },
    ],
    random() {
        const n = Viz.rand(7, 9);
        const m = Viz.rand(n + 2, n + 5);
        return Viz.randomGraph({ n, m, loops: false });
    },
    parse(text) {
        return Viz.parseGraph(text, { maxN: 10, maxM: 18, loops: false });
    },
    run({ n, edges }, step) {
        /* adjacency lists */
        const adj = Array.from({ length: n }, () => []);
        const revAdj = Array.from({ length: n }, () => []);
        edges.forEach((e, id) => {
            adj[e.u].push({ to: e.v, id });
            revAdj[e.v].push({ from: e.u, id });
        });

        /* DFS numbering */
        const pre = Array(n).fill(null);
        const parent = Array(n).fill(-1);
        const order = [];
        const edgeState = Array(edges.length).fill('');

        function dfs(v) {
            pre[v] = order.length;
            order.push(v);
            for (const { to: u, id } of adj[v]) {
                if (pre[u] === null) {
                    edgeState[id] = 'use';
                    parent[u] = v;
                    dfs(u);
                }
            }
        }

        dfs(0);

        /* helper for sdom candidate */
        // 辺 v → w が出す候補: pre[v] < pre[w] なら v、そうでなければ v から根への木の道で pre[u] > pre[w] の u すべての sdom(u)
        function candidates(v, w) {
            if (pre[v] < pre[w]) return [v];
            const res = [];
            for (let u = v; u !== -1 && pre[u] > pre[w]; u = parent[u]) res.push(sdom[u]);
            return res;
        }

        /* sdom calculation */
        const sdom = Array(n).fill(null);
        sdom[0] = 0;

        /* idom init */
        const idom = Array(n).fill(null);
        idom[0] = 0;

        /* views state trackers */
        let curW = null;
        let rangeSet = new Set();

        let semiStep = false;
        function views() {
            const st = (v, withRange) => {
                if (pre[v] === null) return 'off';
                let s = idom[v] !== null ? 'done' : '';
                if (withRange && rangeSet.has(v)) s += ' range';
                if (v === curW) s += ' cur';
                return s.trim();
            };
            const graph = {
                type: 'graph',
                name: 'グラフ',
                directed: true,
                nodes: Array.from({ length: n }, (_, v) => ({ sub: pre[v] === null ? '' : `#${pre[v]}`, state: st(v, true) })),
                edges: edges.map((e, i) => ({
                    u: e.u,
                    v: e.v,
                    state: semiStep && e.v === curW && pre[e.u] !== null ? 'now' : edgeState[i],
                })),
            };
            const tree = {
                type: 'tree',
                name: '支配木',
                nodes: Array.from({ length: n }, (_, v) => ({
                    parent: v !== 0 && pre[v] !== null && idom[v] !== null ? idom[v] : -1,
                    label: `${v}`,
                    state: st(v, false),
                })),
            };
            const known = f => Array.from({ length: n }, (_, v) => (pre[v] === null || v === 0 ? null : f(v)));
            const table = {
                type: 'table',
                name: '番号と準支配点',
                head: Array.from({ length: n }, (_, v) => v),
                rows: [
                    { name: '番号', cells: Array.from({ length: n }, (_, v) => pre[v]) },
                    { name: '親', cells: known(v => parent[v]) },
                    { name: 'sdom', cells: known(v => sdom[v]) },
                    { name: 'idom', cells: known(v => idom[v]) },
                ],
            };
            return [graph, tree, table];
        }


        /* DFS result step */
        const visitedOrder = order.map(v => `${v}`);
        const unreachable = [];
        for (let v = 0; v < n; ++v) if (pre[v] === null) unreachable.push(v);
        const dfsMsg =
            `始点 0 から DFS する。訪れた順は ${visitedOrder.join(' → ')}。` +
            (unreachable.length ? `${unreachable.join(', ')} には行けない。` : '');
        step(['dfs'], dfsMsg, views());

        /* semi steps */
        semiStep = true;
        for (let i = order.length - 1; i >= 1; --i) {
            const w = order[i];
            curW = w;
            const candSet = new Set();
            const candList = [];
            for (const { from: v } of revAdj[w]) {
                if (pre[v] === null) continue;
                for (const c of candidates(v, w)) {
                    if (!candSet.has(c)) candList.push(c);
                    candSet.add(c);
                }
            }
            const best = [...candSet].reduce((a, b) => (pre[a] < pre[b] ? a : b));
            sdom[w] = best;
            rangeSet = new Set(candSet);
            const msg =
                `頂点 ${w} (番号 ${pre[w]}): 候補 ${candList.join(
                    ', '
                )} のうち番号が一番小さい ${best} が sdom(${w})。`;
            step(['semi'], msg, views());
        }

        /* idom steps */
        semiStep = false;
        for (let i = 1; i < order.length; ++i) {
            const w = order[i];
            curW = w;
            const s = sdom[w];
            /* build path from w up to but excluding s */
            const path = [];
            let u = w;
            let minNode = w;
            while (u !== s) {
                path.push(u);
                if (pre[sdom[u]] < pre[sdom[minNode]]) minNode = u;
                u = parent[u];
            }
            path.reverse(); // sdom(w) の次 ... w
            rangeSet = new Set(path);
            if (pre[sdom[minNode]] === pre[s]) {
                idom[w] = s;
                const msg =
                    `頂点 ${w}: 木の道 ${path.join(' → ')} で sdom が最小なのは ${minNode}。sdom(${minNode}) = sdom(${w}) なので idom(${w}) = ${s}。`;
                step(['idom', 'same'], msg, views());
            } else {
                idom[w] = idom[minNode];
                const msg =
                    `頂点 ${w}: 木の道 ${path.join(' → ')} で sdom が最小なのは ${minNode}。sdom(${minNode}) は sdom(${w}) より小さいので idom(${w}) = idom(${minNode}) = ${idom[minNode]}。`;
                step(['idom', 'other'], msg, views());
            }
        }

        /* final step */
        const result = idom.map((d, v) => (pre[v] === null ? -1 : d));
        curW = null;
        rangeSet = new Set();
        step(['end'], '支配木ができた。', views());
        return result;
    },
});
