Viz.define({
    inputHelp: '1 行目に p (行、8 個まで)、2 行目に q (列、10 個まで)、3 行目に w (列ごとの重み)。A[i][j] = (p_i - q_j)² + w_j。p と q は小さい順。',
    presets: [
        {
            name: '基本の例',
            text: '1 4 6 9 12 15\n0 3 5 8 10 13 16\n4 1 6 0 5 2 7',
        },
        {
            name: '全部同じ重み',
            text: '0 2 4 6 8\n1 3 5 7 9\n0 0 0 0 0',
        },
        {
            name: '重みが偏る',
            text: '2 5 8 11\n0 4 8 12 16\n30 0 30 0 30',
        },
    ],
    random() {
        const lenP = 6;
        const lenQ = 8;
        const p = [...Array(lenP)].map(() => Viz.rand(0, 20)).sort((a, b) => a - b);
        const q = [...Array(lenQ)].map(() => Viz.rand(0, 20)).sort((a, b) => a - b);
        const w = [...Array(lenQ)].map(() => Viz.rand(0, 15));
        return `${p.join(' ')}\n${q.join(' ')}\n${w.join(' ')}`;
    },
    parse(text) {
        const lines = text.trimEnd().split('\n').map(s => s.trim());
        if (lines.length !== 3) Viz.fail('入力は 3 行にしてください');
        const p = Viz.parseArray(lines[0], { min: 1, max: 8, lo: 0, hi: 20 });
        if (!p.every((v, i) => i === 0 || p[i - 1] <= v)) Viz.fail('p は非減少にしてください');
        const q = Viz.parseArray(lines[1], { min: 1, max: 10, lo: 0, hi: 20 });
        if (!q.every((v, i) => i === 0 || q[i - 1] <= v)) Viz.fail('q は非減少にしてください');
        const w = Viz.parseArray(lines[2], { min: 1, max: 10, lo: 0, hi: 30 });
        if (w.length !== q.length) Viz.fail('w は q と同じ個数にしてください');
        return { p, q, w };
    },
    run({ p, q, w }, step) {
        const N = p.length, M = q.length;
        const A = Array.from({ length: N }, (_, i) =>
            Array.from({ length: M }, (_, j) => (p[i] - q[j]) ** 2 + w[j])
        );
        let cnt = 0;
        const argmin = Array(N).fill(null);
        let curRow = null, curCol = null, rangeL = 0, rangeR = 0;

        function views() {
            const tableRows = [];
            for (let i = 0; i < N; i++) {
                const cells = [];
                for (let j = 0; j < M; j++) {
                    const val = A[i][j];
                    let state = '';
                    if (curRow === i && curCol === j) {
                        state = 'cur';
                    } else if (argmin[i] !== null && j === argmin[i]) {
                        state = 'done';
                    } else if (curRow === i && j >= rangeL && j <= rangeR) {
                        state = 'range';
                    }
                    cells.push({ v: val, state });
                }
                tableRows.push({ name: `p = ${p[i]}`, cells });
            }
            return [
                {
                    type: 'table',
                    name: 'A[i][j] = (p_i - q_j)² + w_j',
                    head: q.map((v) => `q = ${v}`),
                    rows: tableRows,
                },
                {
                    type: 'list',
                    name: '各行の最小値の位置',
                    items: argmin.map(v => ({ v: v === null ? null : v })),
                },
                {
                    type: 'list',
                    name: '調べたマス',
                    items: [{ v: cnt }],
                },
            ];
        }

        function stepSolve(t, b, l, r) {
            if (t >= b) return;
            const m = Math.floor((t + b) / 2);
            let minVal = Infinity;
            let k = l;
            for (let j = l; j <= r; j++) {
                const val = A[m][j];
                cnt++;
                if (val < minVal || (val === minVal && j < k)) {
                    minVal = val;
                    k = j;
                }
            }
            argmin[m] = k;
            curRow = m; curCol = k;
            rangeL = l; rangeR = r;
            const msg = `行 ${t}〜${b - 1} を列 ${l}〜${r} で調べる。真ん中の行 ${m} の最小は列 ${k} (${minVal})。上は列 ${l}〜${k}、下は列 ${k}〜${r} だけ調べればよい。`;
            step(['solve', 'mid', 'up', 'down'], msg, views());
            curRow = null; curCol = null;
            stepSolve(t, m, l, k);
            stepSolve(m + 1, b, k, r);
        }

        step([], `行 0〜${N - 1} の最小値の位置を求める。`, views());
        stepSolve(0, N, 0, M);
        step([], `調べたマスは ${cnt} 個 (全部なら ${N * M} 個)。`, views());
        return argmin;
    },
});
