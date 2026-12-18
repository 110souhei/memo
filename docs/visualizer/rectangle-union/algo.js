Viz.define({
    // inputHelp: Must match the page file description exactly.
    inputHelp: '長方形「x1 y1 x2 y2」(左下と右上) を 1 行ずつ (6 個まで、0〜20) 。',
    presets: [
        {
            name: '基本の例',
            text: '1 1 8 6\n4 3 12 9\n10 1 15 4\n6 7 9 12'
        },
        {
            name: '入れ子',
            text: '2 2 16 14\n5 5 9 9\n10 4 14 8'
        },
        {
            name: '離れている',
            text: '0 0 3 3\n5 5 8 9\n12 0 16 2'
        }
    ],
    random() {
        const n = Viz.rand(1, 6);
        const lines = [];
        for (let i = 0; i < n; ++i) {
            const x1 = Viz.rand(0, 19);
            const x2 = Viz.rand(x1 + 1, 20);
            const y1 = Viz.rand(0, 19);
            const y2 = Viz.rand(y1 + 1, 20);
            lines.push(`${x1} ${y1} ${x2} ${y2}`);
        }
        return lines.join('\n');
    },

    parse(text) {
        const lines = text.split(/\r?\n/).map(s => s.trim()).filter(s => s.length);
        if (lines.length === 0 || lines.length > 6) {
            Viz.fail('長方形は 1 〜 6 行で指定してください。');
        }
        const rects = [];
        for (const line of lines) {
            const parts = line.split(/\s+/);
            if (parts.length !== 4) {
                Viz.fail('1 行に 4 つの整数を指定してください。');
            }
            const [x1, y1, x2, y2] = parts.map(Number);
            if (isNaN(x1) || isNaN(y1) || isNaN(x2) || isNaN(y2)) {
                Viz.fail('整数を入力してください。');
            }
            if (!(0 <= x1 && x1 < x2 && x2 <= 20 && 0 <= y1 && y1 < y2 && y2 <= 20)) {
                Viz.fail('0 ≦ x1 < x2 ≦ 20、0 ≦ y1 < y2 ≦ 20 を満たしてください。');
            }
            rects.push([x1, y1, x2, y2]);
        }
        return rects;
    },

    run(rects, step) {
        // y-coordinate compression
        const ys = Array.from(new Set(rects.flatMap(r => [r[1], r[3]]))).sort((a, b) => a - b);
        const m = ys.length;
        // Build event list
        const events = [];
        rects.forEach((r, i) => {
            events.push({ x: r[0], type: 1, y1: r[1], y2: r[3], i });
            events.push({ x: r[2], type: -1, y1: r[1], y2: r[3], i });
        });
        events.sort((a, b) => a.x !== b.x ? a.x - b.x : a.type - b.type);

        // Segment tree counts (intervals between ys)
        const cnt = Array(m - 1).fill(0);
        const len = ys.slice(1).map((y, k) => y - ys[k]);

        let total = 0;
        let L = 0;
        let prevX = events[0]?.x ?? 0;
        let curRect = null;

        // Tracks polygons that have been added to the area
        const donePolys = [];

        // Sweep line x coordinate for the current step
        let nowX = prevX;

        const recompute = () => {
            L = cnt.reduce((sum, c, k) => sum + (c > 0 ? len[k] : 0), 0);
        };

        // Build the same set of views at every step
        function views() {
            const rectPolys = rects.map((r, i) => ({
                points: [
                    [r[0], r[1]],
                    [r[0], r[3]],
                    [r[2], r[3]],
                    [r[2], r[1]]
                ],
                state: i === curRect ? 'active' : ''
            }));
            const donePolysView = donePolys.map(p => ({
                points: [
                    [p.x0, p.y0],
                    [p.x0, p.y1],
                    [p.x1, p.y1],
                    [p.x1, p.y0]
                ],
                state: 'done'
            }));
            const polygons = rectPolys.concat(donePolysView);
            const plane = {
                type: 'plane',
                name: '平面',
                polygons,
                lines: [{ from: [nowX, 0], to: [nowX, 20], state: 'now' }],
                points: []
            };
            const table = {
                type: 'table',
                name: '覆っている区間',
                head: ys.slice(0, -1).map((y, k) => `${y}-${ys[k+1]}`),
                rows: [{ name: 'cnt', cells: cnt.map((c, k) => c > 0 ? { v: c, state: 'active' } : c) }]
            };
            const list = {
                type: 'list',
                name: '面積',
                items: [{ v: total }],
                vertical: false
            };
            return [plane, table, list];
        }

        // initial state

        // events step
        nowX = prevX;
        step(['events'], `イベントを x の順に並べる。y 座標は ${ys.join(', ')}。`, views());

        for (const ev of events) {
            const delta = ev.x - prevX;
            if (delta > 0 && L > 0) {
                const area = L * delta;
                total += area;
                // add polygons for the covered intervals
                for (let k = 0; k < m - 1; ++k) {
                    if (cnt[k] > 0) {
                        donePolys.push({ x0: prevX, x1: ev.x, y0: ys[k], y1: ys[k+1] });
                    }
                }
                nowX = prevX;
                step(['strip'], `x = ${prevX} から ${ev.x} の帯: 覆われた長さ ${L} × 幅 ${delta} = ${area} を足して、面積は ${total}。`, views());
            }

            nowX = ev.x;
            curRect = ev.i;

            for (let k = 0; k < m - 1; ++k) {
                if (ys[k] >= ev.y1 && ys[k + 1] <= ev.y2) cnt[k] += ev.type;
            }

            recompute();
            step(['apply', 'len'], `x = ${ev.x}: 長方形 ${ev.i} の${ev.type === 1 ? '左端' : '右端'}。y = ${ev.y1}〜${ev.y2} の回数を ${ev.type === 1 ? '+1' : '-1'} する。覆われた長さは ${L}。`, views());
            curRect = null;
            prevX = ev.x;
        }

        step(['end'], `面積は ${total}。`, views());
        return total;
    }
});
