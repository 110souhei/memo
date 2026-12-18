Viz.define({
    inputHelp: '「add a b」(直線 y = ax + b を加える) か「min x」(x での最小値、x は 0〜7) を 1 行ずつ。',
    presets: [
        {
            name: '基本の例',
            text: 'add 1 0\nadd -1 6\nmin 2\nadd 0 2\nmin 3\nmin 7',
        },
        {
            name: '入れ替えが起きる',
            text: 'add 2 -3\nadd -2 10\nadd 0 4\nmin 0\nmin 4\nmin 7',
        },
        {
            name: '平行な直線',
            text: 'add 1 3\nadd 1 1\nmin 5\nadd 1 2\nmin 0',
        },
    ],
    random() {
        // generate 7 or 8 queries: first two adds, then random add/min
        const n = 6;
        const lines = [];
        // first two add queries
        lines.push(`add ${Viz.rand(-4, 4)} ${Viz.rand(-10, 10)}`);
        lines.push(`add ${Viz.rand(-4, 4)} ${Viz.rand(-10, 10)}`);
        for (let i = 2; i < n; i++) {
            if (Viz.rand(0, 1) === 0) {
                lines.push(`add ${Viz.rand(-4, 4)} ${Viz.rand(-10, 10)}`);
            } else {
                lines.push(`min ${Viz.rand(0, 7)}`);
            }
        }
        return lines.join('\n');
    },
    parse(text) {
        const res = Viz.parseQueries(text, { forms: ['add a b', 'min x'], maxQ: 8 });
        res.queries.forEach(q => {
            if (q.kind === 'add') {
                const a = q.args[0], b = q.args[1];
                if (a < -20 || a > 20 || b < -20 || b > 20) Viz.fail('a と b は -20〜20 にしてください');
            } else {
                const x = q.args[0];
                if (x < 0 || x > 7) Viz.fail('x は 0〜7 にしてください');
            }
        });
        return res;
    },
    run({ queries }, step) {
        const nodes = Array(16).fill(null); // index 1..15
        const addedLines = [];                // all added lines
        const answers = [];                    // min query results
        const queryPoints = [];                // {x, y}
        let curNode = 0;                      // current node index (1..15) or 0
        let doneSet = new Set();              // nodes on last query path
        let curLine = null;                   // the line being added

        // preorder intervals
        const lArr = Array(16).fill(0);
        const rArr = Array(16).fill(0);
        function build(idx, l, r) {
            lArr[idx] = l; rArr[idx] = r;
            if (idx * 2 <= 15) {
                const m = (l + r) >> 1;
                build(idx * 2, l, m);
                build(idx * 2 + 1, m, r);
            }
        }
        build(1, 0, 8);

        function lineText({ a, b }) {
            if (a === 0) return `${b}`;
            let s = a === 1 ? 'x' : a === -1 ? '-x' : `${a}x`;
            if (b > 0) s += ` + ${b}`;
            else if (b < 0) s += ` - ${-b}`;
            return s;
        }

        function views() {
            const tree = { type: 'tree', name: 'Li Chao 木 (下は区間)', nodes: [] };
            for (let k = 1; k <= 15; k++) {
                const l = lArr[k], r = rArr[k];
                const line = nodes[k] ? lineText(nodes[k]) : '空';
                let state = '';
                if (nodes[k]) state += 'active';
                if (k === curNode) state = state ? state + ' cur' : 'cur';
                if (doneSet.has(k)) state = state ? state + ' done' : 'done';
                tree.nodes.push({
                    parent: k === 1 ? -1 : Math.floor(k / 2) - 1,
                    label: line,
                    sub: `[${l}, ${r})`,
                    state: state.trim(),
                });
            }

            const plane = { type: 'plane', name: 'グラフ', points: [], lines: [], fitLines: true };
            queryPoints.forEach(p => {
                plane.points.push({ x: p.x, y: p.y, state: 'done' });
            });
            addedLines.forEach(l => {
                plane.lines.push({
                    from: [0, l.a * 0 + l.b],
                    to: [7, l.a * 7 + l.b],
                    state: l === curLine ? 'active' : '',
                });
            });

            const list = {
                type: 'list',
                name: '答え',
                items: answers.map(v => ({
                    v: v !== null ? v : null,
                    state: 'done',
                    label: v !== null ? `${v}` : 'なし',
                })),
                vertical: true,
            };

            return [tree, plane, list];
        }

        function stepRec(keys, msg) {
            step(keys, msg, views());
        }

        function addRec(a, b, idx, l, r) {
            if (!nodes[idx]) {
                curNode = idx;
                nodes[idx] = { a, b };
                stepRec(['mid'], `頂点 ${idx} は空なので、${lineText({ a, b })} を置く。`);
                curNode = 0;
                return;
            }
            const g = nodes[idx];
            const m = (l + r) >> 1;
            curNode = idx;
            const f_m = a * m + b;
            const g_m = g.a * m + g.b;
            const head = `頂点 ${idx} [${l}, ${r}): x = ${m} で ${lineText({ a, b })} は ${f_m}、${lineText(g)} は ${g_m}。`;

            let fLine = { a, b };
            let gLine = { a: g.a, b: g.b };
            if (f_m < g_m) {
                nodes[idx] = fLine;
                fLine = gLine;
                gLine = nodes[idx];
            }

            const f_l = fLine.a * l + fLine.b;
            const g_l = gLine.a * l + gLine.b;
            const f_r = fLine.a * (r - 1) + fLine.b;
            const g_r = gLine.a * (r - 1) + gLine.b;

            if (r - l === 1) {
                stepRec(['mid', 'side'], head + `${lineText(gLine)} を残し、${lineText(fLine)} は捨てる。`);
            } else if (f_l < g_l) {
                stepRec(['mid', 'side'], head + `${lineText(gLine)} を残し、${lineText(fLine)} を左の子へ進める。`);
                addRec(fLine.a, fLine.b, idx * 2, l, m);
            } else if (f_r < g_r) {
                stepRec(['mid', 'side'], head + `${lineText(gLine)} を残し、${lineText(fLine)} を右の子へ進める。`);
                addRec(fLine.a, fLine.b, idx * 2 + 1, m, r);
            } else {
                stepRec(['mid', 'side'], head + `${lineText(gLine)} を残し、${lineText(fLine)} は捨てる。`);
            }
            curNode = 0;
        }

        function query(x) {
            curNode = 0;
            doneSet = new Set();
            let idx = 1, l = 0, r = 8;
            const vals = [];
            let minVal = Infinity;
            while (true) {
                doneSet.add(idx);
                if (nodes[idx]) {
                    const v = nodes[idx].a * x + nodes[idx].b;
                    vals.push(v);
                    minVal = Math.min(minVal, v);
                }
                if (r - l === 1) break;
                const m = (l + r) >> 1;
                if (x < m) {
                    idx = idx * 2; r = m;
                } else {
                    idx = idx * 2 + 1; l = m;
                }
            }
            const ans = minVal === Infinity ? null : minVal;
            answers.push(ans);
            if (ans !== null) queryPoints.push({ x, y: ans });
            const msg = ans === null ?
                `x = ${x}: まだ直線がない。` :
                `x = ${x}: 通った頂点の直線の値は ${vals.join(', ')}。最小値は ${ans}。`;
            stepRec(['query'], msg);
            curNode = 0;
            return ans;
        }

        queries.forEach(q => {
            doneSet = new Set();
            curLine = null;
            if (q.kind === 'add') {
                curLine = { a: q.args[0], b: q.args[1] };
                addedLines.push(curLine);
                stepRec(['add'], `直線 ${lineText(curLine)} を加える。`);
                addRec(q.args[0], q.args[1], 1, 0, 8);
            } else {
                query(q.args[0]);
            }
        });

        return answers;
    },
});
