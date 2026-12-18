Viz.define({
    inputHelp: '1 行目に「頂点数 辺数」、続けて辺「u v 重み」を 1 行ずつ (0-indexed、無向、8 頂点まで)。',
    presets: [
        {
            name: '基本の例',
            text: '6 8\n0 1 3\n0 2 4\n1 2 5\n2 3 2\n1 4 1\n3 4 6\n3 5 4\n4 5 3',
            pos: [[90, 220], [230, 90], [230, 350], [490, 350], [490, 90], [630, 220]],
        },
        {
            name: 'つながっていない',
            text: '5 4\n0 1 3\n1 2 2\n0 2 1\n3 4 5',
        },
        {
            name: '端の頂点を切る',
            text: '5 6\n0 1 5\n1 2 5\n2 3 5\n3 0 5\n0 2 4\n3 4 2',
        },
    ],
    random() {
        const n = Viz.rand(5, 6);
        const m = Viz.rand(n + 1, n + 2);
        return Viz.randomGraph({ n, m, weighted: true, minW: 1, maxW: 9, simple: true, connected: true });
    },
    parse(text) {
        const graph = Viz.parseGraph(text, { maxN: 8, maxM: 20, weighted: true, minW: 1, maxW: 20, loops: false });
        if (graph.n < 2) Viz.fail('頂点は 2 個以上にしてください');
        return graph;
    },
    run({ n, edges }, step) {
        const W = Array.from({ length: n }, () => Array(n).fill(0));
        for (const e of edges) {
            W[e.u][e.v] += e.w;
            W[e.v][e.u] += e.w;
        }

        const group = Array.from({ length: n }, (_, i) => [i]); // vertices in each representative
        const repOf = Array.from({ length: n }, (_, i) => i);
        const removed = Array(n).fill(false);

        const best = [Infinity]; // mutate array for immutability
        let bestSideVerticesSet = null;

        /* w and flag for phase started */
        const w = Array(n).fill(0);
        let phaseStarted = false;

        function views() {
            const nodes = edges.flatMap(e => ([e.u, e.v])).filter((v, idx, arr) => arr.indexOf(v) === idx).map(v => {
                const r = repOf[v];
                const rep = r;
                let state = '';
                if (rep !== v) state += ' off';
                else {
                    if (!removed[rep] && A.active.includes(rep)) state += ' active';
                }
                if (curRep === rep && !removed[rep]) state += ' cur';
                if (bestSideVerticesSet && bestSideVerticesSet.has(v)) state += ' done';
                const sub = rep !== v ? `→${rep}` : '';
                return {
                    label: v,
                    sub,
                    state,
                    group: bestSideVerticesSet && bestSideVerticesSet.has(v) ? 0 : undefined,
                };
            });

            const edgesView = edges.map(e => {
                const ru = repOf[e.u];
                const rv = repOf[e.v];
                let state = '';
                if (ru === rv) state = 'skip';
                else if (bestSideVerticesSet && (bestSideVerticesSet.has(e.u) ^ bestSideVerticesSet.has(e.v))) state = 'done';
                return {
                    u: e.u,
                    v: e.v,
                    label: e.w,
                    state,
                    group: state === 'done' ? 0 : undefined,
                };
            });

            const tbl = {
                type: 'table',
                name: 'w (A とのつながり)',
                head: Array.from({ length: n }, (_, i) => i),
                rows: [{
                    name: 'w',
                    cells: Array.from({ length: n }, (_, i) => (!phaseStarted || removed[i] || A.active.includes(i) || repOf[i] !== i) ? null : w[i]),
                }],
            };

            return [
                { type: 'graph', name: 'グラフ', directed: false, nodes, edges: edgesView },
                tbl,
                {
                    type: 'list',
                    name: '答え',
                    items: best[0] === Infinity ? ['∞'] : [best[0].toString()],
                    vertical: true,
                },
            ];
        }

        /*---------------- Algorithm ----------------*/

        const A = { active: [] }; // active representatives
        let curRep = null;

        function clearA() {
            A.active = [];
            curRep = null;
        }

        /* step at start of phase */
        function startPhase() {
            const alive = repIndices.filter(r => !removed[r]);
            if (alive.length < 2) return;
            clearA();
            const start = 0; // always start with rep 0
            A.active.push(start);
            curRep = start;
            for (let r = 0; r < n; ++r) w[r] = !removed[r] ? W[start][r] : 0;
            phaseStarted = true;
            step(['phase', 'start'], `残りは ${alive.length} 個。頂点 0 から始める。`, views());
        }

        /* add next vertex with maximum w */
        function addVertex() {
            const candidates = repIndices.filter(r => !removed[r] && !A.active.includes(r));
            let bestV = candidates[0];
            let bestW = w[bestV];
            for (const v of candidates) {
                if (w[v] > bestW || (w[v] === bestW && v < bestV)) {
                    bestV = v;
                    bestW = w[v];
                }
            }
            curRep = bestV;
            A.active.push(bestV);
            for (const r of repIndices) {
                if (!removed[r] && !A.active.includes(r)) w[r] += W[bestV][r];
            }
            step(['add'], `w が最大の頂点 ${bestV} (w = ${bestW}) を加える。`, views());
            return bestV;
        }

        /* perform one phase */
        function phase() {
            const alive = repIndices.filter(r => !removed[r]);
            if (alive.length < 2) return false;
            startPhase();
            while (A.active.length < alive.length) addVertex();
            const t = A.active[A.active.length - 1];
            const s = A.active[A.active.length - 2];
            const cut = w[t];
            if (cut < best[0]) {
                best[0] = cut;
                const reps = A.active.slice(0, -1);
                const verts = reps.flatMap(r => group[r]);
                bestSideVerticesSet = new Set(verts);
            }
            step(['cut'], `最後に加えた ${t} だけを切り離すカットの重みは ${cut}。答えは ${best[0]}。`, views());
            // merge s and t (t is absorbed)
            let a = s, b = t;
            if (b === 0) { [a, b] = [b, a]; } // keep 0 alive
            for (let v = 0; v < n; ++v) if (repOf[v] === b) repOf[v] = a;
            group[a] = group[a].concat(group[b]);
            group[b] = [];
            removed[b] = true;
            /* update weights */
            for (let r = 0; r < n; ++r) if (!removed[r]) {
                W[a][r] += W[b][r];
                W[r][a] += W[r][b];
            }
            step(['merge'], `${s} と ${t} を 1 つにまとめる。`, views());
            return true;
        }

        const repIndices = Array.from({ length: n }, (_, i) => i);
        let bestVerts = [];

        step(['init'], '答えを ∞ とする。', views());
        while (phase()) { }

        if (bestSideVerticesSet) {
            bestVerts = Array.from(bestSideVerticesSet).sort((a, b) => a - b);
        } else {
            bestVerts = [];
        }

        step(['end'], `全域最小カットは ${best[0]}。片側は ${bestVerts.join(', ')}。`, views());
        return best[0];
    },
});
