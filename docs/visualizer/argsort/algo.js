Viz.define({
    inputHelp: '点「x y」を 1 行ずつ (10 個まで、-10〜10、原点以外) で入力し、空白区切りで受け取る。',
    presets: [
        {
            name: '基本の例',
            text: '6 5\n-7 3\n4 -6\n-5 -5\n2 8\n8 -2',
        },
        {
            name: '同じ向き',
            text: '2 1\n-3 4\n6 3\n4 2\n0 -5',
        },
        {
            name: '軸の上',
            text: '5 0\n0 6\n-7 0\n0 -4\n3 3',
        },
    ],
    random() {
        const n = 7;
        const set = new Set();
        const lines = [];
        while (set.size < n) {
            let x = Viz.rand(-9, 9);
            let y = Viz.rand(-9, 9);
            if (x === 0 && y === 0) continue;
            const key = `${x},${y}`;
            if (set.has(key)) continue;
            set.add(key);
            lines.push(`${x} ${y}`);
        }
        return lines.join('\n');
    },
    parse(text) {
        const points = Viz.parsePoints(text, { min: 1, max: 10, lo: -10, hi: 10 });
        for (const [x, y] of points) {
            if (x === 0 && y === 0) {
                Viz.fail('原点 (0, 0) には向きがないので、入れないでください');
            }
        }
        return points;
    },
    run(points, step) {
        const n = points.length;
        const half = points.map(([x, y]) => y > 0 || (y === 0 && x < 0) ? 1 : 0), word = ['下', '上'];
        const sorted = [];
        let a = -1, b = -1, put = -1, row = null;
        const views = () => [
            {
                type: 'plane', name: '点と向き',
                points: [{ x: 0, y: 0, label: 'O', state: '' }, ...points.map(([x, y], i) => ({
                    x, y, label: `${i}`, group: half[i], state: i === a ? 'range' : i === b ? 'done cur' : 'done',
                }))],
                lines: points.map((p, i) => ({ from: [0, 0], to: p, state: i === a ? 'alt' : i === b ? 'now' : '' })),
            },
            { type: 'list', name: '並べ終えた列', items: sorted.map(i => ({ v: i, state: i === a ? 'range' : i === put ? 'active' : '' })) },
            { type: 'table', name: '比べ方', head: ['a', 'b', 'a の半分', 'b の半分', 'cross(a, b)'], rows: [{ name: '値', cells: row || [null, null, null, null, null] }] },
        ];
        const side = h => points.map((_, i) => i).filter(i => half[i] === h).join(', ') || 'なし';
        step(['half'], `下半分は ${side(0)}、上半分は ${side(1)}。下半分が先になる。`, views());

        for (b = 0; b < n; b++) {
            let i = sorted.length;
            put = -1;
            for (; i > 0; i--) {
                a = sorted[i - 1];
                const [p, q] = [points[a], points[b]], c = p[0] * q[1] - p[1] * q[0], same = half[a] === half[b];
                row = [a, b, word[half[a]], word[half[b]], same ? c : null];
                const first = same ? c >= 0 : half[a] < half[b];
                step(['pick', same ? 'cross' : 'diff'], same
                    ? `点 ${a} と点 ${b}: 外積は ${c}。${c ? `点 ${first ? a : b} が先。` : '同じ向きなので、入力の順のまま。'}`
                    : `点 ${a} は${word[half[a]]}半分、点 ${b} は${word[half[b]]}半分。点 ${first ? a : b} が先。`, views());
                if (first) break;
            }
            a = -1;
            row = null;
            put = b;
            sorted.splice(i, 0, b);
            step(['pick'], b ? `点 ${b} を ${i + 1} 番目に入れる。` : `点 ${b} を列に入れる。`, views());
        }
        b = put = -1;
        step(['end'], `偏角の小さい順は ${sorted.join(', ')}。`, views());
        return sorted;
    },
});
