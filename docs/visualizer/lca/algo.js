Viz.define({
    inputHelp: '1 行目に「頂点 1, 2, 3, ...」の親を順に書く (根は 0、親は自分より小さい番号、15 頂点まで)。2 行目から「lca u v」を 1 行ずつ。',
    presets: [
        {
            name: '基本の例',
            text: '0 0 1 1 2 3 3 5 6 8 9\nlca 10 7\nlca 11 4\nlca 8 9',
        },
        {
            name: '一本道',
            text: '0 1 2 3 4 5 6 7\nlca 8 3\nlca 5 5',
        },
        {
            name: '質問が遠い',
            text: '0 0 1 3 4 5 2 7 8 9\nlca 6 10\nlca 10 8',
        },
    ],
    random() {
        const n = 11;
        const parents = [];
        for (let i = 1; i <= n; ++i) {
            const lo = Math.max(0, i - 4);
            const p = Viz.rand(lo, i - 1);
            parents.push(p);
        }
        const queries = [];
        for (let i = 0; i < 2; ++i) {
            const a = Viz.rand(0, n);
            const b = Viz.rand(0, n);
            queries.push(`lca ${a} ${b}`);
        }
        return `${parents.join(' ')}\n${queries.join('\n')}`;
    },
    parse(text) {
        const { a, queries } = Viz.parseQueries(text, {
            forms: ['lca u v'],
            array: { min: 1, max: 14, lo: 0, hi: 13 },
            maxQ: 5,
        });
        for (let i = 0; i < a.length; ++i) {
            if (a[i] > i) {
                const v = i + 1;
                Viz.fail(`頂点 ${v} の親は ${a[i]} より小さい番号にしてください`);
            }
        }
        const n = a.length + 1;
        for (const q of queries) {
            const [_, u, v] = q.args;
            if (u >= n || v >= n) {
                Viz.fail(`頂点の番号は 0 以上 ${n - 1} 以下にしてください`);
            }
        }
        return { parent: [-1, ...a], queries };
    },
    run({ parent, queries }, step) {
        const n = parent.length;
        const depth = new Array(n).fill(0);
        for (let v = 1; v < n; ++v) depth[v] = depth[parent[v]] + 1;
        const maxDepth = Math.max(...depth);
        const LOG = Math.max(1, Math.ceil(Math.log2(maxDepth + 1)));
        const up = Array.from({ length: LOG }, () => new Array(n).fill(-1));
        for (let v = 0; v < n; ++v) up[0][v] = parent[v];
        for (let k = 1; k < LOG; ++k) {
            for (let v = 0; v < n; ++v) {
                const mid = up[k - 1][v];
                up[k][v] = mid === -1 ? -1 : up[k - 1][mid];
            }
        }

        let curU = -1, curV = -1;
        const doneSet = new Set();
        const rangeSet = new Set();
        let activeSet = new Set();
        const results = [];

        function views() {
            const nodes = [];
            for (let i = 0; i < n; ++i) {
                let state = '';
                if (doneSet.has(i)) state += (state ? ' ' : '') + 'done';
                if (i === curU || i === curV) state += (state ? ' ' : '') + 'cur';
                if (rangeSet.has(i)) state += (state ? ' ' : '') + 'range';
                nodes.push({
                    parent: parent[i],
                    label: i,
                    sub: depth[i] + '',
                    state: state.trim() || undefined,
                });
            }
            const links = [];
            for (let v = 1; v < n; ++v) links.push({ u: v, v: parent[v] });

            const tableHead = [...Array(n).keys()];
            const tableRows = [];
            for (let k = 0; k < LOG; ++k) {
                const cells = [];
                for (let v = 0; v < n; ++v) {
                    const val = up[k][v];
                    if (val === -1) {
                        cells.push(null);
                    } else {
                        if (activeSet.has(`${k},${v}`)) {
                            cells.push({ v: val, state: 'active' });
                        } else {
                            cells.push(val);
                        }
                    }
                }
                tableRows.push({ name: `k = ${k}`, cells });
            }

            const treeView = {
                type: 'tree',
                name: '木 (根は頂点 0)',
                nodes,
                links,
            };
            const tableView = {
                type: 'table',
                name: 'up[k][v] (2^k 個上の祖先)',
                head: tableHead,
                rows: tableRows,
            };
            return [treeView, tableView];
        }

        activeSet.clear();
        step(['table'], `2^k 個上の祖先の表を作る。深さは最大で ${maxDepth}。`, views());

        for (const { args } of queries) {
            let u = args[0];
            let v = args[1];
            const u0 = u, v0 = v;

            activeSet.clear();
            step(['level'], `lca ${u0} ${v0}: 深さは ${depth[u0]} と ${depth[v0]}。`, views());

            if (u === v) {
                doneSet.add(u);
                results.push(u);
                activeSet.clear();
                step(['same'], `2 つが同じ頂点 ${u} になったので、LCA は ${u}。`, views());
                continue;
            }

            let deep = u, shallow = v;
            if (depth[deep] < depth[shallow]) [deep, shallow] = [shallow, deep];
            const diff = depth[deep] - depth[shallow];
            const path = new Set();
            let temp = deep;
            for (let d = 0; d < diff; ++d) {
                temp = parent[temp];
                path.add(temp);
            }
            if (deep === u) u = temp; else v = temp;
            curU = u; curV = v;
            rangeSet.clear();
            for (const node of path) rangeSet.add(node);
            activeSet.clear();
            step(['level'], `深い ${deep} を ${diff} 個上げて ${temp} にする。`, views());

            // If they became equal after leveling, LCA is that node
            if (u === v) {
                const lca = u;
                doneSet.add(lca);
                results.push(lca);
                step(['same'], `2 つが同じ頂点 ${lca} になったので、LCA は ${lca}。`, views());
                continue;
            }

            for (let k = LOG - 1; k >= 0; --k) {
                const pu = up[k][u];
                const pv = up[k][v];
                if (pu === -1 || pv === -1) continue;
                if (pu !== pv) {
                    activeSet.clear();
                    activeSet.add(`${k},${u}`);
                    activeSet.add(`${k},${v}`);
                    u = pu;
                    v = pv;
                    curU = u; curV = v;
                    rangeSet.clear();
                    rangeSet.add(u);
                    rangeSet.add(v);
                    step(['jump'], `k = ${k}: 2^${k} 個上は ${pu} と ${pv} で違うので、両方を上げる。`, views());
                }
            }

            // After loop, u and v are children of LCA
            const lca = parent[u];
            doneSet.add(lca);
            results.push(lca);
            curU = -1; curV = -1;
            rangeSet.clear();
            activeSet.clear();
            step(['ans'], `${u} と ${v} の親 ${lca} が LCA。`, views());
        }

        activeSet.clear();
        step([], '全部の質問に答えた。', views());
        return results;
    },
});
