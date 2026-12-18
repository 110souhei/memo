Viz.define({
    inputHelp: '1 行目に「頂点数 辺数」、続けて辺「u v 容量」を 1 行ずつ (0-indexed、有向、8 頂点まで)。始点は 0、終点は最後の頂点。',
    presets: [
        {
            name: '基本の例',
            text: '6 9\n0 1 10\n0 2 8\n1 2 3\n1 3 5\n2 4 9\n4 3 4\n3 5 10\n4 5 6\n1 4 2',
            pos: [[80, 220], [250, 90], [250, 350], [470, 90], [470, 350], [640, 220]],
        },
        {
            name: '押し戻しが起きる',
            text: '6 7\n0 1 1\n0 2 1\n1 3 1\n1 4 1\n2 3 1\n3 5 1\n4 5 1',
            pos: [[80, 220], [250, 90], [250, 350], [470, 350], [470, 90], [640, 220]],
        },
        {
            name: '届かない',
            text: '4 3\n0 1 5\n2 3 4\n1 0 2',
        },
    ],
    random() {
        const n = 6;
        const m = 9;
        return Viz.randomGraph({ n, m, weighted: true, minW: 1, maxW: 10, loops: false });
    },
    parse(text) {
        return Viz.parseGraph(text, { maxN: 8, maxM: 16, weighted: true, minW: 1, maxW: 50, loops: false });
    },
    run({ n, edges }, step) {
        if (n < 2) Viz.fail('頂点は 2 個以上にしてください');
        const s = 0, t = n - 1;
        const flow = Array(edges.length).fill(0);

        const adj = Array.from({ length: n }, () => []);
        edges.forEach((e, id) => {
            adj[e.u].push({ to: e.v, id, rev: true });  // forward
            adj[e.v].push({ to: e.u, id, rev: false }); // backward
        });

        let total = 0;
        const activeNodes = [];
        const activeEdges = new Set();
        let reachable = Array(n).fill(false);

        function reachableFromS() {
            reachable.fill(false);
            reachable[s] = true;
            const q = [s];
            for (let qi = 0; qi < q.length; qi++) {
                const v = q[qi];
                for (const { to: u, id, rev } of adj[v]) {
                    const e = edges[id];
                    const f = flow[id];
                    const residual = rev ? (e.w - f) : f;
                    if (residual > 0 && !reachable[u]) {
                        reachable[u] = true;
                        q.push(u);
                    }
                }
            }
        }

        function views(isFinal) {
            const nodes = Array.from({ length: n }, (_, v) => ({
                sub: '',
                state: isFinal && reachable[v] ? 'done' : (activeNodes.includes(v) ? 'active' : ''),
            }));
            const edgeList = edges.map((e, i) => {
                let st = '';
                if (isFinal) {
                    if (reachable[e.u] && !reachable[e.v]) st = 'done';
                    else if (flow[i] > 0) st = 'use';
                } else {
                    if (flow[i] > 0) st = 'use';
                }
                if (activeEdges.has(i)) {
                    st = (st ? st + ' ' : '') + 'now';
                }
                return {
                    u: e.u,
                    v: e.v,
                    label: `${flow[i]}/${e.w}`,
                    state: st.trim(),
                };
            });
            return [
                { type: 'graph', name: 'グラフ (流量/容量)', directed: true, nodes, edges: edgeList },
                { type: 'list', name: '増加路', items: activeNodes },
                { type: 'list', name: '流量の合計', items: [total] },
            ];
        }

        step(['init'], `始点は 0、終点は ${t}。どの辺もまだ流れていない。`, views(false));

        while (true) {
            const parent = Array(n).fill(null);
            const q = [s];
            parent[s] = { id: -1, rev: true };
            let found = false;

            for (let qi = 0; qi < q.length && !found; qi++) {
                const v = q[qi];
                for (const { to: u, id, rev } of adj[v]) {
                    const e = edges[id];
                    const f = flow[id];
                    const residual = rev ? (e.w - f) : f;
                    if (residual > 0 && parent[u] === null) {
                        parent[u] = { id, rev };
                        if (u === t) { found = true; break; }
                        q.push(u);
                    }
                }
            }

            if (!found) {
                const msgNone = `0 から ${t} への道はもうない。最大流は ${total}。`;
                step(['bfs', 'none'], msgNone, views(false));

                reachableFromS();
                const caps = [];
                let cutCap = 0;
                const reachableList = [];
                for (let v = 0; v < n; v++) if (reachable[v]) reachableList.push(v);
                for (let i = 0; i < edges.length; i++) {
                    const e = edges[i];
                    if (reachable[e.u] && !reachable[e.v]) {
                        caps.push(e.w);
                        cutCap += e.w;
                    }
                }
                const cutMsg =
                    caps.length === 0
                        ? `0 から届く頂点は ${reachableList.join(' ')}。切る辺はなく、最小カットの容量は 0。`
                        : `0 から届く頂点は ${reachableList.join(' ')}。最小カットの容量は ${caps.join(' + ')} = ${total}。`;
                step(['cut'], cutMsg, views(true));
                break;
            }

            const pathNodes = [];
            const pathInfo = [];
            let cur = t;
            while (cur !== s) {
                pathNodes.push(cur);
                const p = parent[cur];
                pathInfo.push({ id: p.id, rev: p.rev });
                cur = p.rev ? edges[p.id].u : edges[p.id].v;
            }
            pathNodes.push(s);
            pathNodes.reverse();
            pathInfo.reverse();

            let f = Infinity;
            for (const { id, rev } of pathInfo) {
                const e = edges[id];
                const residual = rev ? (e.w - flow[id]) : flow[id];
                if (residual < f) f = residual;
            }

            const backEdges = [];
            for (const { id, rev } of pathInfo) {
                if (rev) flow[id] += f;
                else {
                    flow[id] -= f;
                    backEdges.push(id);
                }
            }
            total += f;

            activeNodes.length = 0;
            activeNodes.push(...pathNodes);
            activeEdges.clear();
            for (const { id } of pathInfo) activeEdges.add(id);

            let msg = `道 ${pathNodes.join(' → ')} に ${f} だけ流す。合計は ${total}。`;
            for (const id of backEdges) {
                const e = edges[id];
                msg += `辺 ${e.u} → ${e.v} は逆向きに通り、${f} だけ押し戻す。`;
            }
            step(['bfs', 'push'], msg, views(false));

            activeNodes.length = 0;
            activeEdges.clear();
        }

        return total;
    },
});
