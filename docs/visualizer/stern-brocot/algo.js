Viz.define({
    inputHelp: '分子と分母を空白で区切って書く (1〜99、木の 12 段目まで)。',
    presets: [
        {
            name: '5/7',
            text: '5 7',
        },
        {
            name: '円周率の近似',
            text: '22 7',
        },
        {
            name: '黄金比に近い',
            text: '21 13',
        },
        {
            name: '8/3',
            text: '8 3',
        },
    ],
    random() {
        function gcd(a, b) {
            while (b !== 0) {
                const t = a % b;
                a = b;
                b = t;
            }
            return a;
        }
        while (true) {
            const p = Viz.rand(1, 20);
            const q = Viz.rand(1, 20);
            const g = gcd(p, q);
            const np = p / g;
            const nq = q / g;
            // count subtractive Euclid steps
            let x = np, y = nq;
            let steps = 0;
            while (x !== y) {
                if (x > y) x -= y;
                else y -= x;
                steps++;
            }
            if (steps <= 10) return `${np} ${nq}`;
        }
    },
    parse(text) {
        const parts = text.trim().split(/\s+/).map(Number);
        if (parts.length !== 2) Viz.fail('分子と分母を 1〜99 の整数 2 つで書いてください');
        let [p, q] = parts;
        if (p < 1 || p > 99 || q < 1 || q > 99)
            Viz.fail('分子と分母を 1〜99 の整数 2 つで書いてください');
        const gcd = (a, b) => {
            while (b !== 0) {
                const t = a % b;
                a = b;
                b = t;
            }
            return a;
        };
        const g = gcd(p, q);
        p = p / g;
        q = q / g;
        // subtractive Euclid steps
        let x = p, y = q;
        let steps = 0;
        while (x !== y) {
            if (x > y) x -= y;
            else y -= x;
            steps++;
        }
        if (steps > 12) Viz.fail('この分数は木の深いところにあります。12 段までの分数にしてください');
        return { p, q };
    },
    run({ p, q }, step) {
        // helpers
        const fracStr = (a, b) => `${a}/${b}`;

        // tree view state
        const nodesMap = new Map(); // label -> idx
        const nodes = []; // { parent, label, sub, state, group, edgeLabel, edgeState }
        const edges = []; // implicit via parent and edgeState on child

        const addNode = (label, parentIdx, state) => {
            const idx = nodes.length;
            nodes.push({ parent: parentIdx, label, sub: '', state, group: 0, edgeLabel: '', edgeState: '' });
            nodesMap.set(label, idx);
            return idx;
        };

        // initial nodes
        const lo = { a: 0, b: 1 };
        const hi = { a: 1, b: 0 };
        let m = { a: 1, b: 1 };
        const curIdx = addNode(fracStr(m.a, m.b), -1, 'active cur');
        nodes[curIdx].state = 'active cur';
        let prevIdx = curIdx;

        const directions = []; // '左' or '右'
        let path = '';

        function view() {
            const tree = {
                type: 'tree',
                name: 'Stern-Brocot 木',
                nodes: nodes.map(n => ({
                    parent: n.parent,
                    label: n.label,
                    sub: n.sub,
                    state: n.state,
                    group: n.group,
                    edgeLabel: n.edgeLabel,
                    edgeState: n.edgeState,
                })),
                links: [], // empty, edges implicit
            };
            const table = {
                type: 'table',
                name: '範囲',
                head: ['分数', '値'],
                rows: [
                    {
                        name: 'lo',
                        cells: [fracStr(lo.a, lo.b), lo.b === 0 ? '∞' : (lo.a / lo.b).toFixed(4)],
                    },
                    {
                        name: 'm',
                        cells: [fracStr(m.a, m.b), (m.a / m.b).toFixed(4)],
                    },
                    {
                        name: 'hi',
                        cells: [fracStr(hi.a, hi.b), hi.b === 0 ? '∞' : (hi.a / hi.b).toFixed(4)],
                    },
                ],
            };
            const list = {
                type: 'list',
                name: '道',
                items: directions,
                vertical: true,
            };
            return [tree, table, list];
        }

        function setEdgeStateNow(idx) {
            nodes[idx].edgeState = 'now';
        }
        function clearEdgeStateNow(idx) {
            nodes[idx].edgeState = '';
        }

        // initial step
        step(['init', 'mid'],
            `目的は ${p}/${q}。lo = 0/1、hi = 1/0 の中間の 1/1 から始める。`,
            view()
        );

        if (m.a === p && m.b === q) {
            nodes[curIdx].state = 'done';
            step(['eq'],
                `${p}/${q} が見つかった。1/1 から 0 回進んだ。`,
                view()
            );
            return path;
        }

        while (true) {
            const oldMLabel = fracStr(m.a, m.b);
            // correct comparison using cross multiplication
            const targetIsGreater = p * m.b > m.a * q;
            if (targetIsGreater) {
                // right
                directions.push('右');
                path += 'R';
                // update lo
                lo.a = m.a;
                lo.b = m.b;
                // compute new m
                const newM = { a: lo.a + hi.a, b: lo.b + hi.b };
                // add new node
                const newIdx = addNode(fracStr(newM.a, newM.b), prevIdx, 'active');
                setEdgeStateNow(newIdx);
                // update states
                nodes[prevIdx].state = 'active';
                nodes[newIdx].state = 'cur';
                prevIdx = newIdx;
                m = newM;
                step(['right', 'mid'],
                    `${p}/${q} は ${oldMLabel} より大きいので、右へ進む。次は (${lo.a} + ${hi.a}) / (${lo.b} + ${hi.b}) = ${fracStr(m.a, m.b)}。`,
                    view()
                );
            } else {
                // left
                directions.push('左');
                path += 'L';
                // update hi
                hi.a = m.a;
                hi.b = m.b;
                // compute new m
                const newM = { a: lo.a + hi.a, b: lo.b + hi.b };
                // add new node
                const newIdx = addNode(fracStr(newM.a, newM.b), prevIdx, 'active');
                setEdgeStateNow(newIdx);
                // update states
                nodes[prevIdx].state = 'active';
                nodes[newIdx].state = 'cur';
                prevIdx = newIdx;
                m = newM;
                step(['left', 'mid'],
                    `${p}/${q} は ${oldMLabel} より小さいので、左へ進む。次は (${lo.a} + ${hi.a}) / (${lo.b} + ${hi.b}) = ${fracStr(m.a, m.b)}。`,
                    view()
                );
            }

            if (m.a === p && m.b === q) {
                nodes[prevIdx].state = 'done';
                step(['eq'],
                    `${p}/${q} が見つかった。1/1 から ${directions.length} 回進んだ。`,
                    view()
                );
                break;
            }
        }
        return path;
    },
});
