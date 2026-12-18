/**
 * Directed Minimum Spanning Tree (Chu–Liu/Edmonds)
 * Visualizer: directed-mst
 * Author: Your Name (Adapted from scc/algo.js)
 */

Viz.define({
    // 入力形式の説明
    inputHelp: '1 行目に「頂点数 辺数」、続けて有向辺「u v 重み」を 1 行ずつ (0-indexed、重みは 0〜20)。根は 0。',

    // 予め用意したサンプル
    presets: [
        {
            name: '基本の例',
            text: [
                '5 8',
                '0 1 5',
                '0 2 9',
                '1 2 2',
                '2 3 3',
                '3 1 1',
                '3 4 4',
                '0 4 10',
                '4 2 6',
            ].join('\n'),
        },
        {
            name: '閉路が 2 つ',
            text: [
                '6 9',
                '0 1 8',
                '1 2 1',
                '2 1 2',
                '0 3 7',
                '3 4 1',
                '4 3 1',
                '2 5 3',
                '5 4 2',
                '4 5 9',
            ].join('\n'),
        },
        {
            name: '届かない頂点',
            text: [
                '4 3',
                '0 1 1',
                '1 2 1',
                '3 2 1',
            ].join('\n'),
        },
    ],

    // ランダムなケースを生成
    random() {
        const n = Viz.rand(3, 8);
        const m = Viz.rand(4, 15);
        return Viz.randomGraph({
            n,
            m,
            weighted: true,
            minW: 0,
            maxW: 20,
        });
    },

    // 入力を解析
    parse(text) {
        const { n, edges } = Viz.parseGraph(text, {
            maxN: 8,
            maxM: 16,
            weighted: true,
            minW: 0,
            maxW: 20,
            loops: false,
        });
        edges.forEach((e, id) => (e.id = id));
        return { n, edges };
    },

    // 実行本体
    run({ n, edges }, step) {
        // すべての頂点をそれぞれ独自のスーパーノードに
        let superVertices = Array.from({ length: n }, (_, i) => [i]); // [ [0], [1], ... ]
        let superPos = Array.from({ length: n }, (_, i) => i); // original -> super index
        let rootSuper = 0; // super id of root vertex 0
        let mSuper = n; // number of super vertices
        let res = 0; // accumulated weight
        let stage = 1; // iteration counter

        // 角度情報を保持
        const edgesCopy = edges.map(e => ({
            id: e.id,
            u: e.u,
            v: e.v,
            w: e.w,
            cu: superPos[e.u],
            cv: superPos[e.v],
            cw: e.w,
        }));

        // dummy inEdge for initial view
        let inEdge = Array(edgesCopy.length).fill(-1);

        // 画面表示用 view
        const views = () => {
            const nodes = [];
            for (let v = 0; v < n; v++) {
                const s = superPos[v];
                let state = '';
                let group;
                if (v === 0) state = 'active';
                else if (superVertices[s].length > 1) {
                    state = 'done';
                    group = s % 8;
                }
                nodes.push({
                    sub: '',
                    state,
                    group,
                });
            }

            const viewEdges = edgesCopy.map(e => ({
                u: e.u,
                v: e.v,
                label: e.cu === e.cv ? '' : String(e.cw),
                state: e.cu === e.cv
                    ? 'off'
                    : (inEdge[e.cv] === e.id ? 'use' : ''),
            }));

            return [
                {
                    type: 'graph',
                    name: 'グラフ',
                    directed: true,
                    nodes,
                    edges: viewEdges,
                },
                { type: 'list', name: '答え', items: [res] },
            ];
        };

        // 初期状態を出力

        // ループ実行
        while (true) {
            // 1. 各スーパーノードの最小入辺を探す
            const inW = Array(mSuper).fill(Infinity);
            inEdge = Array(mSuper).fill(-1); // reset for this stage
            for (const e of edgesCopy) {
                if (e.cu !== e.cv && e.cw < inW[e.cv]) {
                    inW[e.cv] = e.cw;
                    inEdge[e.cv] = e.id;
                }
            }
            let sum = 0;
            for (let v = 0; v < mSuper; v++) {
                if (v === rootSuper) continue;
                sum += inW[v];
            }
            // 2. 入辺が無い頂点があるかチェック
            let missingSuper = -1;
            for (let v = 0; v < mSuper; v++) {
                if (v !== rootSuper && inW[v] === Infinity) {
                    missingSuper = v;
                    break;
                }
            }
            if (missingSuper !== -1) {
                const X = Math.min(...superVertices[missingSuper]);
                step(['minin', 'none'], `頂点 ${X} に入る辺がないので、全域有向木はない。`, views());
                step(['end'], `全域有向木はない。`, views());
                return -1;
            }

            res += sum;
            step(['minin'], `段階 ${stage}: 根以外の各頂点に入る最小の辺を選ぶ。重みの和 ${sum} を足して ${res}。`, views());

            // 3. サイクルの検出
            const visited = Array(mSuper).fill(0); // 0:未訪問 1:visiting 2:visited
            const inCycle = Array(mSuper).fill(false);
            const cycles = []; // array of arrays of super ids
            for (let v = 0; v < mSuper; v++) {
                if (v === rootSuper || visited[v]) continue;
                const seq = [];
                let cur = v;
                while (true) {
                    visited[cur] = 1;
                    seq.push(cur);
                    const eId = inEdge[cur];
                    const e = edgesCopy[eId];
                    cur = e.cu;
                    if (cur === rootSuper) break;
                    if (visited[cur] === 1) {
                        // cycle found
                        const idx = seq.indexOf(cur);
                        const cycle = seq.slice(idx);
                        for (const u of cycle) inCycle[u] = true;
                        cycles.push(cycle);
                        break;
                    }
                    if (visited[cur] === 2) break;
                }
                for (const x of seq) visited[x] = 2;
            }

            // 4. サイクルが無ければ終了
            if (cycles.length === 0) {
                step(['done'], `選んだ辺に閉路はない。`, views());
                step(['end'], `最小全域有向木の重みは ${res}。`, views());
                return res;
            }

            // 5. サイクルをまとめ、重みを再計算
            const cycleStrs = cycles.map(cycle => {
                const verts = [];
                for (const sid of cycle) verts.push(...superVertices[sid]);
                const sorted = verts.slice().sort((a, b) => a - b);
                return `{${sorted.join(', ')}}`;
            });
            const cycleMessage = `${cycleStrs.join('、')} を 1 つの頂点にまとめる。閉路に入る辺の重みから、入った先で選んでいた辺の重みを引く。`;
            step(['cycle', 'reweight'], cycleMessage, views());

            // mapping from old super id to new super id
            const newId = Array(mSuper).fill(-1);
            let newSuperIdx = 0;
            // cycles first: all vertices in a cycle share the same new id
            for (const cycle of cycles) {
                for (const sid of cycle) newId[sid] = newSuperIdx;
                newSuperIdx++;
            }
            // remaining vertices get unique ids
            for (let s = 0; s < mSuper; s++) {
                if (newId[s] === -1) newId[s] = newSuperIdx++;
            }

            const newSuperVertices = Array.from({ length: newSuperIdx }, () => []);
            for (let s = 0; s < mSuper; s++) {
                const ns = newId[s];
                for (const v of superVertices[s]) newSuperVertices[ns].push(v);
            }

            // update edges
            for (const e of edgesCopy) {
                if (e.cu !== e.cv) e.cw -= inW[e.cv];
                e.cu = newId[e.cu];
                e.cv = newId[e.cv];
            }

            // update global state
            rootSuper = newId[rootSuper];
            mSuper = newSuperIdx;
            superVertices = newSuperVertices;
            superPos = Array(n);
            for (let s = 0; s < mSuper; s++) {
                for (const v of superVertices[s]) superPos[v] = s;
            }

            stage++;
        }
    },
});
