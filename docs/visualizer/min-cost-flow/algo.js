// docs/visualizer/min-cost-flow/algo.js
Viz.define({
    inputHelp: '1 行目に「頂点数 辺数 流す量」、続けて辺「u v 容量 費用」を 1 行ずつ (0-indexed、有向)。頂点の番号は 0 以上 ${N - 1} 以下にしてください。容量は 1〜20、費用は 0〜20 にしてください。s = 0, t = N - 1',
    presets: [
        {
            name: '基本の例',
            text: '4 5 5\n0 1 4 2\n0 2 2 2\n1 2 2 1\n1 3 3 3\n2 3 5 1',
        },
        {
            name: '押し戻しが起きる',
            text: '4 5 2\n0 1 1 1\n0 2 1 5\n1 2 1 1\n1 3 1 5\n2 3 1 1',
        },
        {
            name: '流しきれない',
            text: '3 2 10\n0 1 4 1\n1 2 3 2',
        },
    ],
    random() {
        const N = 4;
        const M = 5;
        const F = Viz.rand(1, 4);
        const used = new Set();
        const edges = [];
        while (edges.length < M) {
            const u = Viz.rand(0, N - 1);
            const v = Viz.rand(0, N - 1);
            if (u === v) continue;
            const key = u * 10 + v;
            if (used.has(key)) continue;
            used.add(key);
            const cap = Viz.rand(1, 3);
            const cost = Viz.rand(0, 9);
            edges.push({ u, v, cap, cost });
        }
        const lines = [`${N} ${M} ${F}`].concat(
            edges.map(e => `${e.u} ${e.v} ${e.cap} ${e.cost}`)
        );
        return lines.join('\n');
    },
    parse(text) {
        const lines = text.trim().split(/\r?\n/).filter(l => l.trim() !== '');
        if (lines.length < 1) Viz.fail('入力が不足しています。');
        const [N, M, F] = lines[0].trim().split(/\s+/).map(Number);
        if (!Number.isInteger(N) || !Number.isInteger(M) || !Number.isInteger(F))
            Viz.fail('最初の行は「頂点数 辺数 流す量」の整数である必要があります。');
        if (N < 2 || N > 8) Viz.fail(`頂点数は 2〜8 の範囲である必要があります。`);
        if (M < 1 || M > 14) Viz.fail(`辺数は 1〜14 の範囲である必要があります。`);
        if (F < 1 || F > 30) Viz.fail(`流す量は 1〜30 の範囲である必要があります。`);
        if (lines.length !== M + 1) Viz.fail(`辺の数と行数が一致しません。`);
        const edges = [];
        for (let i = 1; i <= M; i++) {
            const parts = lines[i].trim().split(/\s+/).map(Number);
            if (parts.length !== 4)
                Viz.fail(`辺 ${i} は「u v 容量 費用」の形で記述してください。`);
            const [u, v, cap, cost] = parts;
            if (!Number.isInteger(u) || !Number.isInteger(v) || !Number.isInteger(cap) || !Number.isInteger(cost))
                Viz.fail(`辺 ${i} は整数である必要があります。`);
            if (u < 0 || u >= N || v < 0 || v >= N) Viz.fail(`辺 ${i} の頂点は 0 以上 ${N - 1} 以下にしてください。`);
            if (u === v) Viz.fail(`辺 ${i} は自己ループを許可していません。`);
            if (cap < 1 || cap > 20) Viz.fail(`辺 ${i} の容量は 1〜20 の範囲である必要があります。`);
            if (cost < 0 || cost > 20) Viz.fail(`辺 ${i} の費用は 0〜20 の範囲である必要があります。`);
            edges.push({ u, v, cap, cost });
        }
        return { n: N, F, edges };
    },
    run({ n, F, edges }, step) {
        const s = 0;
        const t = n - 1;
        const m = edges.length;
        for (const e of edges) e.flow = 0;
        let flow = 0;
        let totalCost = 0;
        let pathEdges = [];
        let pathVerts = [];
        let lastDist = null;
        let pathEdgeFlag = {};

        function views() {
            const graph = {
                type: 'graph',
                name: 'グラフ (流量/容量, 費用)',
                directed: true,
                nodes: Array.from({ length: n }, (_, i) => ({
                    sub: lastDist && lastDist[i] !== Infinity ? String(lastDist[i]) : null,
                    state: (i === s || i === t ? 'done' : '') + (pathVerts.includes(i) ? ' active' : ''),
                })),
                edges: edges.map((e, i) => {
                    const rev = pathEdgeFlag[i];
                    let state = '';
                    if (rev !== undefined) {
                        state = rev ? 'alt' : 'now';
                    } else if (e.flow > 0) {
                        state = 'use';
                    }
                    return {
                        u: e.u,
                        v: e.v,
                        label: `${e.flow}/${e.cap}, ${e.cost}`,
                        state,
                    };
                }),
            };

            const pathList = {
                type: 'list',
                name: '増加路',
                items: pathVerts,
            };

            const fcList = {
                type: 'list',
                name: '流量と費用',
                items: [`流量 ${flow}`, `費用 ${totalCost}`],
            };

            return [graph, pathList, fcList];
        }

        step(['init'], `始点 0 から終点 ${t} へ ${F} 流す。費用が最小の道を探しては流す。`, views());

        function bellmanFord() {
            const INF = Infinity;
            const dist = Array(n).fill(INF);
            const prevNode = Array(n).fill(-1);
            const prevEdge = Array(n).fill(-1);
            const prevRev = Array(n).fill(false);
            dist[s] = 0;
            let changed = true;
            for (let iter = 0; iter < n - 1 && changed; iter++) {
                changed = false;
                for (let i = 0; i < m; i++) {
                    const e = edges[i];
                    // forward arc
                    if (e.flow < e.cap) {
                        const u = e.u;
                        const v = e.v;
                        const c = e.cost;
                        if (dist[u] !== INF && dist[u] + c < dist[v]) {
                            dist[v] = dist[u] + c;
                            prevNode[v] = u;
                            prevEdge[v] = i;
                            prevRev[v] = false;
                            changed = true;
                        }
                    }
                    // backward arc
                    if (e.flow > 0) {
                        const u = e.v;
                        const v = e.u;
                        const c = -e.cost;
                        if (dist[u] !== INF && dist[u] + c < dist[v]) {
                            dist[v] = dist[u] + c;
                            prevNode[v] = u;
                            prevEdge[v] = i;
                            prevRev[v] = true;
                            changed = true;
                        }
                    }
                }
            }
            return { dist, prevNode, prevEdge, prevRev };
        }

        while (flow < F) {
            const { dist, prevNode, prevEdge, prevRev } = bellmanFord();
            lastDist = dist;
            if (dist[t] === Infinity) {
                pathVerts = [];
                pathEdgeFlag = {};
                step(['path', 'none'], `残余グラフに 0 から ${t} への道がない。流せるのは ${flow} まで。`, views());
                break;
            }

            pathEdges = [];
            pathVerts = [];
            let cur = t;
            while (cur !== s) {
                const idx = prevEdge[cur];
                const rev = prevRev[cur];
                pathEdges.push({ idx, rev });
                pathVerts.push(cur);
                cur = prevNode[cur];
            }
            pathVerts.push(s);
            pathVerts.reverse();
            pathEdges.reverse();

            let d = F - flow;
            for (const { idx, rev } of pathEdges) {
                const e = edges[idx];
                const residual = rev ? e.flow : e.cap - e.flow;
                if (d > residual) d = residual;
            }

            const pathCostPerUnit = dist[t];
            const costAdded = d * pathCostPerUnit;
            for (const { idx, rev } of pathEdges) {
                const e = edges[idx];
                if (rev) e.flow -= d;
                else e.flow += d;
            }
            flow += d;
            totalCost += costAdded;

            pathEdgeFlag = {};
            for (const { idx, rev } of pathEdges) pathEdgeFlag[idx] = rev;

            const backwardEdges = pathEdges.filter(pe => pe.rev).map(pe => edges[pe.idx]);

            let msg = `費用 ${pathCostPerUnit} の道 ${pathVerts.join(' → ')} に ${d} 流す。流量は ${flow}、費用は ${totalCost}。`;
            for (const e of backwardEdges) {
                msg += `辺 ${e.u} → ${e.v} は逆向きに通り、${d} だけ押し戻す。`;
            }

            step(['path', 'push'], msg, views());
        }

        pathVerts = [];
        pathEdgeFlag = {};
        step(['end'], `流量 ${flow}、費用の合計 ${totalCost}。`, views());
        return { flow, cost: totalCost };
    },
});
