Viz.define({
    inputHelp: '1 行目に「頂点数 辺数 ターミナルの数」、2 行目にターミナルを ${K} 個書いてください (同じものは 1 回)、辺は「u v 重み」の形で ${M} 行書いてください。',
    presets: [
        {
            name: '基本の例',
            text: '6 8 3\n0 3 5\n0 1 3\n1 2 2\n2 3 4\n1 4 1\n4 5 2\n2 5 3\n4 3 6\n0 5 9',
            pos: [[80, 120], [220, 120], [320, 110], [480, 250], [380, 310], [200, 270]],
        },
        {
            name: '星形',
            text: '5 7 4\n1 2 3 4\n0 1 1\n0 2 1\n0 3 1\n0 4 1\n1 2 3\n2 3 3\n3 4 3',
            pos: [[170, 120], [350, 120], [500, 310], [170, 290], [380, 290]],
        },
        {
            name: 'つながらない',
            text: '4 2 2\n0 3\n0 1 2\n2 3 1',
            pos: [[200, 110], [350, 110], [200, 240], [350, 240]],
        },
    ],
    random() {
        const n = Viz.rand(2, 8);
        const k = Viz.rand(1, Math.min(4, n));
        const terminals = [];
        const arr = Array.from({ length: n }, (_, i) => i);
        Viz.shuffle(arr);
        for (let i = 0; i < k; i++) terminals.push(arr[i]);
        const maxEdges = Math.min(14, (n * (n - 1)) / 2);
        const m = Viz.rand(1, maxEdges);
        const graphText = Viz.randomGraph({ n, m, weighted: true, minW: 1, maxW: 9 });
        const graphLines = graphText.trim().split('\n').slice(1);
        return `${n} ${m} ${k}\n${terminals.join(' ')}\n${graphLines.join('\n')}`;
    },
    parse(text) {
        const lines = text.trim().split('\n').filter((l) => l.trim().length > 0);
        if (lines.length < 2) {
            Viz.fail('1 行目に「頂点数 辺数 ターミナルの数」を書いてください');
        }
        const parts = lines[0].trim().split(/\s+/).map(Number);
        if (parts.length !== 3) Viz.fail('1 行目に「頂点数 辺数 ターミナルの数」を書いてください');
        const [N, M, K] = parts;
        if (N < 2 || N > 8 || M < 1 || M > 14 || K < 1 || K > 4 || K > N) {
            Viz.fail('頂点は 2〜8 個、辺は 1〜14 本、ターミナルは 1〜4 個にしてください');
        }
        if (lines.length < 2 + M) {
            Viz.fail(`辺は「u v 重み」の形で ${M} 行書いてください`);
        }
        const terminals = lines[1].trim().split(/\s+/).map(Number);
        if (terminals.length !== K) {
            Viz.fail(`2 行目にターミナルを ${K} 個書いてください (同じものは 1 回)`);
        }
        const terminalSet = new Set();
        terminals.forEach((t, i) => {
            if (t < 0 || t >= N) {
                Viz.fail(`頂点の番号は 0 以上 ${N - 1} 以下にしてください`);
            }
            if (terminalSet.has(t)) {
                Viz.fail(`2 行目にターミナルを ${K} 個書いてください (同じものは 1 回)`);
            }
            terminalSet.add(t);
        });
        const edges = [];
        for (let i = 0; i < M; i++) {
            const eParts = lines[2 + i].trim().split(/\s+/).map(Number);
            if (eParts.length !== 3) Viz.fail(`辺は「u v 重み」の形で ${M} 行書いてください`);
            const [u, v, w] = eParts;
            if (u < 0 || u >= N || v < 0 || v >= N || u === v) {
                Viz.fail(`辺は「u v 重み」の形で ${M} 行書いてください`);
            }
            if (w < 1 || w > 9) {
                Viz.fail('重みは 1〜9 にしてください');
            }
            edges.push({ u, v, w });
        }
        return { n: N, terminals, edges };
    },
    run({ n, terminals, edges }, step) {
        const k = terminals.length;
        const fullMask = (1 << k) - 1;
        const adj = Array.from({ length: n }, () => []);
        edges.forEach((e) => {
            adj[e.u].push({ to: e.v, w: e.w });
            adj[e.v].push({ to: e.u, w: e.w });
        });

        const dp = Array(fullMask + 1).fill(null).map(() => null);
        dp[0] = Array(n).fill(Infinity);

        const terminalBit = Array(n).fill(-1);
        terminals.forEach((v, idx) => (terminalBit[v] = idx));

        const masks = [];
        for (let msk = 1; msk <= fullMask; msk++) masks.push(msk);
        masks.sort((a, b) => {
            const ca = (a.toString(2).match(/1/g) || []).length;
            const cb = (b.toString(2).match(/1/g) || []).length;
            if (ca !== cb) return ca - cb;
            return a - b;
        });

        function maskToString(msk) {
            const list = [];
            for (let i = 0; i < k; i++) if (msk >> i & 1) list.push(terminals[i]);
            return `{${list.join(', ')}}`;
        }

        function popcount(msk) {
            return (msk.toString(2).match(/1/g) || []).length;
        }

        function runDijkstra(msk) {
            const dist = dp[msk];
            const pq = [];
            for (let v = 0; v < n; v++) {
                if (dist[v] < Infinity) pq.push([dist[v], v]);
            }
            while (pq.length) {
                pq.sort((a, b) => a[0] - b[0]);
                const [d, u] = pq.shift();
                if (d !== dist[u]) continue;
                for (const { to: v, w } of adj[u]) {
                    const nd = d + w;
                    if (nd < dist[v]) {
                        dist[v] = nd;
                        pq.push([nd, v]);
                    }
                }
            }
        }

        let curMask = 0;
        let shownAnswer = null;
        function views() {
            const graphNodes = Array.from({ length: n }, (_, v) => {
                const val =
                    dp[curMask] && dp[curMask][v] !== Infinity
                        ? dp[curMask][v].toString()
                        : '∞';
                const tbit = terminalBit[v];
                let state = '';
                if (tbit !== -1) state += 'done';
                if (curMask && ((curMask >> tbit) & 1)) state += ' cur';
                return {
                    label: `${v}`,
                    sub: val,
                    state,
                };
            });
            const graphEdges = edges.map((e) => ({
                u: e.u,
                v: e.v,
                label: `${e.w}`,
                state: '',
            }));
            const graph = {
                type: 'graph',
                name: 'グラフ',
                directed: false,
                nodes: graphNodes,
                edges: graphEdges,
            };

            const head = Array.from({ length: n }, (_, i) => i);
            const rows = masks.map((msk) => {
                const cells = Array.from({ length: n }, (_, v) => {
                    const val =
                        (dp[msk] && dp[msk][v] !== Infinity)
                            ? dp[msk][v]
                            : Infinity;
                    if (!dp[msk]) return null;
                    if (msk === curMask) return { v: isFinite(val) ? val : '∞', state: 'active' };
                    if (!isFinite(val)) return '∞';
                    return val;
                });
                return { name: maskToString(msk), cells };
            });

            const table = {
                type: 'table',
                name: 'dp[S][v]',
                head,
                rows,
            };

            return [graph, table, { type: 'list', name: '答え', items: [shownAnswer] }];
        }


        for (const mask of masks) {
            curMask = mask;
            const bits = popcount(mask);
            if (bits === 1) {
                const idx = Math.log2(mask);
                const term = terminals[idx];
                if (!dp[mask]) dp[mask] = Array(n).fill(Infinity);
                dp[mask][term] = 0;
                runDijkstra(mask);
                step(['init', 'dijkstra'], `S = {${term}}: dp[S][${term}] = 0 から Dijkstra 法で広げる。`, views());
            } else {
                const newDist = Array(n).fill(Infinity);
                for (let sub = (mask - 1) & mask; sub; sub = (sub - 1) & mask) {
                    const other = mask ^ sub;
                    for (let v = 0; v < n; v++) {
                        const val =
                            (dp[sub] && dp[sub][v] !== Infinity
                                ? dp[sub][v]
                                : Infinity) +
                            (dp[other] && dp[other][v] !== Infinity
                                ? dp[other][v]
                                : Infinity);
                        if (val < newDist[v]) newDist[v] = val;
                    }
                }
                if (!dp[mask]) dp[mask] = Array(n).fill(Infinity);
                for (let v = 0; v < n; v++) dp[mask][v] = newDist[v];
                let minV = 0;
                let minVal = dp[mask][0];
                for (let v = 1; v < n; v++) {
                    const val = dp[mask][v];
                    if (val < minVal) {
                        minVal = val;
                        minV = v;
                    }
                }
                step(
                    ['merge'],
                    `S = ${maskToString(mask)}: S を 2 つに分けて合わせる。${minVal === Infinity ? 'どの頂点でも合わせられない。' : `いま一番小さいのは頂点 ${minV} の ${minVal}。`}`,
                    views()
                );
                runDijkstra(mask);
                step(
                    ['dijkstra'],
                    `S = ${maskToString(mask)}: 辺をたどって広げる (Dijkstra 法)。`,
                    views()
                );
            }
        }

        curMask = fullMask;
        const resDp = dp[fullMask];
        let answer = Infinity;
        let answerV = -1;
        for (let v = 0; v < n; v++) {
            if (resDp[v] < answer) {
                answer = resDp[v];
                answerV = v;
            }
        }
        if (!isFinite(answer)) {
            shownAnswer = -1;
            step(['end'], 'ターミナルを全部つなぐことはできない。', views());
            return -1;
        } else {
            shownAnswer = answer;
            step(['end'], `ターミナル全部の行の最小値は ${answer} (頂点 ${answerV})。`, views());
            return answer;
        }
    },
});
