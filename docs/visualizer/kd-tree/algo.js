Viz.define({
    inputHelp: '点「x y」を 1 行ずつ (10 個まで、0〜20)。問い合わせは「count x1 y1 x2 y2」(長方形 x1 ≦ x ≦ x2、y1 ≦ y ≦ y2 の中の点の個数)。',
    presets: [
        {
            name: '基本の例',
            text:
                '2 3\n5 4\n9 6\n4 7\n8 1\n7 2\n12 9\n15 5\ncount 3 1 9 6\ncount 0 0 20 20\ncount 10 4 16 10',
        },
        {
            name: '一列',
            text: '1 5\n3 5\n5 5\n7 5\n9 5\ncount 2 0 6 10',
        },
        {
            name: '重ならない',
            text: '2 2\n18 18\n3 17\ncount 8 8 12 10',
        },
    ],
    random() {
        const n = Viz.rand(1, 10);
        const lines = [];
        for (let i = 0; i < n; i++) {
            const x = Viz.rand(0, 20);
            const y = Viz.rand(0, 20);
            lines.push(`${x} ${y}`);
        }
        const q = Viz.rand(1, 4);
        for (let i = 0; i < q; i++) {
            const x1 = Viz.rand(0, 20);
            const y1 = Viz.rand(0, 20);
            const x2 = Viz.rand(x1, 20);
            const y2 = Viz.rand(y1, 20);
            lines.push(`count ${x1} ${y1} ${x2} ${y2}`);
        }
        return lines.join('\n');
    },
    parse(text) {
        const points = [];
        const queries = [];
        const lines = text
            .split('\n')
            .map((l) => l.trim())
            .filter((l) => l);
        for (const line of lines) {
            const parts = line.split(/\s+/);
            if (parts[0] === 'count') {
                if (parts.length !== 5)
                    Viz.fail('count 行は「count x1 y1 x2 y2」形式で入力してください');
                const [x1, y1, x2, y2] = parts.slice(1).map(Number);
                if ([x1, y1, x2, y2].some((v) => isNaN(v)))
                    Viz.fail('数値が正しくありません');
                if (
                    x1 < 0 ||
                    x1 > 20 ||
                    y1 < 0 ||
                    y1 > 20 ||
                    x2 < 0 ||
                    x2 > 20 ||
                    y2 < 0 ||
                    y2 > 20
                )
                    Viz.fail('座標は 0 から 20 までの整数で入力してください');
                if (x1 > x2 || y1 > y2)
                    Viz.fail('x1 は x2 未満、y1 は y2 未満で入力してください');
                queries.push([x1, y1, x2, y2]);
            } else {
                if (parts.length !== 2)
                    Viz.fail('点行は「x y」形式で入力してください');
                const [x, y] = parts.map(Number);
                if ([x, y].some((v) => isNaN(v)))
                    Viz.fail('座標が正しくありません');
                if (x < 0 || x > 20 || y < 0 || y > 20)
                    Viz.fail('座標は 0 から 20 までの整数で入力してください');
                points.push([x, y]);
            }
        }
        if (points.length < 1 || points.length > 10)
            Viz.fail('点は 1 から 10 個の範囲で入力してください');
        if (queries.length < 1 || queries.length > 4)
            Viz.fail('問い合わせは 1 から 4 個の範囲で入力してください');
        return { points, queries };
    },
    run({ points, queries }, step) {
        /*------------------------*
         *  Build kd-tree         *
         *------------------------*/
        const pointsGlobal = points.map((p, i) => ({
            index: i,
            x: p[0],
            y: p[1],
        }));
        const nodes = []; // preorder
        // Build function
        function build(indices, depth, parentId = -1) {
            if (indices.length === 0) return -1;
            const cmp = (a, b) => {
                const pa = pointsGlobal[a];
                const pb = pointsGlobal[b];
                if (depth % 2 === 0) {
                    if (pa.x !== pb.x) return pa.x - pb.x;
                    if (pa.y !== pb.y) return pa.y - pb.y;
                } else {
                    if (pa.y !== pb.y) return pa.y - pb.y;
                    if (pa.x !== pb.x) return pa.x - pb.x;
                }
                return a - b;
            };
            const sorted = [...indices].sort(cmp);
            const mid = Math.floor(sorted.length / 2);
            const nodeId = nodes.length;
            const node = {
                id: nodeId,
                pointIndex: sorted[mid],
                point: pointsGlobal[sorted[mid]],
                axis: depth % 2 === 0 ? 'x' : 'y',
                left: -1,
                right: -1,
                rect: [],
                size: 0,
                pointsList: [],
                parent: parentId,
            };
            nodes.push(node);
            const leftIds = sorted.slice(0, mid);
            const rightIds = sorted.slice(mid + 1);
            node.left = build(leftIds, depth + 1, nodeId);
            node.right = build(rightIds, depth + 1, nodeId);
            const xs = indices.map((i) => pointsGlobal[i].x);
            const ys = indices.map((i) => pointsGlobal[i].y);
            const xmin = Math.min(...xs),
                xmax = Math.max(...xs),
                ymin = Math.min(...ys),
                ymax = Math.max(...ys);
            node.rect = [xmin, xmax, ymin, ymax];
            node.size = indices.length;
            node.pointsList = [...indices];
            return nodeId;
        }
        build(pointsGlobal.map((_, i) => i), 0);
        /*------------------------*
         *  Prepare global state  *
         *------------------------*/
        let currentNodeId = null;
        let currentQuery = null;
        const answersList = [];
        const countedSet = new Set();
        // View builder
        function views() {
            const planePoints = pointsGlobal.map((p, idx) => {
                const st = [];
                if (countedSet.has(idx)) st.push('done');
                else if (
                    currentNodeId !== null &&
                    nodes[currentNodeId].pointsList.includes(idx)
                )
                    st.push('active');
                if (
                    currentNodeId !== null &&
                    nodes[currentNodeId].pointIndex === idx
                )
                    st.push('cur');
                return {
                    x: p.x,
                    y: p.y,
                    label: idx,
                    state: st.join(' '),
                    group: 0,
                };
            });
            const planePolygons = [];
            if (currentQuery) {
                planePolygons.push({
                    points: [
                        [currentQuery.x1, currentQuery.y1],
                        [currentQuery.x2, currentQuery.y1],
                        [currentQuery.x2, currentQuery.y2],
                        [currentQuery.x1, currentQuery.y2],
                    ],
                    state: 'range',
                    group: 0,
                });
                if (currentNodeId !== null) {
                    const r = nodes[currentNodeId].rect;
                    planePolygons.push({
                        points: [
                            [r[0], r[2]],
                            [r[1], r[2]],
                            [r[1], r[3]],
                            [r[0], r[3]],
                        ],
                        state: 'active',
                        group: 0,
                    });
                }
            }
            const treeNodes = nodes.map((n) => {
                const st = [];
                if (n.state === 'done') st.push('done');
                else if (n.state === 'off') st.push('off');
                if (n.id === currentNodeId) st.push('cur');
                return {
                    parent: n.parent,
                    label: n.pointIndex,
                    sub: n.axis,
                    state: st.join(' '),
                    group: 0,
                };
            });
            const listItems = answersList.map((v) => ({
                v,
                state: 'done',
                group: 0,
            }));
            return [
                {
                    type: 'plane',
                    name: '平面',
                    points: planePoints,
                    polygons: planePolygons,
                },
                { type: 'tree', name: 'kd 木', nodes: treeNodes },
                { type: 'list', name: '答え', items: listItems },
            ];
        }
        /*------------------------*
         *  Build steps           *
         *------------------------*/
        for (const n of nodes) {
            step(
                ['build', 'split'],
                `点 ${n.pointIndex} (${n.point.x}, ${n.point.y}) で ${n.axis} を分ける。`,
                views()
            );
        }
        /*------------------------*
         *  Query processing      *
         *------------------------*/
        for (const [x1, y1, x2, y2] of queries) {
            // Reset state for each query
            nodes.forEach((n) => (n.state = ''));
            countedSet.clear();
            currentQuery = { x1, y1, x2, y2 };
            let curAnswer = 0;
            step(
                ['query'],
                `長方形 ${x1} ≦ x ≦ ${x2}、${y1} ≦ y ≦ ${y2} の中の点を数える。`,
                views()
            );
            // Traversal
            function traverse(nodeId) {
                const node = nodes[nodeId];
                currentNodeId = nodeId;
                const [xmin, xmax, ymin, ymax] = node.rect;
                if (
                    xmax < currentQuery.x1 ||
                    xmin > currentQuery.x2 ||
                    ymax < currentQuery.y1 ||
                    ymin > currentQuery.y2
                ) {
                    if (node.state !== 'done' && node.state !== 'off') node.state = 'off';
                    step(
                        ['out'],
                        `頂点 (点 ${node.pointIndex}) の長方形は重ならないので飛ばす。`,
                        views()
                    );
                    currentNodeId = null;
                    return;
                }
                if (
                    xmin >= currentQuery.x1 &&
                    xmax <= currentQuery.x2 &&
                    ymin >= currentQuery.y1 &&
                    ymax <= currentQuery.y2
                ) {
                    if (node.state !== 'done') {
                        node.state = 'done';
                        curAnswer += node.size;
                        node.pointsList.forEach((idx) => countedSet.add(idx));
                        step(
                            ['in'],
                            `頂点 (点 ${node.pointIndex}) の長方形は全部入るので、${node.size} 個をまとめて数える。合計 ${curAnswer}。`,
                            views()
                        );
                    } else {
                        // already done, just show state
                        step(
                            ['in'],
                            `頂点 (点 ${node.pointIndex}) の長方形は全部入るので、${node.size} 個をまとめて数える。合計 ${curAnswer}。`,
                            views()
                        );
                    }
                    currentNodeId = null;
                    return;
                }
                // partial
                const { x, y } = node.point;
                const pointIndex = node.pointIndex;
                const pointInside =
                    x >= currentQuery.x1 &&
                    x <= currentQuery.x2 &&
                    y >= currentQuery.y1 &&
                    y <= currentQuery.y2;
                let insideText = pointInside ? '入る' : '入らない';
                if (pointInside && !countedSet.has(pointIndex)) {
                    curAnswer += 1;
                    countedSet.add(pointIndex);
                }
                step(
                    ['part'],
                    `点 ${pointIndex} (${x}, ${y}) は${insideText}。左右の子を調べる。`,
                    views()
                );
                if (node.left !== -1) traverse(node.left);
                if (node.right !== -1) traverse(node.right);
                currentNodeId = null;
            }
            if (nodes[0]) traverse(0); // root
            answersList.push(curAnswer);
            step(['query'], `答えは ${curAnswer} 個。`, views());
        }
        return answersList;
    },
});
