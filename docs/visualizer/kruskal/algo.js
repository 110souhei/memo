Viz.define({
    inputHelp: '1 行目に「頂点数 辺数」、続けて辺「u v コスト」を 1 行ずつ (0-indexed、無向)。',
    presets: [
        {
            name: '基本の例',
            text:
                '7 11\n' +
                '0 1 7\n' +
                '0 3 5\n' +
                '1 2 8\n' +
                '1 3 9\n' +
                '1 4 7\n' +
                '2 4 5\n' +
                '3 4 15\n' +
                '3 5 6\n' +
                '4 5 8\n' +
                '4 6 9\n' +
                '5 6 11',
            pos: [
                [90, 90], [270, 90], [470, 80],
                [180, 230], [440, 230], [310, 370], [580, 360]
            ],
        },
        {
            name: '連結でない',
            text:
                '6 5\n' +
                '0 1 3\n' +
                '1 2 1\n' +
                '0 2 2\n' +
                '3 4 4\n' +
                '4 5 2',
        },
        {
            name: '同じコスト',
            text:
                '5 7\n' +
                '0 1 2\n' +
                '1 2 2\n' +
                '2 3 2\n' +
                '3 4 2\n' +
                '4 0 2\n' +
                '0 2 2\n' +
                '1 3 1',
        },
    ],
    random() {
        const n = Viz.rand(6, 8);
        const m = Viz.rand(n + 2, n + 5);
        return Viz.randomGraph({ n, m, weighted: true, minW: 1, maxW: 20, connected: true, simple: true });
    },
    parse(text) {
        return Viz.parseGraph(text, { maxN: 12, maxM: 30, weighted: true, minW: 1, maxW: 99 });
    },
    run({ n, edges }, step) {
        const m = edges.length;
        const edgesIndex = edges.map((e, i) => ({ ...e, id: i }));
        // stable sort by weight
        edgesIndex.sort((a, b) => (a.w === b.w ? a.id - b.id : a.w - b.w));
        const order = edgesIndex.map(e => e.id);

        const color = Array.from({ length: n }, (_, i) => i); // group id
        const edgeState = Array(m).fill(''); // '', 'use', 'skip'
        let sum = 0;
        let nowEdge = -1; // edge being examined

        // 現在の変数から、毎回同じ並びのビューを作る
        function views() {
            const nodes = [];
            for (let v = 0; v < n; v++) {
                const node = {
                    label: v.toString(),
                    sub: '',
                    state: nowEdge >= 0 && (edges[nowEdge].u === v || edges[nowEdge].v === v) ? 'done cur' : 'done',
                    group: color[v],
                };
                nodes.push(node);
            }
            const graphEdges = edges.map((e, i) => {
                let state = edgeState[i];
                if (nowEdge === i) state += (state ? ' now' : 'now');
                return { u: e.u, v: e.v, label: e.w.toString(), state };
            });
            const edgesU = order.map(id => `${edges[id].u}-${edges[id].v}`);
            const edgesCost = order.map(id => edges[id].w);
            const verdict = order.map(id => {
                if (edgeState[id] === 'use') return '○';
                if (edgeState[id] === 'skip') return '×';
                return null;
            });

            return [
                {
                    type: 'graph',
                    name: 'グラフ',
                    directed: false,
                    nodes,
                    edges: graphEdges,
                },
                {
                    type: 'table',
                    name: '辺 (コスト順)',
                    head: order.map((_, i) => i + 1),
                    rows: [
                        { name: '辺', cells: edgesU },
                        { name: 'コスト', cells: edgesCost },
                        { name: '判定', cells: verdict },
                    ],
                },
                {
                    type: 'list',
                    name: '合計',
                    items: [sum],
                    vertical: false,
                },
            ];
        }

        // 初期状態
        step([], `${n} 頂点、${m} 辺の無向グラフ。`, views());

        // 並べ替えと初期化済み
        step(['sort', 'init'], '辺をコストの小さい順に並べる。各頂点は 1 頂点だけのグループ。', views());

        // 各辺について決定
        for (let i = 0; i < order.length; i++) {
            const eid = order[i];
            nowEdge = eid;
            const e = edges[eid];
            const cu = color[e.u];
            const cv = color[e.v];
            if (cu === cv) {
                edgeState[eid] = 'skip';
                step(['look', 'same'], `辺 ${e.u}-${e.v} (コスト ${e.w}): すでに同じグループなので使わない。`, views());
            } else {
                // merging: smaller into larger
                const small = cu < cv ? cu : cv;
                const big = cu < cv ? cv : cu;
                for (let v = 0; v < n; v++) {
                    if (color[v] === big) color[v] = small;
                }
                edgeState[eid] = 'use';
                sum += e.w;
                step(['look', 'merge'], `辺 ${e.u}-${e.v} (コスト ${e.w}): 別のグループなので採用する。合計は ${sum}。`, views());
            }
            nowEdge = -1; // 次のステップへ
        }

        const comps = new Set(color);
        if (comps.size === 1) {
            step(['end'], `${n - 1} 本を採用したので完成。最小全域木のコストは ${sum}。`, views());
        } else {
            step(['end'], `つながらない頂点があるので、連結成分ごとの全域木になる。合計は ${sum}。`, views());
        }

        return sum;
    },
});
