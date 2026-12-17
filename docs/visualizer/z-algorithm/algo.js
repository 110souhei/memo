Viz.define({
    inputHelp: '文字列を 1 つ書く (英数字、20 文字まで)。',
    presets: [
        { name: '基本の例', text: 'abacabaabac' },
        { name: '全部同じ文字', text: 'aaaaaa' },
        { name: 'くり返し', text: 'abcabcabcab' },
        { name: '一致しない', text: 'abcdef' },
    ],
    random() { return Viz.randomWord(12, 'ab'); },
    parse(text) {
        return Viz.parseWords(text, { min: 1, max: 1, maxLen: 20 })[0];
    },
    run(text, step) {
        const s = text;
        const N = s.length;
        const z = Array(N).fill(null);
        z[0] = N;
        let l = 0, r = 0;
        let curI = -1;

        function views() {
            // 行 s
            const sCell = [];
            for (let idx = 0; idx < N; idx++) {
                const c = s[idx];
                let state = '';
                if (curI !== -1) {
                    const curZ = z[curI];
                    if (idx >= curI && idx < curI + curZ) state += ' active';
                    if (idx < curZ) state += ' active';
                    if (idx >= l && idx < r) state += ' range';
                    if (idx === curI) state += ' cur';
                }
                state = state.trim();
                sCell.push(state ? { v: c, state } : c);
            }

            // 行 z
            const zCell = [];
            for (let idx = 0; idx < N; idx++) {
                if (z[idx] === null) {
                    zCell.push(null);
                    continue;
                }
                let state = '';
                if (idx < curI) state += ' done';
                else if (idx === curI) state += ' cur';
                if (curI !== -1 && curI < r) {
                    const reuseIdx = curI - l;
                    if (idx === reuseIdx) state += ' active';
                }
                state = state.trim();
                zCell.push({ v: z[idx], state });
            }

            // 行 区間
            const partCell = [];
            for (let idx = 0; idx < N; idx++) {
                if (l < r) {
                    if (idx === l && idx === r - 1) {
                        partCell.push({ v: 'l r', state: 'range' });
                        continue;
                    }
                    if (idx === l) {
                        partCell.push({ v: 'l', state: 'range' });
                        continue;
                    }
                    if (idx === r - 1) {
                        partCell.push({ v: 'r', state: 'range' });
                        continue;
                    }
                }
                partCell.push(null);
            }

            return [
                {
                    type: 'table',
                    name: 's と z',
                    head: Array.from({ length: N }, (_, i) => i),
                    rows: [
                        { name: 's', cells: sCell },
                        { name: 'z', cells: zCell },
                        { name: '区間', cells: partCell },
                    ],
                },
            ];
        }

        // 初期状態
        step(['init'], `z[0] は全体の長さ ${N}。区間 [l, r) は空。`, views());

        for (let i = 1; i < N; i++) {
            curI = i;

            // ① 再利用/再計算の準備
            if (i < r) {
                z[i] = Math.min(z[i - l], r - i);
                step(['loop', 'reuse'],
                    `${i} は区間 [${l}, ${r}) の中。z[${i} - ${l}] = ${z[i - l]} と r - ${i} = ${r - i} の小さい方 ${Math.min(z[i - l], r - i)} から始める。`,
                    views());
            } else {
                z[i] = 0;
                step(['loop', 'none'],
                    `${i} は区間の外。0 から始める。`,
                    views());
            }

            // ② 文字列の比較
            let pos = i + z[i];
            while (pos < N && s[z[i]] === s[pos]) {
                z[i]++;
                pos++;
            }
            const matched = z[i];
            step(['extend'],
                (pos >= N
                    ? `文字列の終わりまで一致した。z[${i}] = ${matched}。`
                    : (matched === 0
                        ? `続きは一致しない (『${s[0]}』と『${s[i]}』)。z[${i}] = ${matched}。`
                        : `${i} 文字目から比べて、${matched} 文字一致した。z[${i}] = ${matched}。`)),
                views());

            // ③ 区間の更新
            if (z[i] > 0 && i + z[i] > r) {
                const old = r;
                l = i;
                r = i + z[i];
                step(['upd'],
                    `${i} + ${z[i]} = ${r} は ${old} より右なので、区間を [${i}, ${r}) に変える。`,
                    views());
            }

            curI = -1;
        }

        step([], '全部の z が求まった。', views());
        return z;
    },
});
