Viz.define({
    inputHelp: '1 行目に最初の列 (6 個まで、0〜99)。2 行目から「insert p x」(位置 p に x を入れる) か「erase p」(位置 p の値を消す) を 1 行ずつ (0-indexed)。',
    presets: [
        {
            name: '基本の例',
            text: '10 20 30 40\ninsert 2 25\nerase 0\ninsert 4 50\nerase 2',
        },
        {
            name: '先頭と末尾',
            text: '5 6 7\ninsert 0 1\ninsert 4 9\nerase 4\nerase 0',
        },
        {
            name: '全部消す',
            text: '1 2\nerase 1\nerase 0\ninsert 0 3',
        },
    ],
    random() {
        // generate an array of 4 random numbers 0..99
        const arr = [];
        for (let i = 0; i < 4; i++) arr.push(Viz.rand(0, 99));
        const aStr = arr.join(' ');
        const qs = [];
        let len = arr.length;
        for (let i = 0; i < 4; i++) {
            if (Viz.rand(0, 1) === 0 || len === 0) {
                if (len === 0) {
                    const p = Viz.rand(0, len);
                    const x = Viz.rand(0, 99);
                    qs.push(`insert ${p} ${x}`);
                    len++;
                } else {
                    const p = Viz.rand(0, len - 1);
                    qs.push(`erase ${p}`);
                    len--;
                }
            } else {
                const p = Viz.rand(0, len);
                const x = Viz.rand(0, 99);
                qs.push(`insert ${p} ${x}`);
                len++;
            }
        }
        return aStr + '\n' + qs.join('\n');
    },
    parse(text) {
        const { a, queries } = Viz.parseQueries(text, {
            forms: ['insert p x', 'erase p'],
            array: { min: 1, max: 6, lo: 0, hi: 99 },
            maxQ: 6,
        });
        let len = a.length;
        for (const q of queries) {
            if (q.kind === 'insert') {
                const [p, x] = q.args;
                if (p < 0 || p > len) {
                    Viz.fail(`insert の位置は 0 以上 ${len} 以下にしてください`);
                }
                if (len >= 10) {
                    Viz.fail('列は 10 個までにしてください');
                }
                if (x < 0 || x > 99) {
                    Viz.fail('x の値は 0 以上 99 以下で入力してください');
                }
                len++;
            } else if (q.kind === 'erase') {
                const [p] = q.args;
                if (p < 0 || p >= len) {
                    Viz.fail(`erase の位置は 0 以上 ${len - 1} 以下にしてください`);
                }
                len--;
            }
        }
        return { a, queries };
    },
    run({ a, queries }, step) {
        // node structure
        let nodeCnt = 0;
        function createNode(val) {
            const id = nodeCnt;
            const pri = (37 * id + 23) % 100;
            const node = { id, val, pri, left: null, right: null, size: 1 };
            nodeCnt++;
            return node;
        }
        function sz(node) { return node ? node.size : 0; }
        function upd(node) { if (node) node.size = 1 + sz(node.left) + sz(node.right); }
        function merge(aNode, bNode) {
            if (!aNode) return bNode;
            if (!bNode) return aNode;
            if (aNode.pri > bNode.pri) {
                aNode.right = merge(aNode.right, bNode);
                upd(aNode);
                return aNode;
            } else {
                bNode.left = merge(aNode, bNode.left);
                upd(bNode);
                return bNode;
            }
        }
        function split(node, k) {
            if (!node) return [null, null];
            if (sz(node.left) < k) {
                const [mid, right] = split(node.right, k - sz(node.left) - 1);
                node.right = mid;
                upd(node);
                return [node, right];
            } else {
                const [left, mid] = split(node.left, k);
                node.left = mid;
                upd(node);
                return [left, node];
            }
        }
        function inorder(node, arr) { if (!node) return; inorder(node.left, arr); arr.push(node.val); inorder(node.right, arr); }
        function collect(node, arr) { if (!node) return; arr.push(node); collect(node.left, arr); collect(node.right, arr); }
        function traverse(node, fn) { if (!node) return; fn(node); traverse(node.left, fn); traverse(node.right, fn); }

        function buildTree(roots, stateMap) {
            const nodes = [];
            const idToIdx = {};
            function tr(n, parentId) {
                const idx = nodes.length;
                nodes.push({ id: n.id, label: n.val, sub: n.pri, parentId });
                idToIdx[n.id] = idx;
                if (n.left) tr(n.left, n.id);
                if (n.right) tr(n.right, n.id);
            }
            for (const r of roots) if (r) tr(r, null);
            return nodes.map(n => ({
                label: n.label,
                sub: n.sub,
                parent: idToIdx[n.parentId] ?? -1,
                state: stateMap.get(n.id) ?? '',
            }));
        }
        function buildViews(stateMap, seq) {
            const nodes = buildTree(parts ?? [root], stateMap);
            return [
                {
                    type: 'tree',
                    name: 'Treap (下の数字は優先度)',
                    nodes,
                },
                { type: 'list', name: '列', items: seq, vertical: false },
            ];
        }

        // global state map for node states
        const stateMap = new Map();

        // initial tree
        let root = null;
        for (const v of a) root = merge(root, createNode(v));
        let parts = null;
        const initSeq = [...a];
        step([], `最初の列 ${initSeq.join(' ')} を、1 個ずつ後ろにつないで作る。`, buildViews(stateMap, initSeq));

        for (const q of queries) {
            if (q.kind === 'insert') {
                const [p, x] = q.args;
                const [L, R] = split(root, p);
                const newNode = createNode(x);
                parts = [L, newNode, R];
                stateMap.set(newNode.id, 'cur');
                const activeNodes = [];
                collect(L, activeNodes);
                activeNodes.forEach(n => stateMap.set(n.id, 'active'));
                const leftArr = []; inorder(L, leftArr);
                const rightArr = []; inorder(R, rightArr);
                const splitSeq = [...leftArr, '|', ...rightArr];
                step(['insert', 'split'], `insert ${p} ${x}: 先頭 ${p} 個と残りに分ける。`, buildViews(stateMap, splitSeq));

                const left2 = merge(L, newNode);
                root = merge(left2, R);
                parts = null;
                const seqAfter = [];
                inorder(root, seqAfter);
                stateMap.clear();
                stateMap.set(newNode.id, 'cur');
                step(['insert', 'merge'], `${x} (優先度 ${newNode.pri}) を左側の後ろにつなぎ、さらに右側をつなぐ。列は ${seqAfter.join(' ')}。`, buildViews(stateMap, seqAfter));
            } else {
                const [p] = q.args;
                const [L, R] = split(root, p);
                const [mid, R2] = split(R, 1);
                parts = [L, mid, R2];
                const activeNodes = [];
                collect(L, activeNodes);
                activeNodes.forEach(n => stateMap.set(n.id, 'active'));
                if (mid) stateMap.set(mid.id, 'cur');
                const leftArr = []; inorder(L, leftArr);
                const rightArr = []; inorder(R2, rightArr);
                const splitSeq = [...leftArr, '|', ...rightArr];
                step(['erase', 'split'], `erase ${p}: 「先頭 ${p} 個」「${p} 番目の ${mid.val}」「残り」の 3 つに分ける。`, buildViews(stateMap, splitSeq));

                root = merge(L, R2);
                parts = null;
                const seqAfter = [];
                inorder(root, seqAfter);
                stateMap.clear();
                step(['erase', 'merge'], `${mid.val} を捨てて、残りの 2 つをつなぐ。列は ${seqAfter.length ? seqAfter.join(' ') : '空'}。`, buildViews(stateMap, seqAfter));
            }
        }

        const finalSeq = [];
        inorder(root, finalSeq);
        return finalSeq;
    },
});
