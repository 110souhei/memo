Viz.define({
    inputHelp: '1 行に「頂点の行き先」を空白で区切って並べる。1 行目の値は 0 以上 n-1 以下にしてください。',
    presets: [
        {
            name: '基本の例',
            text: '1 2 3 4 2 4 5 6 0 9',
            pos: [[90, 215], [220, 340], [220, 90], [390, 90], [590, 80], [500, 210], [390, 350], [600, 350], [400, 200], [600, 200]],
        },
        { name: '1 つの輪', text: '1 2 3 4 0' },
        { name: '自分に戻る', text: '0 0 1 1 2 5' },
    ],
    random() {
        const n = 10;
        const arr = Array.from({ length: n }, () => Viz.rand(0, 9)).join(' ');
        return arr;
    },
    parse(text) {
        const a = Viz.parseArray(text, { min: 1, max: 12, lo: 0, hi: 11 });
        if (a.some(v => v < 0 || v >= a.length)) {
            Viz.fail(`行き先は 0 以上 ${a.length - 1} 以下にしてください`);
        }
        return a;
    },
    run(a, step) {
        const n = a.length;
        const vis = Array(n).fill(0);                 // 0 未訪問, 1 走査中, 2 完了
        const dist = Array(n).fill(null);             // 0 からの距離
        const len = Array(n).fill(null);              // 閉路長
        const cycleId = Array(n).fill(null);          // 何番目の閉路か
        let cid = 0;                                  // 次に割り当てる閉路番号
        const path = [];                               // 現在の道（スタック）
        let nowEdge = -1;                               // 今走っている辺の始点
        let curNode = -1;                               // 現在処理中の頂点
        const edgeState = Array(n).fill('');            // 'done' for cycle edges

        function nodeState(v) {
            let s = '';
            if (vis[v] === 1) s += 'active';
            else if (dist[v] !== null) s += 'done';
            if (v === curNode) s += s ? ' cur' : 'cur';
            return s || null;
        }

        function views() {
            const edges = a.map((to, i) => {
                let st = '';
                if (edgeState[i] === 'done') st = 'done';
                else if (i === nowEdge) st = 'now';
                return { u: i, v: to, state: st };
            });

            const nodes = a.map((_, i) => ({
                sub: dist[i] !== null ? `${dist[i]}` : '',
                state: nodeState(i),
                group: dist[i] !== null ? (cycleId[i] % 8) : undefined,
            }));


            return [
                {
                    type: 'graph',
                    name: 'グラフ (行き先)',
                    directed: true,
                    nodes,
                    edges,
                },
                {
                    type: 'table',
                    name: '結果',
                    head: a.map((_, i) => i),
                    rows: [
                        { name: '距離', cells: dist },
                        { name: '閉路の長さ', cells: len },
                    ],
                },
                {
                    type: 'list',
                    name: '道',
                    items: [...path],
                },
            ];
        }

        step(['init'], '全部の頂点が未訪問。', views());

        for (let s = 0; s < n; s++) {
            if (vis[s] !== 0) continue;

            curNode = s;
            step(['start'], `頂点 ${s} からたどる。`, views());

            let v = s;
            while (true) {
                if (vis[v] === 0) {
                    vis[v] = 1;
                    path.push(v);
                    nowEdge = v;
                    curNode = v;
                    step(['start'], `${v} → ${a[v]} へ進む。`, views());
                    v = a[v];
                    continue;
                }

                if (vis[v] === 1) {
                    const idx = path.indexOf(v);
                    const cycle = path.slice(idx);
                    const clen = cycle.length;
                    cycle.forEach(cv => {
                        dist[cv] = 0;
                        len[cv] = clen;
                        vis[cv] = 2;
                        cycleId[cv] = cid;
                    });
                    cycle.forEach(u => {
                        edgeState[u] = 'done';
                    });
                    nowEdge = -1;
                    curNode = v;
                    step(['cycle'],
                        `${v} は今回の道の上にある。${cycle.join(' → ')} → ${v} が閉路 (長さ ${clen})。`,
                        views());
                    path.splice(idx);
                    cid++;
                    break;
                }

                if (vis[v] === 2) {
                    nowEdge = -1;
                    curNode = v;
                    step(['known'], `${v} は調べ終えている。止まる。`, views());
                    break;
                }
            }

            while (path.length > 0) {
                const cur = path.pop();
                const nxt = a[cur];
                dist[cur] = dist[nxt] + 1;
                len[cur] = len[nxt];
                vis[cur] = 2;
                cycleId[cur] = cycleId[nxt];
                nowEdge = -1;
                curNode = cur;
                step(['back'],
                    `頂点 ${cur}: 閉路までの距離は ${dist[cur]}。`,
                    views());
            }
        }

        step(['end'], `閉路は ${cid} 個。`, views());
        return { dist, len };
    },
});
