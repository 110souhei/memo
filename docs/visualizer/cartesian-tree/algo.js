Viz.define({
    inputHelp: '数列を空白で区切って書く (0〜99 の整数、14 個まで)。',
    presets: [
        { name: '基本の例', text: '5 2 7 4 8 1 6 3 9' },
        { name: '小さい順', text: '1 2 3 4 5 6' },
        { name: '大きい順', text: '6 5 4 3 2 1' },
        { name: '同じ値を含む', text: '3 1 4 1 5 1 2' },
    ],
    random() { return Viz.randomArray(9, 0, 30); },
    parse(text) { return Viz.parseArray(text, { min: 1, max: 14, lo: 0, hi: 99 }); },

    run(A, step) {
        const n = A.length;
        const parent = Array(n).fill(-1);
        const edgeState = Array(n).fill('');
        const stack = [];
        const inStack = Array(n).fill(false);
        const nodeAdded = Array(n).fill(false);
        let cur = -1;

        function views() {
            const nodes = [];
            for (let v = 0; v < n; v++) {
                if (v === 0 && !nodeAdded[0]) {
                    nodes.push({ parent: -1, label: '?', sub: '' });
                } else if (nodeAdded[v]) {
                    nodes.push({
                        parent: parent[v],
                        label: `${A[v]}`,
                        sub: `[${v}]`,
                        state: (inStack[v] ? 'active' : '') + (cur === v ? ' cur' : ''),
                        edgeState: edgeState[v],
                    });
                }
            }
            const barsValues = [];
            for (let v = 0; v < n; v++) {
                barsValues.push({
                    v: A[v],
                    label: `${v}`,
                    state: (inStack[v] ? 'active' : '') + (cur === v ? ' cur' : ''),
                });
            }
            const listItems = stack.map(idx => A[idx]);
            return [
                { type: 'tree', name: 'Cartesian 木', nodes },
                { type: 'bars', name: '数列 A', values: barsValues },
                { type: 'list', name: 'S (右が上)', items: listItems },
            ];
        }

        // initial step
        step(['init'], 'S は空。', views());

        for (let i = 0; i < n; i++) {
            cur = i;
            const poppedVals = [];
            let lastPopped = null;
            while (stack.length && A[stack[stack.length - 1]] > A[i]) {
                const p = stack.pop();
                inStack[p] = false;
                poppedVals.push(p);
                lastPopped = p;
            }

            // set parent relations
            if (lastPopped !== null) {
                parent[lastPopped] = i;          // left child
                edgeState[lastPopped] = 'now';
            }
            const rightChild = stack.length ? stack[stack.length - 1] : null;
            if (rightChild !== null) {
                parent[i] = rightChild;          // right child
                edgeState[i] = 'now';
            }
            // if neither left nor right, i stays root with parent -1

            stack.push(i);
            inStack[i] = true;
            nodeAdded[i] = true;

            // build message
            const parts = [`A[${i}] = ${A[i]}`];
            if (poppedVals.length) {
                parts.push(poppedVals.length === 1 ? `A[${lastPopped}] を取り除き、左の子にする` : `${poppedVals.map(j => `A[${j}]`).join(', ')} を取り除き、最後の A[${lastPopped}] を左の子にする`);
            }
            if (rightChild !== null) {
                parts.push(`A[${rightChild}] の右の子になる`);
            } else {
                parts.push(`いまの根になる`);
            }
            const msg = parts.map(p => `${p}。`).join('');
            const at = ['loop', 'push'];
            if (poppedVals.length) at.push('pop', 'left');
            if (rightChild !== null) at.push('right');
            step(at, msg, views());
        }

        step(['end'], `木ができた。根は A[${stack[0]}] = ${A[stack[0]]}。`, views());
        return parent;
    },
});
