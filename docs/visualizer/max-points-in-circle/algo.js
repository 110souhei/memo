Viz.define({
    inputHelp:
        '1 行目に半径 r （整数 1〜10）のみ、続けて点「x y」を 1 行ずつ (0〜20)。点は 1〜12 個、同一の点は一度だけ書く。',

    presets: [
        {
            name: '基本の例',
            text:
                '4\n' +
                '2 3\n' +
                '5 5\n' +
                '6 2\n' +
                '8 7\n' +
                '12 4\n' +
                '14 9\n' +
                '3 12\n' +
                '16 15',
        },
        {
            name: '一直線',
            text:
                '3\n' +
                '0 0\n' +
                '2 0\n' +
                '4 0\n' +
                '6 0\n' +
                '8 0\n' +
                '10 0',
        },
        {
            name: '離れた点',
            text: '1\n0 0\n10 10\n20 0',
        },
    ],

    random() {
        const r = Viz.rand(2, 5);
        const points = [];
        while (points.length < 8) {
            const x = Viz.rand(0, 20);
            const y = Viz.rand(0, 20);
            if (points.some((p) => p[0] === x && p[1] === y)) continue;
            points.push([x, y]);
        }
        return r + '\n' + points.map((p) => p.join(' ')).join('\n');
    },

    parse(text) {
        const lines = text.trim().split('\n').map((l) => l.trim()).filter((l) => l.length);
        if (!lines.length) throw Viz.fail('半径 r を入力してください。');
        const r = parseInt(lines[0], 10);
        if (!Number.isInteger(r) || r < 1 || r > 10)
            throw Viz.fail('半径 r は 1〜10 の整数でなければいけません。');
        const points = [];
        const used = new Set();
        for (let i = 1; i < lines.length; i++) {
            const [xStr, yStr] = lines[i].split(/\s+/);
            const x = parseInt(xStr, 10);
            const y = parseInt(yStr, 10);
            if (![x, y].every((v) => Number.isInteger(v) && v >= 0 && v <= 20))
                throw Viz.fail('座標は 0〜20 の整数でなければいけません。');
            const key = `${x},${y}`;
            if (used.has(key)) throw Viz.fail('同じ点が重複しています。');
            used.add(key);
            points.push([x, y]);
        }
        if (points.length < 1 || points.length > 12)
            throw Viz.fail('点は 1〜12 個でなければいけません。');
        return { r, points };
    },

    run({ r, points }, step) {
        const n = points.length;
        const pi2 = Math.PI * 2;
        let ans = 0;
        let pIndex = -1;
        let active = [];
        let doneIndices = [];
        let circleGeom = null;
        let polygonData = null;

        function views() {
            const planePoints = points.map((p, i) => ({
                x: p[0],
                y: p[1],
                label: i,
                state:
                    i === pIndex
                        ? 'cur'
                        : doneIndices.includes(i)
                        ? 'done'
                        : active.includes(i)
                        ? 'active'
                        : '',
            }));
            const circles = polygonData ? [{ x: polygonData.x, y: polygonData.y, r, state: 'done' }] : [];
            return [
                {
                    type: 'plane',
                    name: '平面',
                    points: planePoints,
                    circles,
                },
                {
                    type: 'list',
                    name: '答え',
                    items: [{ v: ans, state: 'done' }],
                },
            ];
        }

        step([], `半径 ${r} の円に入る点の最大数を求める。`, views());

        for (let i = 0; i < n; i++) {
            pIndex = i;
            active = [];
            doneIndices = [];
            circleGeom = null;
            polygonData = null;

            const twoR = 2 * r;
            for (let j = 0; j < n; j++) {
                if (j === i) continue;
                const dx = points[j][0] - points[i][0];
                const dy = points[j][1] - points[i][1];
                const d = Math.hypot(dx, dy);
                if (d <= twoR + 1e-9) active.push(j);
            }
            step(
                ['center', 'interval'],
                `点 ${i} を円周の上に置く。距離 ${twoR} 以内のほかの点は ${active.length} 個。`,
                views()
            );

            const events = [];
            for (const j of active) {
                const dx = points[j][0] - points[i][0];
                const dy = points[j][1] - points[i][1];
                const d = Math.hypot(dx, dy);
                const angle = Math.atan2(dy, dx);
                const half = Math.acos(Math.min(1, d / (2 * r)));
                events.push({ angle: angle - half, type: 1 });
                events.push({ angle: angle + half, type: -1 });
            }
            const dupEvents = events.map((e) => ({
                angle: e.angle + pi2,
                type: e.type,
            }));
            const allEvents = events.concat(dupEvents);
            allEvents.sort((a, b) => {
                if (a.angle === b.angle) return b.type - a.type; // entry before exit
                return a.angle - b.angle;
            });

            let curCnt = 0;
            let bestCnt = 0;
            let bestAngle = 0;
            for (const ev of allEvents) {
                curCnt += ev.type;
                if (curCnt > bestCnt) {
                    bestCnt = curCnt;
                    bestAngle = ev.angle;
                }
            }


            const theta =
                ((bestAngle % pi2) + pi2) % pi2;
            const cx = points[i][0] + r * Math.cos(theta);
            const cy = points[i][1] + r * Math.sin(theta);
            circleGeom = { x: cx, y: cy };

            polygonData = { x: cx, y: cy };

            doneIndices = [];
            for (let j = 0; j < n; j++) {
                const d2 =
                    (points[j][0] - cx) ** 2 + (points[j][1] - cy) ** 2;
                if (d2 <= r * r + 1e-9) doneIndices.push(j);
            }

            const sweepMsg = `角度を掃引すると、ほかの点は最大で ${bestCnt} 個同時に入る。点 ${i} と合わせて ${bestCnt + 1} 個。`;
            if (bestCnt + 1 > ans) {
                ans = bestCnt + 1;
                step(['sweep', 'best'], sweepMsg + '答えを更新する。', views());
            } else {
                step(['sweep'], sweepMsg, views());
            }
        }

        step(['end'], `答えは ${ans} 個。`, views());
        return ans;
    },
});
