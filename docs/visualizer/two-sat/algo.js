Viz.define({
    inputHelp: '1 行目に「変数の数 条件の数」、続けて「a b」を 1 行ずつ。3 は「x3 が真」、-3 は「x3 が偽」で、「1 -3」は「x1 または ¬x3」。',
    presets: [
        {
            name: '解がある',
            text: '4 5\n1 2\n-1 3\n-2 -3\n3 4\n-4 1',
        },
        {
            name: '解がない',
            text: '2 4\n1 2\n1 -2\n-1 2\n-1 -2',
        },
        {
            name: '次々に決まる',
            text: '4 5\n1 1\n-1 2\n-2 3\n-3 -4\n4 3',
        },
    ],
    random() {
        const N = 4;
        const M = Viz.rand(5, 6);
        const lines = [`${N} ${M}`];
        for (let i = 0; i < M; i++) {
            const a = Viz.rand(1, N);
            const b = Viz.rand(1, N);
            const signA = Viz.rand(0, 1) ? 1 : -1;
            const signB = Viz.rand(0, 1) ? 1 : -1;
            lines.push(`${signA * a} ${signB * b}`);
        }
        return lines.join('\n');
    },
    parse(text) {
        const lines = text.trim().split(/\n/).map(l => l.trim()).filter(l => l);
        if (lines.length < 1) Viz.fail('入力が空です。');
        const [nStr, mStr] = lines[0].split(/\s+/);
        const n = parseInt(nStr, 10);
        const m = parseInt(mStr, 10);
        if (isNaN(n) || isNaN(m) || n < 1 || n > 6 || m < 1 || m > 12) {
            Viz.fail('1 行目は「変数の数 条件の数」を整数 2 つで書いてください / 変数は 1〜6 個、条件は 1〜12 個にしてください');
        }
        if (lines.length - 1 !== m) {
            Viz.fail(`条件が ${m} 個あります (1 行目の数は ${m})。`);
        }
        const clauses = [];
        for (let i = 0; i < m; i++) {
            const lineNum = 2 + i;
            const parts = lines[i + 1].split(/\s+/);
            if (parts.length !== 2) {
                Viz.fail(`${lineNum} 行目は「a b」を 0 でない整数 2 つで書いてください (絶対値は ${n} 以下)`);
            }
            const a = parseInt(parts[0], 10);
            const b = parseInt(parts[1], 10);
            if (![a, b].every(v => !isNaN(v) && v !== 0 && Math.abs(v) <= n)) {
                Viz.fail(`${lineNum} 行目は「a b」を 0 でない整数 2 つで書いてください (絶対値は ${n} 以下)`);
            }
            clauses.push([a, b]);
        }
        return { n, clauses };
    },
    run({ n, clauses }, step) {
        const N = n;
        const nodes = 2 * N;
        const edges = [];
        const edgeState = [];
        const adj = Array.from({ length: nodes }, () => []);
        const radj = Array.from({ length: nodes }, () => []);
        const idx = lit => lit > 0 ? lit - 1 : N + Math.abs(lit) - 1;
        const negIdx = v => (v < N ? v + N : v - N);
        const lbl = v => (v < N ? `x${v + 1}` : `¬x${v - N + 1}`);
        // state helpers
        let comp = null;
        let curSet = [];
        let decided = 0;
        const completedComps = new Set();

        function views() {
            const graphNodes = Array.from({ length: nodes }, (_, v) => {
                const words = [];
                if (curSet.includes(v)) words.push('cur');
                if (comp !== null && completedComps.has(comp[v])) words.push('done');
                return {
                    label: lbl(v),
                    pos: [90 + (v % N) * 108, v < N ? 110 : 330],
                    state: words.join(' '),
                    group: comp !== null ? comp[v] % 8 : 0,
                };
            });
            const graphEdges = edges.map((e, i) => ({
                u: e.u,
                v: e.v,
                state: edgeState[i],
            }));
            const graph = {
                type: 'graph',
                name: '含意グラフ',
                directed: true,
                nodes: graphNodes,
                edges: graphEdges,
            };
            const head = Array.from({ length: N }, (_, i) => `x${i + 1}`);
            const known = v => comp !== null && comp[v] !== undefined && completedComps.has(comp[v]);
            const compX = Array.from({ length: N }, (_, i) => (known(i) ? comp[i] : null));
            const compNeg = Array.from({ length: N }, (_, i) => (known(i + N) ? comp[i + N] : null));
            const val = Array.from({ length: N }, (_, i) => {
                return i < decided ? (comp[i] > comp[i + N] ? '真' : '偽') : null;
            });
            const table = {
                type: 'table',
                name: '割り当て',
                head,
                rows: [
                    { name: '成分 (x)', cells: compX },
                    { name: '成分 (¬x)', cells: compNeg },
                    { name: '値', cells: val },
                ],
            };
            return [graph, table];
        }

        step([], '変数は ' + N + ' 個、条件は ' + clauses.length + ' 個。', views());

        // Build graph and record steps
        for (const [a, b] of clauses) {
            const vA = idx(a);
            const vB = idx(b);
            const notA = negIdx(vA);
            const notB = negIdx(vB);
            edges.push({ u: notA, v: vB });
            edges.push({ u: notB, v: vA });
            edgeState.push('now');
            edgeState.push('now');
            adj[notA].push({ to: vB, id: edges.length - 2 });
            adj[notB].push({ to: vA, id: edges.length - 1 });
            radj[vB].push(notA);
            radj[vA].push(notB);
            const msg = `「${lbl(vA)} または ${lbl(vB)}」: ${lbl(notA)} → ${lbl(vB)} と ${lbl(notB)} → ${lbl(vA)} の辺を張る。`;
            step(['edge'], msg, views());
            edgeState[edges.length - 2] = '';
            edgeState[edges.length - 1] = '';
        }

        // Kosaraju SCC
        const visited = Array(nodes).fill(false);
        const order = [];
        function dfs1(v) {
            visited[v] = true;
            for (const { to: u } of adj[v]) {
                if (!visited[u]) dfs1(u);
            }
            order.push(v);
        }
        for (let v = 0; v < nodes; v++) if (!visited[v]) dfs1(v);

        const compIdx = Array(nodes).fill(-1);
        let id = 0;
        function dfs2(v) {
            compIdx[v] = id;
            for (const u of radj[v]) {
                if (compIdx[u] === -1) dfs2(u);
            }
        }
        for (let i = order.length - 1; i >= 0; i--) {
            const v = order[i];
            if (compIdx[v] === -1) {
                dfs2(v);
                id++;
            }
        }
        const compCount = id;
        comp = Array(nodes);
        for (let v = 0; v < nodes; v++) comp[v] = compIdx[v];

        const compToNodes = Array.from({ length: compCount }, () => []);
        for (let v = 0; v < nodes; v++) {
            compToNodes[comp[v]].push(v);
        }

        // Output each component in topological order
        for (let i = 0; i < compCount; i++) {
            completedComps.add(i);
            const labels = compToNodes[i].map(v => lbl(v)).sort();
            step(['scc'], `成分 ${i}: ${labels.join(', ')}。`, views());
        }

        // Unsatisfiable check
        let unsatIdx = -1;
        for (let i = 0; i < N; i++) {
            if (comp[i] === comp[i + N]) {
                unsatIdx = i;
                break;
            }
        }
        if (unsatIdx !== -1) {
            curSet = [unsatIdx, unsatIdx + N];
            const msg = `${lbl(unsatIdx)} と ${lbl(unsatIdx + N)} が同じ成分 ${comp[unsatIdx]} にあるので、解はない。`;
            step(['bad'], msg, views());
            return null;
        }

        // Assignment
        const result = [];
        for (let i = 0; i < N; i++) {
            const compX = comp[i];
            const compNeg = comp[i + N];
            const valTrue = compX > compNeg;
            result.push(valTrue);
            curSet = [valTrue ? i : i + N];
            decided = i + 1;
            const msg = `${lbl(i)}: 成分は ${compX}、${lbl(i + N)} の成分は ${compNeg}。大きい方を真にするので、${lbl(i)} は${valTrue ? '真' : '偽'}。`;
            step(['set'], msg, views());
            curSet = [];
        }

        step([], '全部の条件を満たす割り当てが見つかった。', views());
        return result;
    },
});
