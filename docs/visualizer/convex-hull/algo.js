Viz.define({
    inputHelp: '1 行に 1 点「x y」を整数で書く。−50≦x, y≦50、3 点以上必要。',
    presets: [
        {
            name: '基本の例',
            text: `-40 -10
-30 20
-22 -25
-15 5
-8 -32
-5 28
2 -5
8 12
15 -28
20 25
28 -8
38 8`
        },
        {
            name: '一直線に並ぶ点を含む',
            text: `0 0
10 0
20 0
30 0
30 10
30 20
20 20
10 20
0 20
0 10
15 10`
        },
        {
            name: '三角形と内側の点',
            text: `-40 -30
40 -30
0 35
-5 -10
8 -15
0 5
-12 -20`
        },
    ],
    random() {
        const pts = new Set();
        while (pts.size < 12) {
            const x = Viz.rand(-45, 45);
            const y = Viz.rand(-45, 45);
            pts.add(`${x},${y}`);
        }
        return Array.from(pts).map(p => p.replace(',', ' ')).join('\n');
    },
    parse(text) {
        const pts = Viz.parsePoints(text, { min: 3, max: 24, lo: -50, hi: 50 });
        const uniq = {};
        const uniqPts = [];
        for (const p of pts) {
            const key = `${p[0]},${p[1]}`;
            if (!uniq[key]) {
                uniq[key] = true;
                uniqPts.push(p);
            }
        }
        if (uniqPts.length < 3) Viz.fail('異なる点を 3 個以上書いてください');
        return uniqPts;
    },
    run(points, step) {
        const sortedPoints = points.map((pt, idx) => ({ pt, idx }))
            .sort((a, b) => a.pt[0] === b.pt[0] ? a.pt[1] - b.pt[1] : a.pt[0] - b.pt[0]);

        function cross(a, b, c) {
            const [ax, ay] = a.pt, [bx, by] = b.pt, [cx, cy] = c.pt;
            return (bx - ax) * (cy - ay) - (by - ay) * (cx - ax);
        }

        const N = sortedPoints.length;
        let H = [];                    // スタック (並べ替えたあとの番号)
        const removed = new Set();     // 捨てた点
        let cur = -1;                  // いま加える点
        let altLines = [];             // 調べている角
        let bad = -1;                  // これから捨てる点
        let finished = false;          // 完成したら多角形で描く

        function views() {
            const sortedLocal = sortedPoints;

            const pointsView = sortedLocal.map((s, i) => {
                let state = '';
                if (i === bad) state = 'range';
                else if (H.includes(i)) state = 'done';
                else if (removed.has(i)) state = 'off';
                if (i === cur) state += state ? ' cur' : 'cur';
                return {
                    x: s.pt[0],
                    y: s.pt[1],
                    label: i,
                    state: state.trim(),
                    group: 0
                };
            });

            const lines = [];
            for (let i = 0; i + 1 < H.length && !finished; i++) {
                const a = sortedLocal[H[i]].pt;
                const b = sortedLocal[H[i + 1]].pt;
                lines.push({ from: a, to: b, state: 'use', group: 0 });
            }
            for (const [a, b] of altLines) {
                lines.push({ from: a, to: b, state: 'alt', group: 0 });
            }

            const polygons = finished ? [{
                points: H.map(i => sortedLocal[i].pt),
                state: 'done',
                group: 0
            }] : [];

            return [
                {
                    type: 'plane',
                    name: '点と凸包',
                    points: pointsView,
                    lines,
                    polygons
                },
                {
                    type: 'list',
                    name: 'H (右が末尾)',
                    items: H
                }
            ];
        }

        step([], `${N} 個の点。`, views());
        step(['sort', 'start'], 'x 座標の小さい順に 0 から番号を付ける。H は空。', views());

        // 下側
        for (let i = 0; i < N; i++) {
            cur = i;
            while (H.length >= 2) {
                const aIdx = H[H.length - 2];
                const bIdx = H[H.length - 1];
                const crossVal = cross(sortedPoints[aIdx], sortedPoints[bIdx], sortedPoints[i]);
                if (crossVal <= 0) {
                    bad = bIdx;
                    altLines = [
                        [sortedPoints[aIdx].pt, sortedPoints[bIdx].pt],
                        [sortedPoints[bIdx].pt, sortedPoints[i].pt]
                    ];
                    step(['pop'], `${aIdx} → ${bIdx} → ${i} は左に曲がらない (外積 = ${crossVal})。点 ${bIdx} を捨てる。`, views());
                    H.pop();
                    removed.add(bIdx);
                    altLines = [];
                    bad = -1;
                } else {
                    break;
                }
            }
            H.push(i);
            altLines = [];
            step(['add'], `点 ${i} を H に積む。`, views());
        }

        const lowerSize = H.length;
        cur = -1;
        step(['turn'], '下側ができた。今度は右端から左へなぞって上側を作る。', views());

        // 上側
        for (let i = N - 2; i >= 0; i--) {
            cur = i;
            while (H.length > lowerSize) {
                const aIdx = H[H.length - 2];
                const bIdx = H[H.length - 1];
                const crossVal = cross(sortedPoints[aIdx], sortedPoints[bIdx], sortedPoints[i]);
                if (crossVal <= 0) {
                    bad = bIdx;
                    altLines = [
                        [sortedPoints[aIdx].pt, sortedPoints[bIdx].pt],
                        [sortedPoints[bIdx].pt, sortedPoints[i].pt]
                    ];
                    step(['pop'], `${aIdx} → ${bIdx} → ${i} は左に曲がらない (外積 = ${crossVal})。点 ${bIdx} を捨てる。`, views());
                    H.pop();
                    removed.add(bIdx);
                    altLines = [];
                    bad = -1;
                } else {
                    break;
                }
            }
            H.push(i);
            altLines = [];
            step(['add'], `点 ${i} を H に積む。`, views());
        }

        // 最後の点は最初の点と同じなので除く
        H.pop();
        finished = true;
        cur = -1;
        step(['end'], `左端に戻ったので完成。凸包の頂点は ${H.length} 個。`, views());

        return H.map(i => sortedPoints[i].pt);
    }
});
