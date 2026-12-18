Viz.define({
    inputHelp: '1 行目に変数の個数 N (1〜5)。2 行目から「zero i a」(x_i = 0 なら a)、「one i a」(x_i = 1 なら a)、「pair u v c」(x_u = 0 かつ x_v = 1 なら c) を 1 行ずつ (費用は 0〜9)。',
    presets: [
        {
            name: '基本の例',
            text: `3\nzero 0 5\none 0 2\nzero 1 1\none 1 4\none 2 3\nzero 2 6\npair 0 1 2\npair 2 1 3`,
        },
        {
            name: '一列に並べる',
            text: `4\none 0 9\nzero 3 9\npair 0 1 3\npair 1 2 1\npair 2 3 4\nzero 1 2\none 2 2`,
        },
        {
            name: '全部よけられる',
            text: `2\nzero 0 1\none 1 1`,
        },
    ],
    random() {
        const n = Viz.rand(1, 5);
        const q = Viz.rand(1, 10);
        const lines = [];
        for (let i = 0; i < q; i++) {
            let kind = Viz.rand(0, 2);
            // If only one variable, skip pair because it would loop forever
            if (kind === 2 && n <= 1) kind = Viz.rand(0, 1);
            const i0 = Viz.rand(0, n - 1);
            if (kind === 0) {
                lines.push(`zero ${i0} ${Viz.rand(0, 9)}`);
            } else if (kind === 1) {
                lines.push(`one ${i0} ${Viz.rand(0, 9)}`);
            } else {
                let u, v;
                do {
                    u = Viz.rand(0, n - 1);
                    v = Viz.rand(0, n - 1);
                } while (u === v);
                lines.push(`pair ${u} ${v} ${Viz.rand(0, 9)}`);
            }
        }
        return `${n}\n${lines.join('\n')}`;
    },
    parse(text) {
        const res = Viz.parseQueries(text, {
            forms: ['zero i a', 'one i a', 'pair u v c'],
            array: { min: 1, max: 1, lo: 1, hi: 5 },
            maxQ: 10,
        });
        return { n: res.a[0], queries: res.queries };
    },
    run({ n, queries }, step) {
        /* build graph */
        const s = n; const t = n + 1;
        const edges = [];  // {u,v,cap,flow}
        const edgeState = []; // base state '' | 'use' | 'done'
        const adjOut = Array(n + 2).fill(null).map(() => []);
        queries.forEach(q => {
            if (q.kind === 'zero') {
                const [i, a] = q.args;
                edges.push({ u: i, v: t, cap: a, flow: 0 });
                edgeState.push('');
                adjOut[i].push(edges.length - 1);
            } else if (q.kind === 'one') {
                const [i, a] = q.args;
                edges.push({ u: s, v: i, cap: a, flow: 0 });
                edgeState.push('');
                adjOut[s].push(edges.length - 1);
            } else if (q.kind === 'pair') {
                const [u, v, c] = q.args;
                edges.push({ u: u, v: v, cap: c, flow: 0 });
                edgeState.push('');
                adjOut[u].push(edges.length - 1);
            }
        });
        const k = edges.length;
        let reachable = Array(n + 2).fill(false);
        let totalFlow = 0;
        const nowEdges = []; // edges used in current augmentation
        const assignments = []; // after cut

        function labels(v) {
            if (v === s) return 's';
            if (v === t) return 't';
            return `x${v}`;
        }

        function buildPos(v) {
            if (v === s) return [70, 220];
            if (v === t) return [650, 220];
            if (n === 1) return [360, 220];
            const y = 60 + (v) * 320 / (n - 1);
            return [360, y];
        }

        function views() {
            const graph = {
                type: 'graph',
                name: 'ネットワーク',
                directed: true,
                nodes: Array(n + 2).fill(null).map((_, v) => ({
                    label: labels(v),
                    sub: '',
                    pos: buildPos(v),
                    state: reachable[v] && v < n ? 'active' : '',
                    group: 0,
                })),
                edges: edges.map((e, i) => ({
                    u: e.u,
                    v: e.v,
                    label: `${e.flow}/${e.cap}`,
                    state: edgeState[i] + (nowEdges.includes(i) ? ' now' : ''),
                    group: 0,
                })),
            };
            const flowList = {
                type: 'list',
                name: '流した量',
                vertical: true,
                items: [totalFlow],
            };
            const assignList = {
                type: 'list',
                name: '割り当て',
                vertical: true,
                items: assignments.slice(),
            };
            return [graph, flowList, assignList];
        }

        step(['build'], `費用の項 ${k} 個を辺にする。`, views());

        /* Edmonds–Karp */
        while (true) {
            const seen = Array(n + 2).fill(false);
            const predEdge = Array(n + 2).fill(-1);
            const predFrom = Array(n + 2).fill(-1);
            const q = [s];
            seen[s] = true;
            let head = 0;
            let found = false;
            while (head < q.length && !found) {
                const v = q[head++];
                for (const eIdx of adjOut[v]) {
                    const e = edges[eIdx];
                    if (e.cap - e.flow > 0 && !seen[e.v]) {
                        seen[e.v] = true;
                        predEdge[e.v] = eIdx;
                        predFrom[e.v] = v;
                        if (e.v === t) {
                            found = true;
                            break;
                        }
                        q.push(e.v);
                    }
                }
            }
            if (!found) break;

            /* path extraction */
            const pathNodes = [];
            let cur = t;
            const pathEdges = [];
            while (cur !== s) {
                const eIdx = predEdge[cur];
                const e = edges[eIdx];
                pathNodes.push(cur);
                pathEdges.push(eIdx);
                cur = predFrom[cur];
            }
            pathNodes.push(s);
            pathNodes.reverse();
            pathEdges.reverse();

            /* find augment */
            let augment = Infinity;
            for (const idx of pathEdges) {
                const e = edges[idx];
                augment = Math.min(augment, e.cap - e.flow);
            }

            /* apply flow */
            for (const idx of pathEdges) {
                edges[idx].flow += augment;
                if (edgeState[idx] === '') edgeState[idx] = 'use';
            }
            totalFlow += augment;
            nowEdges.push(...pathEdges);

            const msg = `道 ${pathNodes.map(v => v === s ? '始点' : v === t ? '終点' : labels(v)).join(' → ')} に ${augment} 流す。流した量は ${totalFlow}。`;
            step(['flow'], msg, views());
            nowEdges.length = 0;
        }

        /* cut */
        reachable.fill(false);
        const q2 = [s];
        reachable[s] = true;
        let h2 = 0;
        while (h2 < q2.length) {
            const v = q2[h2++];
            for (const eIdx of adjOut[v]) {
                const e = edges[eIdx];
                if (e.cap - e.flow > 0 && !reachable[e.v]) {
                    reachable[e.v] = true;
                    q2.push(e.v);
                }
            }
        }
        for (const eIdx of edges.keys()) {
            const e = edges[eIdx];
            if (reachable[e.u] && !reachable[e.v]) edgeState[eIdx] = 'done';
        }
        const sVars = Array.from({ length: n }, (_, i) => i).filter(i => reachable[i]).map(i => `x${i}`).join(', ');
        assignments.length = 0;
        for (let i = 0; i < n; i++) assignments.push(`x${i} = ${reachable[i] ? 0 : 1}`);
        step(['cut'], sVars ? `もう流せない。s から行ける ${sVars} を 0、残りを 1 にする。` : 'もう流せない。s から行ける変数はないので、全部を 1 にする。', views());

        step(['end'], `費用の最小値は ${totalFlow}。`, views());
        return totalFlow;
    },
});
