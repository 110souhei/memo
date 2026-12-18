Viz.define({
    inputHelp: '点を 1 行に 1 つずつ「x y」で書く (0〜50 の整数、10 個まで)。書いた順に加える。',
    presets: [
        {
            name: '基本の例',
            text: `20 20
30 25
12 30
40 12
25 40
8 10
35 35`,
        },
        {
            name: '2 点で決まる',
            text: `10 25
40 25
25 30
20 18
30 22`,
        },
        {
            name: '一直線',
            text: `5 5
15 15
25 25
45 45
35 35`,
        },
    ],
    random() {
        const n = Viz.rand(1, 10);
        const set = new Set();
        const lines = [];
        while (lines.length < n) {
            const x = Viz.rand(0, 50);
            const y = Viz.rand(0, 50);
            const key = `${x},${y}`;
            if (!set.has(key)) {
                set.add(key);
                lines.push(`${x} ${y}`);
            }
        }
        return lines.join('\n');
    },
    parse(text) {
        const pts = Viz.parsePoints(text, { min: 1, max: 10, lo: 0, hi: 50 });
        const uniq = new Set();
        const res = [];
        for (const p of pts) {
            const key = p[0] + ',' + p[1];
            if (!uniq.has(key)) {
                uniq.add(key);
                res.push(p);
            }
        }
        return res;
    },
    run(points, step) {
        const n = points.length;
        let center = [...points[0]];
        let r = 0;
        let circlePoints = [0];
        let cur = -1;
        let currentI = 0;

        const dist2 = (a, b) => (a[0] - b[0]) ** 2 + (a[1] - b[1]) ** 2;
        const dist = (a, b) => Math.hypot(a[0] - b[0], a[1] - b[1]);
        const mid = (a, b) => [(a[0] + b[0]) / 2, (a[1] + b[1]) / 2];

        function circleThrough3(a, b, c) {
            const [x1, y1] = a, [x2, y2] = b, [x3, y3] = c;
            const d = 2 * (x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2));
            if (Math.abs(d) < 1e-9) {
                const d12 = dist2(a, b), d13 = dist2(a, c), d23 = dist2(b, c);
                if (d12 >= d13 && d12 >= d23) return { center: mid(a, b), r: Math.sqrt(d12) / 2 };
                if (d13 >= d12 && d13 >= d23) return { center: mid(a, c), r: Math.sqrt(d13) / 2 };
                return { center: mid(b, c), r: Math.sqrt(d23) / 2 };
            }
            const ux = ((x1 ** 2 + y1 ** 2) * (y2 - y3) + (x2 ** 2 + y2 ** 2) * (y3 - y1) + (x3 ** 2 + y3 ** 2) * (y1 - y2)) / d;
            const uy = ((x1 ** 2 + y1 ** 2) * (x3 - x2) + (x2 ** 2 + y2 ** 2) * (x1 - x3) + (x3 ** 2 + y3 ** 2) * (x2 - x1)) / d;
            const rr = Math.hypot(ux - x1, uy - y1);
            return { center: [ux, uy], r: rr };
        }

        function isInside(idx) {
            return dist(center, points[idx]) <= r + 1e-7;
        }

        function views() {
            const planePoints = points.map((p, idx) => {
                let s = '';
                if (circlePoints.includes(idx)) s = 'done';
                else if (idx <= currentI) s = 'active';
                if (idx === cur) s = s ? s + ' cur' : 'cur';
                return { x: p[0], y: p[1], label: idx.toString(), state: s, group: 0 };
            });
            const circles = r > 0 ? [{ x: center[0], y: center[1], r, state: 'done', group: 0 }] : [];
            return [
                { type: 'plane', name: '平面', points: planePoints, circles },
                {
                    type: 'list',
                    name: '円を決める点',
                    items: circlePoints.map(v => ({ v, state: 'done' })),
                },
                {
                    type: 'list',
                    name: '半径',
                    items: [{ v: r.toFixed(3), state: 'done' }],
                },
            ];
        }

        // init
        step(['init'], '点 0 だけの円から始める。半径は 0。', views());

        for (let i = 1; i < n; i++) {
            currentI = i;
            cur = i;
            if (isInside(i)) {
                step(['in'], `点 ${i} は円の中。円は変わらない。`, views());
                continue;
            }

            // outside at i
            cur = i;
            center = [...points[i]];
            r = 0;
            circlePoints = [i];
            step(['one'], `点 ${i} は円の外。点 ${i} を通る円に作り直す。`, views());

            for (let j = 0; j < i; j++) {
                cur = j;
                if (isInside(j)) continue;
                // update circle to diameter i-j
                center = mid(points[i], points[j]);
                r = dist(points[i], points[j]) / 2;
                circlePoints = [i, j];
                step(['two'], `点 ${j} は外。点 ${i} と点 ${j} を直径の両端とする円にする。半径は ${r.toFixed(3)}。`, views());

                for (let k = 0; k < j; k++) {
                    cur = k;
                    if (isInside(k)) continue;
                    const { center: c, r: rr } = circleThrough3(points[i], points[j], points[k]);
                    center = c;
                    r = rr;
                    circlePoints = [i, j, k];
                    step(['three'], `点 ${k} は外。点 ${i}, ${j}, ${k} を通る円にする。半径は ${r.toFixed(3)}。`, views());
                }
            }
        }

        step(['end'], `最小包含円の半径は ${r.toFixed(3)}。`, views());
        return Number(r.toFixed(4));
    },
});
