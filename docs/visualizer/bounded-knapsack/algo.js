Viz.define({
    inputHelp: '1 行目に「品物の数 容量」、続けて品物「重さ 価値 個数」を 1 行ずつ (0 < 重さ ≤ 容量、0 < 価値 ≤ 20、0 < 個数 ≤ 5)。',
    presets: [
        {
            name: '基本の例',
            text: '3 10\n3 5 2\n2 3 3\n4 7 1',
        },
        {
            name: '1 種類',
            text: '1 12\n5 9 2',
        },
        {
            name: '軽いものがたくさん',
            text: '2 9\n1 2 5\n3 7 2',
        }
    ],
    random() {
        const N = Viz.rand(1, 3);
        const W = Viz.rand(1, 12);
        const lines = [`${N} ${W}`];
        for (let i = 0; i < N; i++) {
            const w = Viz.rand(1, W);
            const v = Viz.rand(1, 20);
            const k = Viz.rand(1, 5);
            lines.push(`${w} ${v} ${k}`);
        }
        return lines.join('\n');
    },
    parse(text) {
        const lines = text.trim().split(/\n/);
        if (lines.length < 1) Viz.fail('入力がありません。');
        const [nStr, wStr] = lines[0].trim().split(/\s+/);
        if (!nStr || !wStr) Viz.fail('1 行目に「品物の数 容量」を書いてください。');
        const N = ~~nStr, W = ~~wStr;
        if (N < 1 || N > 3) Viz.fail('品物は 1〜3 個。');
        if (W < 1 || W > 12) Viz.fail('容量は 1〜12。');
        if (lines.length - 1 !== N) Viz.fail(`品物は ${N} 行書いてください。`);
        const items = [];
        for (let i = 0; i < N; i++) {
            const parts = lines[1 + i].trim().split(/\s+/);
            if (parts.length !== 3) Viz.fail(`行 ${i + 2} は「重さ 価値 個数」の形で書いてください。`);
            const w = ~~parts[0], v = ~~parts[1], k = ~~parts[2];
            if (w < 1 || w > W) Viz.fail(`重さは 1〜${W}。`);
            if (v < 1 || v > 20) Viz.fail('価値は 1〜20。');
            if (k < 1 || k > 5) Viz.fail('個数は 1〜5。');
            items.push({ w, v, k });
        }
        return { W, items };
    },
    run({ W, items }, step) {
        const dp = Array(W + 1).fill(0);            // before current item
        const head = Array.from({ length: W + 1 }, (_, i) => i);

        // variables used for view generation
        let currentItemIndex = null;
        let curW = null, curV = null, curK = null;
        let currentResidue = null;
        let currentCapacity = null;
        let currentDeque = null;
        let nw = null;          // array for after current item
        let doneAfter = null;   // booleans for finished cells in nw

        function views() {
            const prevRows = [];
            const afterRows = [];
            for (let c = 0; c <= W; c++) {
                const valPrev = dp[c];
                const valAfter = nw ? nw[c] ?? null : null;

                let statePrev = '';
                if (currentResidue !== null && (c - currentResidue) % (curW ?? 0) === 0) statePrev += ' range';
                if (currentDeque && currentDeque.some(e => e.pos === c)) statePrev += ' active';
                statePrev = statePrev.trim();

                let stateAfter = '';
                if (c === currentCapacity) stateAfter += ' cur';
                if (doneAfter && doneAfter[c]) stateAfter += ' done';
                if (currentResidue !== null && (c - currentResidue) % (curW ?? 0) === 0) stateAfter += ' range';
                stateAfter = stateAfter.trim();

                prevRows.push({ v: valPrev, state: statePrev });
                afterRows.push({ v: valAfter, state: stateAfter });
            }

            const table = {
                type: 'table',
                name: 'dp',
                head,
                rows: [
                    { name: 'dp (前)', cells: prevRows },
                    { name: 'dp (後)', cells: afterRows },
                ],
            };

            const dequeList = currentDeque
                ? currentDeque.map(e => ({ v: e.pos, state: 'active' }))
                : [];

            const itemsList = items.map((it, idx) => ({
                v: `重さ ${it.w}, 価値 ${it.v}, ${it.k} 個`,
                state: idx === currentItemIndex ? 'active' : '',
            }));

            return [table, { type: 'list', name: 'デック (容量)', items: dequeList }, { type: 'list', name: '品物', items: itemsList }];
        }

        step([], 'dp を 0 で初期化する。', views());

        for (let idx = 0; idx < items.length; idx++) {
            const { w, v, k } = items[idx];
            curW = w; curV = v; curK = k;
            currentItemIndex = idx;

            // reset state that should not persist to next item
            currentResidue = null;
            currentCapacity = null;
            currentDeque = null;

            step(['item'], `品物 ${idx + 1}: 重さ ${w}、価値 ${v}、${k} 個まで。`, views());

            nw = Array(W + 1).fill(null);
            doneAfter = Array(W + 1).fill(false);
            const deques = Array.from({ length: w }, () => []);

            for (let r = 0; r < w; r++) {
                currentResidue = r;
                currentCapacity = null;
                const capacities = [];
                for (let t = 0; r + t * w <= W; t++) capacities.push(r + t * w);
                currentDeque = null;
                step(['residue'], `余り ${r}: 容量 ${capacities.join(', ')} の列を見る。`, views());

                const deque = deques[r];
                currentDeque = deque;

                for (let t = 0, c = r; c <= W; t++, c += w) {
                    const val = dp[c] - t * v;

                    while (deque.length && deque[deque.length - 1].val <= val) deque.pop();
                    deque.push({ t, val, pos: c });

                    while (deque.length && deque[0].t < t - k) deque.shift();

                    const best = deque[0].val + t * v;
                    nw[c] = best;
                    doneAfter[c] = true;
                    currentCapacity = c;

                    const bestT = deque[0].t;
                    step(['push', 'pop', 'best'],
                        `容量 ${c}: 窓 s = ${Math.max(0, t - k)}〜${t} で dp[${r} + s·${w}] − s·${v} が最大なのは s = ${bestT}。dp = ${best}。`,
                        views());
                }
                currentCapacity = null;
            }
            // after finishing item, dp becomes nw
            for (let c = 0; c <= W; c++) dp[c] = nw[c];
        }

        // reset state before final step
        currentItemIndex = null;
        currentResidue = null;
        currentCapacity = null;
        currentDeque = null;

        step(['end'], `容量 ${W} での価値の最大値は ${dp[W]}。`, views());
        return dp[W];
    },
});
