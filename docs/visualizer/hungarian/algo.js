Viz.define({
    inputHelp: '1 行目に人数 N (2〜5) を書いてください / ${line} 行目には 0〜20 の整数を ${N} 個書いてください / 表は ${N} 行書いてください',
    presets: [
        {
            name: '基本の例',
            text: '3\n4 1 3\n2 0 5\n3 2 2',
        },
        {
            name: '4 人',
            text: '4\n9 2 7 8\n6 4 3 7\n5 8 1 8\n7 6 9 4',
        },
        {
            name: '付け替えが要る',
            text: '3\n1 2 9\n1 9 9\n9 9 1',
        },
    ],
    random() {
        const N = 4;
        const lines = [String(N)];
        for (let i = 0; i < N; i++) {
            const row = [];
            for (let j = 0; j < N; j++) row.push(Viz.rand(0, 9));
            lines.push(row.join(' '));
        }
        return lines.join('\n');
    },
    parse(text) {
        const lines = text.trim().split('\n');
        if (lines.length < 1) Viz.fail('入力が不足しています。');
        const N = Number(lines[0].trim());
        if (isNaN(N) || N < 2 || N > 5)
            Viz.fail('1 行目に人数 N (2〜5) を書いてください');
        if (lines.length !== N + 1)
            Viz.fail(`表は ${N} 行書いてください`);
        const a = [];
        for (let i = 1; i <= N; i++) {
            const nums = lines[i].trim().split(/\s+/).map(Number);
            if (nums.length !== N)
                Viz.fail(`行 ${i} に ${N} 個の整数を書いてください`);
            for (const v of nums) {
                if (isNaN(v) || v < 0 || v > 20)
                    Viz.fail(`行 ${i} の値は 0〜20 の整数でなければなりません`);
            }
            a.push(nums);
        }
        return { n: N, a };
    },
    run({ n, a }, step) {
        const N = n;
        const u = Array(N + 1).fill(0); // 1-indexed
        const v = Array(N + 1).fill(0);
        const p = Array(N + 1).fill(0); // p[j] = person i that takes job j
        const way = Array(N + 1).fill(0);
        const minv = Array(N + 1).fill(Infinity);
        const used = Array(N + 1).fill(false);

        let curPersonIndex = -1; // 0-indexed person currently active
        let curCellPerson = -1;  // the person of the cell that became tight
        let curJobIndex = -1; // 0-indexed job currently tight

        const activeSet = new Set();

        // helper to build views
        function mkState(...parts) {
            return parts.filter(Boolean).join(' ');
        }
        function buildViews() {
            // main table of reduced costs
            const rows = [];
            for (let i = 0; i < N; i++) {
                const cells = [];
                for (let j = 0; j < N; j++) {
                    const reduced = a[i][j] - u[i + 1] - v[j + 1];
                    let state = '';
                    if (p[j + 1] === i + 1) state = 'done';
                    else if (activeSet.has(i)) state = 'active';
                    if (i === curCellPerson && j === curJobIndex) state = mkState(state, 'cur');
                    const cell = state ? { v: reduced, state } : { v: reduced };
                    cells.push(cell);
                }
                rows.push({ name: `人 ${i}`, cells });
            }
            const main = {
                type: 'table',
                name: '残差',
                head: Array.from({ length: N }, (_, k) => `仕事 ${k}`),
                rows,
            };

            // potentials table
            const potU = [];
            const potV = [];
            for (let i = 0; i < N; i++) potU.push({ v: u[i + 1] });
            for (let j = 0; j < N; j++) potV.push({ v: v[j + 1] });
            const pot = {
                type: 'table',
                name: 'ポテンシャル',
                head: Array.from({ length: N }, (_, k) => `${k}`),
                rows: [
                    { name: 'u (人)', cells: potU },
                    { name: 'v (仕事)', cells: potV },
                ],
            };

            // assignment list
            const items = [];
            for (let j = 0; j < N; j++) {
                const person = p[j + 1];
                if (person) items.push(`人 ${person - 1} → 仕事 ${j}`);
            }
            const assignList = { type: 'list', name: '割り当て', items };

            return [main, pot, assignList];
        }

        // init step
        step(['init'], 'u も v も 0。まだ誰も割り当てていない。', buildViews());

        for (let i = 1; i <= N; i++) {
            curPersonIndex = i - 1;
            curJobIndex = -1;
            activeSet.clear();
            activeSet.add(curPersonIndex);
            p[0] = i;
            let j0 = 0;
            used.fill(false);
            minv.fill(Infinity);
            way.fill(0);
            step(['row'], `人 ${i - 1} を加える。`, buildViews());

            while (true) {
                used[j0] = true;
                const i0 = p[j0];
                for (let j = 1; j <= N; j++) {
                    if (!used[j]) {
                        const cur = a[i0 - 1][j - 1] - u[i0] - v[j];
                        if (cur < minv[j]) {
                            minv[j] = cur;
                            way[j] = j0;
                        }
                    }
                }
                let delta = Infinity;
                let j1 = 0;
                for (let j = 1; j <= N; j++) {
                    if (!used[j] && minv[j] < delta) {
                        delta = minv[j];
                        j1 = j;
                    }
                }
                for (let j = 0; j <= N; j++) {
                    if (used[j]) {
                        u[p[j]] += delta;
                        v[j] -= delta;
                    } else {
                        minv[j] -= delta;
                    }
                }
                curJobIndex = j1 - 1;
                curCellPerson = p[way[j1]] - 1;
                const head = `δ = ${delta}。人 ${curCellPerson} と仕事 ${j1 - 1} のマスがタイトになった。`;
                j0 = j1;
                if (p[j0] === 0) {
                    step(['scan', 'delta', 'reach'], head + `仕事 ${j0 - 1} は空いているので、道ができた。`, buildViews());
                    break;
                } else {
                    const q = p[j0];
                    activeSet.add(q - 1);
                    step(['scan', 'delta', 'reach'], head + `仕事 ${j0 - 1} は人 ${q - 1} が使っているので、人 ${q - 1} も届いた人にする。`, buildViews());
                }
            }

            // augment
            while (j0 !== 0) {
                const j2 = way[j0];
                p[j0] = p[j2];
                j0 = j2;
            }
            curPersonIndex = -1;
            curJobIndex = -1;
            activeSet.clear();
            step(['aug'], `道に沿って割り当てを付け替える。`, buildViews());
        }

        // compute total
        let total = 0;
        for (let j = 0; j < N; j++) {
            const person = p[j + 1];
            total += a[person - 1][j];
        }
        step(['end'], `費用の合計は ${total}。`, buildViews());
        return total;
    },
});
