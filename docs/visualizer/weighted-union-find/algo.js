// docs/visualizer/weighted-union-find/algo.js
// This file implements the algorithm and view logic for the Weighted Union‑Find visualizer.
// It follows the contract: exactly one Viz.define call, no DOM access, 4-space indentation,
// and short Japanese comments.  
//
// The algorithm maintains a Union–Find with potential differences.
// Each vertex v has a parent par[v] (root if par[v] == v) and an
// offset d[v] so that p[v] = p[par[v]] + d[v].  For a vertex v,
// after calling find(v) the array d[v] is the difference to the root.

Viz.define({
    // ---- Input ----
    inputHelp: '1 行目に頂点数 N (1〜10) を書いてください。2 行目から「unite u v w」(p[v] - p[u] = w を加える) か「diff u v」(p[v] - p[u] を答える) を 1 行ずつ。',

    // ---- Presets ----
    presets: [
        { name: '基本の例', text: '7\nunite 0 1 3\nunite 2 3 4\nunite 1 3 5\ndiff 0 2\nunite 4 5 -2\ndiff 0 5\nunite 5 0 6\ndiff 4 3' },
        { name: '矛盾する情報', text: '4\nunite 0 1 5\nunite 1 2 2\nunite 0 2 9\nunite 0 2 7\ndiff 2 0' },
        { name: 'つなぎ直し', text: '8\nunite 0 1 1\nunite 2 3 1\nunite 4 5 1\nunite 6 7 1\nunite 1 3 2\nunite 5 7 2\nunite 3 7 3\ndiff 6 0\ndiff 7 1' }
    ],

    // ---- Random generator ----
    random() {
        const n = 7;
        const ops = [];
        const maxQ = 8;
        for (let i = 0; i < maxQ; i++) {
            if (i % 3 === 0) { // sometimes a query
                ops.push(`diff ${Viz.rand(0, n-1)} ${Viz.rand(0, n-1)}`);
            } else {
                let u = Viz.rand(0, n-1);
                let v = Viz.rand(0, n-1);
                while (u === v) v = Viz.rand(0, n-1);
                const w = Viz.rand(-5, 9);
                ops.push(`unite ${u} ${v} ${w}`);
            }
        }
        return `${n}\n${ops.join('\n')}`;
    },

    // ---- Input parser ----
    parse(text) {
        const lines = text.split(/\r?\n/).map(l => l.trim()).filter(Boolean);
        if (lines.length === 0) Viz.fail('1 行目に頂点数 N (1〜10) を書いてください');
        const n = parseInt(lines[0], 10);
        if (isNaN(n) || n < 1 || n > 10) Viz.fail('1 行目に頂点数 N (1〜10) を書いてください');
        const rest = lines.slice(1).join('\n');
        const { queries } = Viz.parseQueries(rest, { forms: ['unite u v w', 'diff u v'], maxQ: 12 });
        for (const q of queries) {
            const [u, v, w] = q.args;
            if (u < 0 || u >= n || v < 0 || v >= n) {
                Viz.fail(`頂点の番号は 0 以上 ${n - 1} 以下にしてください`);
            }
            if (q.kind === 'unite') {
                if (w < -99 || w > 99) Viz.fail('w は -99〜99 にしてください');
            }
        }
        return { n, queries };
    },

    // ---- Step builder ----
    run(input, step) {
        const n = input.n;
        const queries = input.queries;
        // Union‑Find with potential
        const parent = new Array(n).fill(0).map((_, i) => i);
        const diff = new Array(n).fill(0); // diff to parent

        const answers = [];
        const pr = x => (x < 0 ? `(${x})` : x);
        const buildViews = (curA, curB, changed) => {
            const nodes = [];
            for (let i = 0; i < n; i++) {
                const isRoot = parent[i] === i;
                let state = '';
                if (isRoot) state = 'done';
                if (i === curA || i === curB) state = (state ? state + ' ' : '') + 'cur';
                const parentIdx = parent[i] === i ? -1 : parent[i];
                nodes.push({
                    parent: parentIdx,
                    label: `${i}`,
                    state,
                    group: isRoot ? (i % 8) : undefined,
                    edgeLabel: isRoot ? null : diff[i],
                    edgeState: changed === i ? 'now' : ''
                });
            }
            const tree = {
                type: 'tree',
                name: 'グループの木 (辺の数字は親との差)',
                nodes
            };
            const table = {
                type: 'table',
                name: '親との差',
                head: [...Array(n).keys()],
                rows: [
                    { name: '親', cells: parent.map((p, i) => (p === i ? null : p)) },
                    { name: 'd', cells: diff.map((d, i) => (parent[i] === i ? null : d)) },
                ]
            };
            const list = { type: 'list', name: '答え', items: answers.map(x => ({ v: x === null ? '?' : x, state: 'done' })) };
            return [tree, table, list];
        };

        // helper find with compression
        const find = (x) => {
            if (parent[x] === x) return x;
            const p = parent[x];
            const r = find(p);
            diff[x] += diff[p];
            parent[x] = r;
            return r;
        };

        // initial state step
        step(['init'], `${n} 個の頂点が、それぞれ 1 つのグループ。`, buildViews(null, null, null));

        queries.forEach((q) => {
            const [u, v, w] = q.args;
            const a = find(u);
            const b = find(v);
            const qu = diff[u];
            const qv = diff[v];

            if (q.kind === 'unite') {
                // find step
                step(['find'], `p[${v}] - p[${u}] = ${w} を加える。根は ${a} と ${b}、根との差は ${qu} と ${qv}。`, buildViews(u, v, null));

                if (a === b) {
                    const diffuv = qv - qu;
                    if (diffuv === w) {
                        step(['same'], `同じグループ。いまの差は ${diffuv} なので、矛盾しない。`, buildViews(u, v, null));
                    } else {
                        step(['same'], `同じグループ。いまの差は ${diffuv} なので、矛盾する。この情報は捨てる。`, buildViews(u, v, null));
                    }
                } else {
                    const x = qu + w - qv;
                    parent[b] = a;
                    diff[b] = x;
                    step(['link'], `${b} の親を ${a} にし、差を ${qu} + ${pr(w)} - ${pr(qv)} = ${x} とする。`, buildViews(u, v, b));
                }
            } else { // diff
                if (a === b) {
                    const x = qv - qu;
                    answers.push(x);
                    step(['diff'], `根はどちらも ${a}。p[${v}] - p[${u}] = ${qv} - ${pr(qu)} = ${x}。`, buildViews(u, v, null));
                } else {
                    answers.push(null);
                    step(['diff'], `根が ${a} と ${b} で違うので、差はわからない。`, buildViews(u, v, null));
                }
            }
        });

        // final step
        step([], '全部の操作が終わった。', buildViews(null, null, null));

        return answers;
    }
});
