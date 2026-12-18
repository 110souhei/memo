// docs/visualizer/persistent-segment-tree/algo.js
Viz.define({
    inputHelp: '1 行目に数列 (8 個まで、0〜9)。2 行目から「set v i x」(版 v の A[i] を x にした新しい版を作る) か「sum v l r」(版 v の A[l] から A[r-1] の和) を 1 行ずつ。版 0 が最初の数列。',
    presets: [
        {
            name: '基本の例',
            text:
            '3 1 4 1 5 9 2 6\n' +
            'set 0 2 7\n' +
            'set 1 5 0\n' +
            'sum 0 0 8\n' +
            'sum 2 0 8\n' +
            'set 0 7 9\n' +
            'sum 3 4 8',
        },
        {
            name: '同じ版から 2 回',
            text:
            '1 2 3 4\n' +
            'set 0 0 9\n' +
            'set 0 3 9\n' +
            'sum 1 0 4\n' +
            'sum 2 0 4',
        },
        {
            name: '短い数列',
            text:
            '5 7\n' +
            'set 0 1 2\n' +
            'sum 1 0 2\n' +
            'sum 0 1 2',
        },
    ],
    random() {
        const arr = Viz.randomArray(8, 0, 9);
        const queries = [];
        const maxQ = 4;
        let latest = 0;
        for (let i = 0; i < maxQ; ++i) {
            if (Viz.rand(0, 1) === 0 || latest === 0) {
                const v = Viz.rand(0, latest);
                const idx = Viz.rand(0, 7);
                const x = Viz.rand(0, 9);
                queries.push(`set ${v} ${idx} ${x}`);
                ++latest;
            } else {
                const v = Viz.rand(0, latest);
                const l = Viz.rand(0, 7);
                const r = Viz.rand(l + 1, 8);
                queries.push(`sum ${v} ${l} ${r}`);
            }
        }
        return arr + '\n' + queries.join('\n');
    },
    parse(text) {
        const { a, queries } = Viz.parseQueries(text, {
            forms: ['set v i x', 'sum v l r'],
            array: { min: 1, max: 8, lo: 0, hi: 9 },
            maxQ: 12,
        });
        return { a, queries };
    },
    run({ a, queries }, step) {
        const N = a.length;
        const size = 1 << Math.ceil(Math.log2(N));
        const nodes = [null]; // 1-indexed
        const roots = [];
        const activeSet = new Set();
        const doneSet = new Set();
        let curId = null;
        let rangeL = null, rangeR = null;
        let selectedRoot = null;

        function newNode(val, left, right) {
            nodes.push({ val, left, right });
            return nodes.length - 1;
        }

        // Build initial tree
        function build(l, r) {
            if (r - l === 1) {
                const val = l < N ? a[l] : 0;
                return newNode(val, null, null);
            }
            const m = (l + r) >> 1;
            const left = build(l, m);
            const right = build(m, r);
            return newNode(nodes[left].val + nodes[right].val, left, right);
        }
        const root0 = build(0, size);
        roots.push(root0);
        selectedRoot = root0;
        step(["init"], `版 0 を作る。頂点は ${nodes.length - 1} 個。`, views());

        function views() {
            const parent = new Array(nodes.length).fill(-1);
            for (let id = 1; id < nodes.length; ++id) {
                const n = nodes[id];
                if (!n) continue;
                if (n.left !== null) parent[n.left] = id;
                if (n.right !== null) parent[n.right] = id;
            }
            const treeNodes = [];
            for (let id = 1; id < nodes.length; ++id) {
                const n = nodes[id];
                if (!n) continue;
                let state = '';
                if (activeSet.has(id)) state += ' active';
                if (doneSet.has(id)) state += ' done';
                if (id === curId) state += ' cur';
                treeNodes.push({
                    parent: parent[id] === -1 ? -1 : parent[id] - 1,
                    label: String(n.val),
                    sub: `#${id - 1}`,
                    state: state.trim(),
                });
            }
            const tableRoots = {
                type: 'table',
                name: '版の根',
                head: [...Array(roots.length).keys()],
                rows: [{ name: '根', cells: roots.map(id => `#${id - 1}`) }],
            };
            const arrayCells = [];
            for (let i = 0; i < N; ++i) {
                const leafId = (function(idx) {
                    const traverse = (nodeId, l, r) => {
                        if (r - l === 1) return nodeId;
                        const m = (l + r) >> 1;
                        if (idx < m) return traverse(nodes[nodeId].left, l, m);
                        else return traverse(nodes[nodeId].right, m, r);
                    };
                    return traverse(selectedRoot, 0, size);
                })(i);
                const val = nodes[leafId].val;
                arrayCells.push({
                    v: val,
                    state: (rangeL !== null && i >= rangeL && i < rangeR) ? 'range' : undefined,
                    group: 0,
                });
            }
            const arrayView = {
                type: 'table',
                name: '見ている版の数列',
                head: [...Array(N).keys()],
                rows: [{ name: '', cells: arrayCells }],
            };
            return [
                { type: 'tree', name: '見ている版の木 (下の数字は頂点の番号)', nodes: treeNodes },
                tableRoots,
                arrayView,
            ];
        }

        // Query implementation
        function query(rootId, lq, rq) {
            const visited = new Set();
            function dfs(nodeId, l, r) {
                if (r <= lq || l >= rq) return 0;
                if (lq <= l && r <= rq) {
                    visited.add(nodeId);
                    return nodes[nodeId].val;
                }
                const m = (l + r) >> 1;
                const leftId = nodes[nodeId].left;
                const rightId = nodes[nodeId].right;
                const sumLeft = leftId !== null ? dfs(leftId, l, m) : 0;
                const sumRight = rightId !== null ? dfs(rightId, m, r) : 0;
                visited.add(nodeId);
                return sumLeft + sumRight;
            }
            const total = dfs(rootId, 0, size);
            return { sum: total, visited };
        }

        for (const q of queries) {
            if (q.kind === 'set') {
                const [v, i, x] = q.args;
                const latest = roots.length - 1;
                if (v < 0 || v > latest) {
                    Viz.fail(`版は 0 以上 ${latest} 以下にしてください`);
                }
                if (i < 0 || i >= N || x < 0 || x > 9) {
                    Viz.fail(`i は 0 ≤ i < ${N}、x は 0〜9 にしてください`);
                }
                const oldRoot = roots[v];
                let newNodeCount = 0;
                curId = null;
                activeSet.clear();
                step(['set'], `set ${v} ${i} ${x}: 版 ${v} の根 #${oldRoot - 1} から葉 ${i} へ下る。`, views());
                function copyPath(nodeId, l, r) {
                    const oldNode = nodes[nodeId];
                    if (r - l === 1) {
                        const newId = newNode(x, null, null);
                        newNodeCount++;
                        activeSet.clear(); activeSet.add(newId);
                        curId = newId;
                        step(['copy'], `葉 #${nodeId - 1} をコピーして #${newId - 1} を作り、値を ${x} にする。`, views());
                        activeSet.clear(); curId = null;
                        return newId;
                    } else {
                        const newId = newNode(oldNode.val, oldNode.left, oldNode.right);
                        newNodeCount++;
                        activeSet.clear(); activeSet.add(newId);
                        curId = newId;
                        step(['copy'], `頂点 #${nodeId - 1} をコピーして #${newId - 1} を作る。`, views());
                        activeSet.clear(); curId = null;
                        const m = (l + r) >> 1;
                        let childNew;
                        if (i < m) {
                            childNew = copyPath(oldNode.left, l, m);
                            nodes[newId].left = childNew;
                        } else {
                            childNew = copyPath(oldNode.right, m, r);
                            nodes[newId].right = childNew;
                        }
                        const leftId = nodes[newId].left;
                        const rightId = nodes[newId].right;
                        nodes[newId].val = nodes[leftId].val + nodes[rightId].val;
                        activeSet.clear(); activeSet.add(newId);
                        curId = newId;
                        step(['pull'], `#${newId - 1} = ${nodes[leftId].val} + ${nodes[rightId].val} = ${nodes[newId].val}。`, views());
                        activeSet.clear(); curId = null;
                        return newId;
                    }
                }
                const newRoot = copyPath(oldRoot, 0, size);
                selectedRoot = newRoot;
                step(['root'], `版 ${roots.length} ができた。根は #${newRoot - 1}。新しく作った頂点は ${newNodeCount} 個。`, views());
                roots.push(newRoot);
                activeSet.clear(); curId = null;
            } else if (q.kind === 'sum') {
                const [v, lq, rq] = q.args;
                const latest = roots.length - 1;
                if (v < 0 || v > latest) {
                    Viz.fail(`版は 0 以上 ${latest} 以下にしてください`);
                }
                if (lq < 0 || lq >= N || rq <= lq || rq > N) {
                    Viz.fail(`0 ≦ l < r ≦ ${N} にしてください`);
                }
                selectedRoot = roots[v];
                rangeL = lq; rangeR = rq;
                const { sum, visited } = query(selectedRoot, lq, rq);
                visited.forEach(id => doneSet.add(id));
                step(['sum'], `sum ${v} ${lq} ${rq}: 版 ${v} で A[${lq}] から A[${rq - 1}] の和は ${sum}。`, views());
                rangeL = null; rangeR = null;
            }
        }

        const results = queries
            .filter(q => q.kind === 'sum')
            .map(q => {
                const [v, lq, rq] = q.args;
                const res = query(roots[v], lq, rq);
                return res.sum;
            });
        return results;
    },
});
