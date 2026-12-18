// docs/visualizer/xor-basis/algo.js

Viz.define({
    inputHelp: '整数を空白で区切って書く (0〜63、8 個まで)。',
    presets: [
        { name: '基本の例',              text: '45 38 11 27 52' },
        { name: '増えない数がある',       text: '12 10 6 3 5' },
        { name: '1 桁ずつ',              text: '32 16 8 4 2 1' },
        { name: '同じ数',                text: '21 21 13' }
    ],
    random() {
        return Viz.randomArray(5, 1, 63);
    },
    parse(text) {
        return Viz.parseArray(text, { min: 1, max: 8, lo: 0, hi: 63 });
    },
    run(nums, step) {
        const B = Array(6).fill(null);          // B[0..5]
        let rank = 0;
        let currIdx = -1;                       // index of number being processed
        let currentX = null;
        let currentBit = -1;
        let ans = 0;                            // max value
        let phase = '';                          // current pseudo‑code key

        // build views from current state
        function views() {
            // main binary table
            const rows = [];
            // X row
            const xRow = { name: 'x', cells: [] };
            if (currentX !== null) {
                for (let b = 5; b >= 0; b--) {
                    const v = (currentX >> b) & 1;
                    let state = 'range';
                    if (currentBit === b) state += ' cur';
                    xRow.cells.push({ v, state });
                }
            } else {
                for (let b = 5; b >= 0; b--) xRow.cells.push(null);
            }
            rows.push(xRow);
            // B rows
            for (let b = 5; b >= 0; b--) {
                const row = { name: `B[${b}]`, cells: [] };
                if (B[b] !== null) {
                    for (let k = 5; k >= 0; k--) {
                        const v = (B[b] >> k) & 1;
                        let state = 'done';
                        if ((phase === 'reduce' || phase === 'set') && currentBit === b) state = 'active';
                        row.cells.push({ v, state });
                    }
                } else {
                    for (let k = 5; k >= 0; k--) row.cells.push(null);
                }
                rows.push(row);
            }
            const tableBin = {
                type: 'table',
                name: '基底 B (2 進表示)',
                head: [5, 4, 3, 2, 1, 0],
                rows
            };

            // decimal table
            const decRows = [];
            decRows.push({
                name: 'x',
                cells: currentX !== null ? [currentX] : [null]
            });
            for (let b = 5; b >= 0; b--) {
                decRows.push({
                    name: `B[${b}]`,
                    cells: B[b] !== null ? [B[b]] : [null]
                });
            }
            const tableDec = {
                type: 'table',
                name: '10 進表示',
                head: [''],
                rows: decRows
            };

            // input list
            const inputItems = nums.map((v, i) => ({
                v,
                state: i === currIdx ? 'range' : ''
            }));
            const listInput = {
                type: 'list',
                name: '入力',
                items: inputItems,
                vertical: true
            };

            // ans list (only during max phase)
            const listAns = {
                type: 'list',
                name: 'ans',
                items: phase === 'max' ? [{ v: ans }] : [],
                vertical: true
            };

            return [tableBin, tableDec, listInput, listAns];
        }

        // initial step
        phase = '';
        step([], '基底は空。', views());

        // process each number
        for (let i = 0; i < nums.length; i++) {
            currIdx = i;
            const xOrig = nums[i];
            const binary = xOrig.toString(2).padStart(6, '0');
            phase = 'bit';
            step(['bit'], `${xOrig} = ${binary} を追加する。`, views());

            currentX = xOrig;
            currentBit = -1;
            let x = currentX;
            for (let b = 5; b >= 0; b--) {
                if (x & (1 << b)) {
                    currentBit = b;
                    if (B[b] !== null) {
                        const before = x;
                        x ^= B[b];
                        currentX = x;
                        phase = 'reduce';
                        step(['reduce'],
                            `${before} XOR ${B[b]} = ${x}。`,
                            views());
                    } else {
                        B[b] = x;
                        rank++;
                        currentX = x;
                        phase = 'set';
                        step(['set'],
                            `桁 ${b} は 1 で、担当がない。B[${b}] = ${x} とする。`,
                            views());
                        break; // addition finished
                    }
                }
            }

            if (x === 0) {
                phase = 'zero';
                step(['zero'],
                    `0 になった。${xOrig} は現在の基底で作れるので、基底は増えない。`,
                    views());
            }

            // clear per-number states
            currIdx = -1;
            currentBit = -1;
            currentX = null;
        }

        // compute maximum
        for (let b = 5; b >= 0; b--) {
            if (B[b] !== null) {
                const candidate = ans ^ B[b];
                if (candidate > ans) {
                    const before = ans;
                    ans = candidate;
                    phase = 'max';
                    step(['max'],
                        `${before} XOR B[${b}] = ${ans} の方が大きいので、ans = ${ans}。`,
                        views());
                } else {
                    phase = 'max';
                    step(['max'],
                        `${ans} XOR B[${b}] = ${candidate} は大きくならないので、そのまま。`,
                        views());
                }
            }
        }

        phase = 'finish';
        step([], // use empty array instead of unknown key
            `基底は ${rank} 個。作れる数は ${2 ** rank} 個で、最大は ${ans}。`,
            views());

        return { rank, max: ans };
    }
});
