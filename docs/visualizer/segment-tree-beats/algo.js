Viz.define({
    inputHelp: '1 行目に数列 (8 個まで、0〜9)。2 行目から「chmin l r x」(A[l]〜A[r-1] を x 以下にする) か「sum l r」(A[l]〜A[r-1] の和) を 1 行ずつ。',
    presets: [
        {
            name: '基本の例',
            text:
            '5 2 8 8 3 9 1 7\n' +
            'chmin 0 8 6\n' +
            'sum 0 8\n' +
            'chmin 2 6 2\n' +
            'sum 1 5\n' +
            'chmin 0 4 4\n' +
            'sum 0 8',
        },
        {
            name: '何もしない chmin',
            text:
            '3 1 4 1 5\n' +
            'chmin 0 5 9\n' +
            'sum 0 5\n' +
            'chmin 1 4 0\n' +
            'sum 0 3',
        },
        {
            name: '同じ値が多い',
            text:
            '7 7 7 2 7 7\n' +
            'chmin 0 6 5\n' +
            'sum 0 6\n' +
            'chmin 0 6 1\n' +
            'sum 2 5',
        },
    ],
    random() {
        const n = 8;
        const arr = Array.from({ length: n }, () => Viz.rand(0, 9)).join(' ');
        let text = `${arr}\n`;
        const qNum = 4;
        for (let i = 0; i < qNum; i++) {
            if (Viz.rand(0, 1) === 0) {
                const l = Viz.rand(0, n - 1);
                const r = Viz.rand(l + 1, n);
                const x = Viz.rand(0, 9);
                text += `chmin ${l} ${r} ${x}\n`;
            } else {
                const l = Viz.rand(0, n - 1);
                const r = Viz.rand(l + 1, n);
                text += `sum ${l} ${r}\n`;
            }
        }
        return text.trim();
    },
    parse(text) {
        return Viz.parseQueries(text, {
            forms: ['chmin l r x', 'sum l r'],
            array: { min: 1, max: 8, lo: 0, hi: 9 },
            maxQ: 6,
        });
    },
    run({ a, queries }, step) {
        const n = a.length;
        const size = 1 << Math.ceil(Math.log2(n));
        const nodes = new Array(2 * size).fill(null).map(() => ({
            sum: 0,
            max1: -Infinity,
            max2: -Infinity,
            cnt: 0,
        }));

        for (let i = 0; i < n; i++) {
            const v = a[i];
            const idx = size + i;
            nodes[idx] = { sum: v, max1: v, max2: -Infinity, cnt: 1 };
        }
        function pull(idx) {
            const l = idx * 2;
            const r = l + 1;
            nodes[idx].sum = nodes[l].sum + nodes[r].sum;
            if (nodes[l].max1 > nodes[r].max1) {
                nodes[idx].max1 = nodes[l].max1;
                nodes[idx].max2 = Math.max(nodes[l].max2, nodes[r].max1);
                nodes[idx].cnt = nodes[l].cnt;
            } else if (nodes[l].max1 < nodes[r].max1) {
                nodes[idx].max1 = nodes[r].max1;
                nodes[idx].max2 = Math.max(nodes[r].max2, nodes[l].max1);
                nodes[idx].cnt = nodes[r].cnt;
            } else {
                nodes[idx].max1 = nodes[l].max1;
                nodes[idx].max2 = Math.max(nodes[l].max2, nodes[r].max2);
                nodes[idx].cnt = nodes[l].cnt + nodes[r].cnt;
            }
        }
        for (let i = size - 1; i >= 1; i--) pull(i);

        function push(idx) {
            const l = idx * 2;
            const r = l + 1;
            for (const child of [l, r]) {
                if (nodes[child].max1 > nodes[idx].max1) {
                    const delta = nodes[child].max1 - nodes[idx].max1;
                    nodes[child].sum -= delta * nodes[child].cnt;
                    nodes[child].max1 = nodes[idx].max1;
                    nodes[child].max2 = Math.min(nodes[child].max2, nodes[child].max1);
                }
            }
        }

        const nodeStates = new Array(2 * size).fill('');
        const answers = [];

        function getArray() {
            const arr = [];
            for (let i = 0; i < n; i++) {
                // 祖先で止めた chmin がまだ下りていないので、根までの max1 の最小値が本当の値
                let v = nodes[size + i].max1;
                for (let k = (size + i) >> 1; k >= 1; k >>= 1) v = Math.min(v, nodes[k].max1);
                arr.push(v);
            }
            return arr;
        }

        function fmt(v) {
            return v === -Infinity ? '-' : v;
        }

        let curNode = -1, opL = -1, opR = -1;
        function views() {
            const treeNodes = [];
            for (let idx = 1; idx < 2 * size; idx++) {
                const node = nodes[idx];
                const parent = idx === 1 ? -1 : Math.floor(idx / 2) - 1;
                treeNodes.push({
                    parent,
                    label: node.sum,
                    sub: `${fmt(node.max1)},${fmt(node.max2)}`,
                    state: ((nodeStates[idx] || '') + (idx === curNode ? ' cur' : '')).trim(),
                });
            }
            return [
                {
                    type: 'tree',
                    name: 'セグメント木 (和、下は max1,max2)',
                    nodes: treeNodes,
                },
                {
                    type: 'table',
                    name: '数列 A',
                    head: Array.from({ length: n }, (_, i) => i),
                    rows: [{ name: 'A', cells: getArray().map((v, i) => ({ v, state: opL <= i && i < opR ? 'range' : '' })) }],
                },
                {
                    type: 'list',
                    name: '答え',
                    vertical: true,
                    items: answers.map(v => ({ v: v, state: 'done' })),
                },
            ];
        }


        for (const q of queries) {
            if (q.kind === 'sum') {
                const [l, r] = q.args;
                const covering = [];
                function queryRec(idx, lx, rx) {
                    if (r <= lx || rx <= l) return 0;
                    if (l <= lx && rx <= r) {
                        covering.push(idx);
                        return nodes[idx].sum;
                    }
                    // push pending updates before descending
                    push(idx);
                    const mid = (lx + rx) >> 1;
                    return queryRec(idx * 2, lx, mid) + queryRec(idx * 2 + 1, mid, rx);
                }
                const s = queryRec(1, 0, size);
                const sumParts = covering.map(idx => nodes[idx].sum).join(' + ');
                nodeStates.fill('');
                for (const idx of covering) nodeStates[idx] = 'range';
                curNode = -1; opL = l; opR = r;
                step(['sum'], `sum ${l} ${r}: ${sumParts} = ${s}。`, views());
                answers.push(s);
            } else if (q.kind === 'chmin') {
                const [l, r, x] = q.args;
                nodeStates.fill('');
                curNode = -1; opL = l; opR = r;
                step(['chmin'], `chmin ${l} ${r} ${x}: [${l}, ${r}) の値を ${x} 以下にする。`, views());
                function chminRec(idx, lx, rx) {
                    if (r <= lx || rx <= l) return;
                    if (l <= lx && rx <= r) {
                        const node = nodes[idx];
                        const oldMax1 = node.max1;
                        const oldMax2 = node.max2;
                        const cnt = node.cnt;
                        curNode = idx;
                        if (node.max1 <= x) {
                            const message = `頂点 [${lx}, ${rx}): max1 = ${oldMax1} ≤ ${x} なので何もしない。`;
                            step(['break'], message, views());
                            return;
                        } else if (oldMax2 < x && x < node.max1) {
                            const delta = oldMax1 - x;
                            node.sum -= delta * cnt;
                            node.max1 = x;
                            nodeStates[idx] = 'active';
                            const m2disp = oldMax2 > -Infinity ? oldMax2 : '-∞';
                            const message = `頂点 [${lx}, ${rx}): max2 = ${m2disp} < ${x} < max1 = ${oldMax1}。最大値の ${cnt} 個を ${x} にして、和は ${node.sum}。`;
                            step(['tag'], message, views());
                            return;
                        } else {
                            nodeStates[idx] = 'range';
                            const message = `頂点 [${lx}, ${rx}): max2 = ${oldMax2 > -Infinity ? oldMax2 : '-∞'} ≥ ${x} なので子に進む。`;
                            step(['down'], message, views());
                            push(idx);
                            chminRec(idx * 2, lx, (lx + rx) >> 1);
                            chminRec(idx * 2 + 1, (lx + rx) >> 1, rx);
                            pull(idx);
                        }
                    } else {
                        push(idx);
                        const mid = (lx + rx) >> 1;
                        chminRec(idx * 2, lx, mid);
                        chminRec(idx * 2 + 1, mid, rx);
                        pull(idx);
                    }
                }
                chminRec(1, 0, size);
                nodeStates.fill('');
            }
        }

        curNode = -1; opL = opR = -1; nodeStates.fill('');
        step([], '全部の操作が終わった。', views());
        return answers;
    },
});
