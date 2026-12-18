Viz.define({
    inputHelp: '1 行に 2 本の線分 AB と CD を「ax ay bx by cx cy dx dy」の形で書く (4 組まで、-10〜10)。',
    presets: [
        {
            name: '基本の例',
            text: [
                '0 0 6 6 0 6 6 0',
                '0 0 2 2 3 3 5 1',
                '0 0 4 0 2 0 6 0',
                '-4 2 4 2 0 2 0 -3',
            ].join('\n'),
        },
        {
            name: '端で触れる',
            text: [
                '0 0 4 4 4 4 8 0',
                '0 0 4 0 5 0 8 0',
            ].join('\n'),
        },
        {
            name: '平行',
            text: [
                '0 0 6 0 0 2 6 2',
                '0 0 2 0 3 0 5 0',
            ].join('\n'),
        },
    ],

    random() {
        const pairs = [];
        for (let i = 0; i < 3; i++) {
            let a, b, c, d;
            do {
                a = [Viz.rand(-6, 6), Viz.rand(-6, 6)];
                b = [Viz.rand(-6, 6), Viz.rand(-6, 6)];
                c = [Viz.rand(-6, 6), Viz.rand(-6, 6)];
                d = [Viz.rand(-6, 6), Viz.rand(-6, 6)];
            } while (a[0] === b[0] && a[1] === b[1] || c[0] === d[0] && c[1] === d[1]);
            pairs.push([...a, ...b, ...c, ...d]);
        }
        return pairs.map(p => p.join(' ')).join('\n');
    },

    parse(text) {
        const lines = text.trim().split('\n').filter(l => l.trim());
        if (lines.length < 1 || lines.length > 4) {
            Viz.fail('行数は 1〜4 行にしてください');
        }
        const res = [];
        for (let i = 0; i < lines.length; i++) {
            const nums = lines[i].trim().split(/\s+/).map(Number);
            if (nums.length !== 8) {
                Viz.fail(`組 ${i + 1} は 8 個の整数を入力してください`);
            }
            for (const v of nums) {
                if (!Number.isFinite(v) || v < -10 || v > 10) {
                    Viz.fail(`組 ${i + 1} は座標が -10〜10 である必要があります`);
                }
            }
            const [ax, ay, bx, by, cx, cy, dx, dy] = nums;
            if (ax === bx && ay === by) {
                Viz.fail(`組 ${i + 1} の AB は同じ点にならないでください`);
            }
            if (cx === dx && cy === dy) {
                Viz.fail(`組 ${i + 1} の CD は同じ点にならないでください`);
            }
            res.push([[ax, ay], [bx, by], [cx, cy], [dx, dy]]);
        }
        return res;
    },

    run(input, step) {
        const cross = (ax, ay, bx, by) => ax * by - ay * bx;
        const side = v => (v > 0 ? '左' : v < 0 ? '右' : '直線の上');
        const overlap = (p1, p2, q1, q2) => {
            const [ax, ay] = p1;
            const [bx, by] = p2;
            const [cx, cy] = q1;
            const [dx, dy] = q2;
            const overlapX = Math.max(Math.min(ax, bx), Math.min(cx, dx)) <= Math.min(Math.max(ax, bx), Math.max(cx, dx));
            const overlapY = Math.max(Math.min(ay, by), Math.min(cy, dy)) <= Math.min(Math.max(ay, by), Math.max(cy, dy));
            return overlapX && overlapY;
        };

        const d1s = Array(input.length).fill(null);
        const d2s = Array(input.length).fill(null);
        const d3s = Array(input.length).fill(null);
        const d4s = Array(input.length).fill(null);
        const ans = Array(input.length).fill(null);

        function views(k) {
            const pair = input[k];
            const [[ax, ay], [bx, by], [cx, cy], [dx, dy]] = pair;
            const plane = {
                type: 'plane',
                name: '平面',
                points: [
                    { x: ax, y: ay, label: 'A', state: 'active', group: 0 },
                    { x: bx, y: by, label: 'B', state: 'active', group: 0 },
                    { x: cx, y: cy, label: 'C', state: 'done', group: 0 },
                    { x: dx, y: dy, label: 'D', state: 'done', group: 0 },
                ],
                lines: [
                    { from: [ax, ay], to: [bx, by], state: 'active', group: 0 },
                    { from: [cx, cy], to: [dx, dy], state: 'done', group: 0 },
                ],
            };
            const table = {
                type: 'table',
                name: '外積',
                head: ['d1', 'd2', 'd3', 'd4'],
                rows: [{ name: '', cells: [d1s[k], d2s[k], d3s[k], d4s[k]] }],
            };
            const items = [];
            for (let i = 0; i < ans.length; i++) {
                const b = ans[i];
                if (b !== null) {
                    items.push({ v: b ? 'はい' : 'いいえ', state: 'done', group: 0 });
                }
            }
            const list = { type: 'list', name: '答え', items, vertical: true };
            return [plane, table, list];
        }


        for (let k = 0; k < input.length; k++) {
            const pair = input[k];
            const [[ax, ay], [bx, by], [cx, cy], [dx, dy]] = pair;

            const d1 = cross(bx - ax, by - ay, cx - ax, cy - ay);
            const d2 = cross(bx - ax, by - ay, dx - ax, dy - ay);
            d1s[k] = d1;
            d2s[k] = d2;
            step(['ab'], `組 ${k + 1}: AB から見ると、C は${side(d1)}、D は${side(d2)} (外積 ${d1} と ${d2})。`, views(k));

            const d3 = cross(dx - cx, dy - cy, ax - cx, ay - cy);
            const d4 = cross(dx - cx, dy - cy, bx - cx, by - cy);
            d3s[k] = d3;
            d4s[k] = d4;
            step(['cd'], `CD から見ると、A は${side(d3)}、B は${side(d4)} (外積 ${d3} と ${d4})。`, views(k));

            if (d1 === 0 && d2 === 0 && d3 === 0 && d4 === 0) {
                const intersect = overlap([ax, ay], [bx, by], [cx, cy], [dx, dy]);
                ans[k] = intersect;
                step(['line'], `4 つとも 0 で、同じ直線の上にある。x と y の範囲が${intersect ? '重なるので交わる' : '重ならないので交わらない'}。`, views(k));
            } else {
                const intersect = (d1 * d2 <= 0) && (d3 * d4 <= 0);
                ans[k] = intersect;
                step(['sign'], `d1 d2 = ${d1 * d2}、d3 d4 = ${d3 * d4} なので、${intersect ? '交わる' : '交わらない'}。`, views(k));
            }
        }

        return ans;
    },
});
