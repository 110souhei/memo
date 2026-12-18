Viz.define({
    inputHelp: 'ヒープは 0, 1, 2 の 3 つ。「push h x」(ヒープ h に x を入れる)、「pop h」(ヒープ h の最小値を取り出す)、「meld a b」(ヒープ b を a に併合する) を 1 行ずつ。',
    presets: [
        {
            name: '基本の例',
            text: 'push 0 5\npush 0 3\npush 0 8\npush 1 4\npush 1 1\npush 1 7\nmeld 0 1\npop 0\npop 0',
        },
        {
            name: '右に偏る',
            text: 'push 0 1\npush 0 2\npush 0 3\npush 0 4\npush 0 5\npop 0',
        },
        {
            name: '3 つを併合',
            text: 'push 0 6\npush 1 2\npush 2 9\npush 2 4\nmeld 1 2\nmeld 0 1\npop 0\npop 0',
        },
    ],
    random() {
        const q = 8;
        const sizes = [0, 0, 0];
        const lines = [];
        for (let i = 0; i < q; i++) {
            const op = Viz.rand(0, 2);
            if (op === 1) { // pop
                const nonEmpty = [];
                for (let h = 0; h < 3; h++) if (sizes[h] > 0) nonEmpty.push(h);
                if (nonEmpty.length === 0) { i--; continue; }
                const h = nonEmpty[Viz.rand(0, nonEmpty.length - 1)];
                sizes[h]--;
                lines.push(`pop ${h}`);
            } else if (op === 0) { // push
                const h = Viz.rand(0, 2);
                const x = Viz.rand(0, 30);
                sizes[h]++;
                lines.push(`push ${h} ${x}`);
            } else { // meld
                const a = Viz.rand(0, 2);
                const b = a === 0 ? 1 : a === 1 ? 2 : 0;
                sizes[a] += sizes[b];
                sizes[b] = 0;
                lines.push(`meld ${a} ${b}`);
            }
        }
        return lines.join('\n');
    },
    parse(text) {
        const { queries } = Viz.parseQueries(text, {
            forms: ['push h x', 'pop h', 'meld a b'],
            maxQ: 10,
        });
        const size = [0, 0, 0];
        for (const q of queries) {
            if (q.kind === 'push') {
                const [h, x] = q.args;
                if (h < 0 || h > 2) Viz.fail('ヒープの番号は 0〜2 にしてください');
                if (x < 0 || x > 99) Viz.fail('x は 0〜99 にしてください');
                size[h]++;
            } else if (q.kind === 'pop') {
                const h = q.args[0];
                if (h < 0 || h > 2) Viz.fail('ヒープの番号は 0〜2 にしてください');
                if (size[h] === 0) Viz.fail('空のヒープからは取り出せません');
                size[h]--;
            } else if (q.kind === 'meld') {
                const [a, b] = q.args;
                if (a < 0 || a > 2 || b < 0 || b > 2) Viz.fail('ヒープの番号は 0〜2 にしてください');
                if (a === b) Viz.fail('違う 2 つのヒープを併合してください');
                size[a] += size[b];
                size[b] = 0;
            }
        }
        return queries;
    },
    run(input, step) {
        // Accept either parsed array or raw string or object with queries
        const queries = (() => {
            if (Array.isArray(input)) return input;
            if (input && typeof input === 'object' && Array.isArray(input.queries)) return input.queries;
            if (typeof input === 'string') {
                const { queries } = Viz.parseQueries(input, {
                    forms: ['push h x', 'pop h', 'meld a b'],
                    maxQ: 10,
                });
                return queries;
            }
            return [];
        })();

        const nodes = []; // { val, rank, left, right, parent, baseState, heapId }
        const heaps = [-1, -1, -1]; // root indices
        const popped = [];

        let currentNode = -1;
        let activeStack = []; // stack of indices currently in meld path

        function setHeapId(idx, hid) {
            if (idx === -1) return;
            const stack = [idx];
            while (stack.length) {
                const v = stack.pop();
                nodes[v].heapId = hid;
                if (nodes[v].left !== -1) stack.push(nodes[v].left);
                if (nodes[v].right !== -1) stack.push(nodes[v].right);
            }
        }

        function views() {
            const treeNodes = nodes.map((n, idx) => {
                let state = n.baseState || '';
                const active = activeStack.includes(idx);
                if (active) {
                    if (state) state += ' ';
                    state += 'active';
                }
                if (idx === currentNode) {
                    if (state) state += ' ';
                    state += 'cur';
                }
                return {
                    parent: n.parent,
                    label: `${n.val}`,
                    sub: `${n.rank}`,
                    state,
                    group: n.heapId !== undefined ? n.heapId : undefined,
                };
            });
            const treeView = {
                type: 'tree',
                name: 'ヒープ (下の数字は rank)',
                nodes: treeNodes,
            };
            const mins = heaps.map((r, h) => `ヒープ ${h}: ${r === -1 ? '空' : nodes[r].val}`);
            const minView = {
                type: 'list',
                name: 'ヒープの最小値',
                items: mins,
            };
            const poppedView = {
                type: 'list',
                name: '取り出した値',
                items: popped,
                vertical: true,
            };
            return [treeView, minView, poppedView];
        }

        function stepAll(at, msg) {
            step(at, msg, views());
        }


        function meld(aIdx, bIdx) {
            if (aIdx === -1) {
                stepAll(['meld'], `片方が空なので、${bIdx === -1 ? '空' : nodes[bIdx].val} をそのまま返す。`);
                return bIdx;
            }
            if (bIdx === -1) {
                stepAll(['meld'], `片方が空なので、${nodes[aIdx].val} をそのまま返す。`);
                return aIdx;
            }
            let rootIdx, otherIdx;
            if (nodes[aIdx].val <= nodes[bIdx].val) {
                rootIdx = aIdx;
                otherIdx = bIdx;
            } else {
                rootIdx = bIdx;
                otherIdx = aIdx;
            }
            activeStack.push(rootIdx);
            currentNode = rootIdx;
            stepAll(['meld', 'root', 'right'],
                `根 ${nodes[rootIdx].val} と根 ${nodes[otherIdx].val}: 小さい ${nodes[rootIdx].val} を根にして、その右の子と、もう一方を併合する。`);
            const rightChildIdx = rootIdx === aIdx ? nodes[aIdx].right : nodes[bIdx].right;
            const newRightIdx = meld(rightChildIdx, otherIdx);
            if (rootIdx === aIdx) nodes[aIdx].right = newRightIdx;
            else nodes[bIdx].right = newRightIdx;
            if (newRightIdx !== -1) nodes[newRightIdx].parent = rootIdx;
            const leftRank = nodes[rootIdx].left !== -1 ? nodes[nodes[rootIdx].left].rank : 0;
            const rightRank = nodes[rootIdx].right !== -1 ? nodes[nodes[rootIdx].right].rank : 0;
            if (leftRank < rightRank) {
                stepAll(['swap', 'rank'],
                    `頂点 ${nodes[rootIdx].val}: 左の rank ${leftRank} < 右の rank ${rightRank} なので左右を入れ替える。rank は ${leftRank + 1}。`);
                const tmp = nodes[rootIdx].left;
                nodes[rootIdx].left = nodes[rootIdx].right;
                nodes[rootIdx].right = tmp;
                if (nodes[rootIdx].left !== -1) nodes[nodes[rootIdx].left].parent = rootIdx;
                if (nodes[rootIdx].right !== -1) nodes[nodes[rootIdx].right].parent = rootIdx;
                nodes[rootIdx].rank = leftRank + 1;
            } else {
                stepAll(['rank'],
                    `頂点 ${nodes[rootIdx].val}: 入れ替えはいらない。rank は ${(rightRank + 1)}。`);
                nodes[rootIdx].rank = rightRank + 1;
            }
            activeStack.pop();
            return rootIdx;
        }

        for (const q of queries) {
            if (q.kind === 'push') {
                const [h, x] = q.args;
                const idx = nodes.length;
                nodes.push({
                    val: x,
                    rank: 1,
                    left: -1,
                    right: -1,
                    parent: -1,
                    baseState: 'done',
                    heapId: h,
                });
                stepAll(['push'], `push ${h} ${x}: 頂点 ${x} だけのヒープと併合する。`);
                const newRoot = meld(heaps[h], idx);
                heaps[h] = newRoot;
                if (newRoot !== -1) setHeapId(newRoot, h);
            } else if (q.kind === 'pop') {
                const h = q.args[0];
                const rootIdx = heaps[h];
                const val = nodes[rootIdx].val;
                nodes[rootIdx].baseState = 'off';
                currentNode = rootIdx;
                stepAll(['pop'], `pop ${h}: 根の ${val} を取り出し、左右の子を併合する。`);
                const left = nodes[rootIdx].left;
                const right = nodes[rootIdx].right;
                if (left !== -1) nodes[left].parent = -1;
                if (right !== -1) nodes[right].parent = -1;
                const newRoot = meld(left, right);
                heaps[h] = newRoot;
                if (newRoot !== -1) setHeapId(newRoot, h);
                popped.push(val);
            } else if (q.kind === 'meld') {
                const [a, b] = q.args;
                const rootA = heaps[a];
                const rootB = heaps[b];
                stepAll(['meld'], `meld ${a} ${b}: ヒープ ${b} をヒープ ${a} に併合する。`);
                const newRoot = meld(rootA, rootB);
                heaps[a] = newRoot;
                if (newRoot !== -1) setHeapId(newRoot, a);
                heaps[b] = -1;
            }
        }
        stepAll([], '全部の操作が終わった。');
        return popped;
    },
});
