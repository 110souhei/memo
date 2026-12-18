Viz.define({
    inputHelp: '「set p x」→A[p] を x にする、または「prod l r」→A[l]〜A[r-1] の和を求める。p は 0〜15、x は 0〜9、l, r は 0〜16。',
    presets: [
        {
            name: '基本の例',
            text: 'set 5 3\nset 12 7\nset 2 4\nset 9 1\nprod 0 10\nset 5 6\nprod 3 13',
        },
        {
            name: '入れ替えが起きる',
            text: 'set 3 1\nset 6 2\nset 1 5\nset 7 4\nprod 0 16',
        },
        {
            name: '右に偏る',
            text: 'set 15 1\nset 14 2\nset 13 3\nset 12 4\nprod 12 16',
        },
    ],
    random() {
        const Q = 7;
        const queries = [];
        let firstSetMade = false;
        for (let i = 0; i < Q; i++) {
            const actRandom = Viz.rand(0, 1) === 0 ? 'set' : 'prod';
            const act = (!firstSetMade && actRandom !== 'set') ? 'set' : actRandom;
            if (act === 'set') {
                const p = Viz.rand(0, 15);
                const x = Viz.rand(1, 9);
                queries.push(`set ${p} ${x}`);
                firstSetMade = true;
            } else {
                const l = Viz.rand(0, 15);
                const r = Viz.rand(l + 1, 16);
                queries.push(`prod ${l} ${r}`);
            }
        }
        return queries.join('\n');
    },
    parse(text) {
        const res = Viz.parseQueries(text, {
            forms: ['set p x', 'prod l r'],
            maxQ: 10,
        });
        res.queries.forEach(q => {
            if (q.kind === 'set') {
                const [p, x] = q.args;
                if (p < 0 || p >= 16) Viz.fail(`p は 0〜15 にしてください`);
                if (x < 0 || x > 9) Viz.fail(`x は 0〜9 にしてください`);
            } else {
                const [l, r] = q.args;
                if (l < 0 || l >= 16) Viz.fail(`l は 0〜15 にしてください`);
                if (r <= l || r > 16) Viz.fail(`0 ≦ l < r ≦ 16 にしてください`);
            }
        });
        return res;
    },
    run({ queries }, step) {
        const N = 16;
        const nodes = [];
        let nodeCnt = 0;

        function makeNode(p, val, l, r, parentNode) {
            const id = nodeCnt++;
            const node = { id, idx: p, val, sum: val, l, r, left: null, right: null, parent: parentNode ? parentNode.id : -1 };
            nodes.push(node);
            return node;
        }

        function recalc(node) {
            node.sum = node.val;
            if (node.left !== null) node.sum += node.left.sum;
            if (node.right !== null) node.sum += node.right.sum;
        }

        let root = null;
        const answers = [];

        let activeNode = null;
        let curNode = null;
        let rangeNodes = null;

        function views() {
            // 左の子が左に来るように、区間の順 (行きがけ順) に並べる
            const order = nodes.map((_, i) => i).sort((x, y) => nodes[x].l - nodes[y].l || nodes[y].r - nodes[x].r);
            const treeNodes = order.map(id => nodes[id]).map(node => ({
                parent: node.parent < 0 ? -1 : order.indexOf(node.parent),
                label: `${node.idx}:${node.val}`,
                sub: `${node.l}-${node.r - 1}`,
                state: ((node.id === curNode?.id ? 'cur ' : '') +
                        (activeNode && node.id === activeNode.id ? 'active ' : '') +
                        (rangeNodes && rangeNodes.includes(node.id) ? 'range ' : '')).trim(),
                group: 0,
            }));
            const listVals = nodes.slice()
                .sort((a, b) => a.idx - b.idx)
                .map(n => `${n.idx}:${n.val}`);
            return [
                { type: 'tree', name: '動的セグメント木 (添字:値、下は区間)', nodes: treeNodes, links: [] },
                { type: 'list', name: '値のある添字', vertical: true, items: listVals.map(v => ({ v, state: 'done' })) },
                { type: 'list', name: '答え', vertical: true, items: answers.map(v => ({ v: v !== null ? v : null, state: 'done' })) },
            ];
        }

        function setOp(p, x) {
            curNode = root;
            step(['set'], `set ${p} ${x}: 根から下りる。`, views());

            function descend(node, l, r, p, x, parent) {
                if (!node) {
                    const newNode = makeNode(p, x, l, r, parent);
                    activeNode = newNode;
                    curNode = newNode;
                    step(['new'], `区間 ${l}〜${r - 1} に頂点がないので、添字 ${p} の頂点を作る (値 ${x})。`, views());
                    return newNode;
                }
                if (node.idx === p) {
                    node.val = x;
                    recalc(node);
                    activeNode = node;
                    curNode = node;
                    step(['same'], `頂点の添字が ${p} なので、値を ${x} にする。`, views());
                    return node;
                }
                const m = (l + r) >> 1;
                if (p < m) {
                    if (node.idx < p) {
                        const oldIdx = node.idx;
                        const oldVal = node.val;
                        const origP = p;
                        node.idx = p;
                        node.val = x;
                        p = oldIdx;
                        x = oldVal;
                        activeNode = node;
                        curNode = node;
                        step(['left'], `${origP} は左半分 (〜${m - 1}) に入る。頂点の添字 ${oldIdx} の方が小さいので入れ替え、${oldIdx} を持って左へ。`, views());
                    } else {
                        activeNode = null;
                        curNode = node;
                        step(['left'], `${p} は左半分 (〜${m - 1}) に入るので左へ。`, views());
                    }
                    node.left = descend(node.left, l, m, p, x, node);
                } else {
                    if (node.idx > p) {
                        const oldIdx = node.idx;
                        const oldVal = node.val;
                        const origP = p;
                        node.idx = p;
                        node.val = x;
                        p = oldIdx;
                        x = oldVal;
                        activeNode = node;
                        curNode = node;
                        step(['right'], `${origP} は右半分 (${m}〜) に入る。頂点の添字 ${oldIdx} の方が大きいので入れ替え、${oldIdx} を持って右へ。`, views());
                    } else {
                        activeNode = null;
                        curNode = node;
                        step(['right'], `${p} は右半分 (${m}〜) に入るので右へ。`, views());
                    }
                    node.right = descend(node.right, m, r, p, x, node);
                }
                recalc(node);
                return node;
            }

            root = descend(root, 0, N, p, x, null);
            activeNode = null;
        }

        function prodOp(l, r) {
            curNode = root;
            rangeNodes = [];
            let sum = 0;
            function collect(node) {
                if (!node) return;
                if (node.idx >= l && node.idx < r) {
                    sum += node.val;
                    rangeNodes.push(node.id);
                }
                collect(node.left);
                collect(node.right);
            }
            collect(root);
            answers.push(sum);
            const vals = rangeNodes.map(id => nodes[id].val).sort((a, b) => a - b).join(' + ');
            const displayVals = vals || '0';
            step(['prod'], `prod ${l} ${r}: 添字が [${l}, ${r}) に入る頂点の値 ${displayVals} = ${sum}。`, views());
            rangeNodes = null;
        }


        for (const q of queries) {
            if (q.kind === 'set') {
                const [p, x] = q.args;
                setOp(p, x);
            } else {
                const [l, r] = q.args;
                prodOp(l, r);
            }
        }
        step([], '全部の操作が終わった。', views());
        return answers;
    },
});
