Viz.define({
    inputHelp: 'N を 1 つ (1〜40) で入力してください。',
    presets: [
        { name: '20', text: '20' },
        { name: '36', text: '36' },
        { name: '7',  text: '7'  },
    ],
    random() {
        return String(Viz.rand(10, 40));
    },
    parse(text) {
        const arr = Viz.parseArray(text, { min: 1, max: 1, lo: 1, hi: 40 });
        return { N: arr[0] };
    },
    run({ N }, step) {
        // 環境変数
        let i = 1, sum = 0;
        const blocks = []; // finished blocks

        // ビューを作る関数
        function views() {
            const bars = Array.from({ length: N }, (_, idx) => {
                const pos = idx + 1;
                let state = '';
                let group = 0;
                // finished blocks
                for (const b of blocks) {
                    if (b.i <= pos && pos <= b.j) {
                        state = 'done';
                        group = b.idx % 2;
                        break;
                    }
                }
                // current block (active)
                if (i <= N && pos >= i && pos <= Math.floor(N / Math.floor(N / i))) {
                    if (state === '') state = 'active';
                }
                return { v: Math.floor(N / pos), label: pos, state: state.trim(), group };
            });

            const boxes = (i <= N)
                ? [{ from: i - 1, to: Math.floor(N / Math.floor(N / i)) - 1, height: Math.floor(N / i), state: 'active', label: String(Math.floor(N / i)) }]
                : [];

            const intervals = blocks.map(b => `[${b.i}, ${b.j}] → ${b.q}`);

            const sumList = [String(sum)];

            return [
                { type: 'bars', name: `floor(${N} / i) (i = 1〜${N})`, values: bars, boxes },
                { type: 'list', name: '区間', items: intervals },
                { type: 'list', name: 'Σ floor(N / i)', items: sumList },
            ];
        }

        // 初期状態
        step(['init'], `N = ${N}。i = 1 から始める。`, views());

        while (i <= N) {
            const q = Math.floor(N / i);
            const j = Math.floor(N / q);
            sum += q * (j - i + 1); // sum updated before step to reflect block contribution

            const msg = `i = ${i}: floor(${N} / ${i}) = ${q}。${q} になる最後の i は floor(${N} / ${q}) = ${j}。` + (i < j ? `i = ${i} から ${j} は全部 ${q}。` : `${q} になるのは i = ${i} だけ。`);
            step(['val', 'right', 'group', 'next'], msg, views());

            // 把握した区間を区切り、iを進める
            blocks.push({ i, j, q, idx: blocks.length });
            i = j + 1;
        }

        // 終了
        step(['end'], `値は ${blocks.length} 種類。Σ floor(N / i) = ${sum}。`, views());

        return { count: blocks.length, sum };
    },
});
