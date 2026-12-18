/*********************************************
 *  Block-Cut 木 (二重頂点連結成分) のアルゴリズム
 *********************************************/

Viz.define({
    /*--------------  入力 -------------------------------- */
    inputHelp: '1 行目に「頂点数 辺数」、続けて辺「u v」を 1 行ずつ (0-indexed、重複辺は不可)。',
    /*--------------  予備設定 -------------------------------- */
    presets: [
        {
            name: '基本の例',
            text: '7 8\n0 1\n1 2\n2 0\n1 3\n3 4\n4 5\n5 3\n4 6',
            pos: [[90, 215], [220, 340], [220, 90], [390, 90], [590, 80], [500, 210], [390, 350]],
        },
        { name: '一本道', text: '4 3\n0 1\n1 2\n2 3' },
        {
            name: '関節点がない',
            text: '5 6\n0 1\n1 2\n2 3\n3 4\n4 0\n1 3',
        },
    ],
    random() {
        const n = Viz.rand(6, 9);
        return Viz.randomGraph({ n, m: Viz.rand(n, n * 2), weighted: false, loops: false, simple: true });
    },
    /*--------------  解析 -------------------------------- */
    parse(text) {
        return Viz.parseGraph(text, { maxN: 12, maxM: 20, weighted: false, loops: false, simple: true });
    },
    /*--------------  アルゴリズム --------------------------- */
    run({ n, edges }, step) {
        /* --- 初期化 --- */
        const adj = Array.from({ length: n }, () => []);
        edges.forEach((e, id) => {
            adj[e.u].push({ to: e.v, id });
            adj[e.v].push({ to: e.u, id }); // 無向
        });

        const ord = Array(n).fill(null), low = Array(n).fill(null);
        const st = [], blocks = [];            // blocks: array of sorted vertex arrays
        const nodeBlock = Array(n).fill(null); // vertex -> block index when finished
        const edgeState = Array(edges.length).fill(''); // per input edge
        let nowEdge = -1, cur = -1, finish = false;
        let now = 0; // next ord

        /*--- ビュー作成 ---*/
        function views() {
            return [
                {
                    type: 'graph', name: 'グラフ', directed: false,
                    nodes: ord.map((o, v) => ({
                        sub: o === null ? '' : `${o},${low[v]}`,
                        state: (nodeBlock[v] !== null ? 'done' : (o !== null ? 'active' : '')) + (v === cur ? ' cur' : ''),
                        group: (nodeBlock[v] ?? 0) % 8,
                    })),
                    edges: edges.map((e, i) => ({
                        u: e.u, v: e.v,
                        state: edgeState[i] + (i === nowEdge ? ' now' : ''),
                    })),
                },
                { type: 'list', name: 'スタック', items: [...st] },
                {
                    type: 'list', name: 'ブロック', items:
                        blocks.map((blk, i) => ({ v: blk.join(' '), state: 'done', group: i % 8 })),
                },
            ];
        }

        /*--- ステップ送信 ---*/
        function stepNow(msg, at = []) {
            step(at, msg, views());
        }

        /*--- 深さ優先探索 ---*/
        function visit(v, parentEdge) {
            cur = v;
            ord[v] = low[v] = now++;
            st.push(v);
            stepNow(`頂点 ${v} を訪れる。ord = low = ${ord[v]}。スタックに積む。`, ['visit']);
            for (const { to: u, id } of adj[v]) {
                if (id === parentEdge) continue;
                nowEdge = id;
                if (ord[u] === null) {
                    edgeState[id] = 'use';
                    visit(u, id);
                    cur = v;
                    nowEdge = id;
                    const old = low[v];
                    low[v] = Math.min(low[v], low[u]);
                    if (low[u] >= ord[v]) {
                        const popped = [];
                        let w;
                        do {
                            w = st.pop();
                            popped.push(w);
                        } while (w !== u);
                        const block = [...popped, v].sort((a, b) => a - b);
                        for (const x of block) nodeBlock[x] = blocks.length;
                        blocks.push(block);
                        stepNow(`${u} から戻る。low[${u}] = ${low[u]} ≥ ord[${v}] = ${ord[v]} なので、${popped.join(', ')} と ${v} で 1 つのブロック。`, ['child', 'block']);
                    } else {
                        stepNow(`${u} から戻る。low[${v}] = min(${old}, ${low[u]}) = ${low[v]}。`, ['child']);
                    }
                } else {
                    const old = low[v];
                    low[v] = Math.min(old, ord[u]);
                    stepNow(`辺 ${v} - ${u}: ${u} は訪問済み。low[${v}] = min(${old}, ${ord[u]}) = ${low[v]}。`, ['back']);
                }
            }
            nowEdge = -1;
        }

        /*--- DFS開始 (ルート) ---*/
        stepNow('全頂点が未訪問。', ['init']);
        for (let s = 0; s < n; s++) {
            if (ord[s] !== null) continue;
            visit(s, -1);
            st.pop();
            if (adj[s].length === 0) {
                nodeBlock[s] = blocks.length;
                blocks.push([s]);
                cur = s;
                stepNow(`頂点 ${s} には辺がないので、それだけで 1 つのブロック。`, ['visit']);
            }
        }
        finish = true;
        cur = -1;

        /*--- 関節点判定 ---*/
        const art = [];
        for (let i = 0; i < blocks.length; i++) {
            const blk = blocks[i];
            for (const v of blk) {
                let cnt = 0;
                for (let j = 0; j < blocks.length; j++) if (blocks[j].includes(v)) cnt++;
                if (cnt >= 2 && !art.includes(v)) art.push(v);
            }
        }
        art.sort((x, y) => x - y);
        const artStr = art.length ? art.join(', ') : 'ない';
        stepNow(`ブロックは ${blocks.length} 個。関節点は ${artStr}。`, ['tree']);

        /*--- 結果 : ブロックを辞書順で並べる ---*/
        const sorted = [...blocks];
        sorted.sort((a, b) => {
            for (let i = 0; i < Math.min(a.length, b.length); i++) {
                if (a[i] !== b[i]) return a[i] - b[i];
            }
            return a.length - b.length;
        });
        return sorted;
    },
});
