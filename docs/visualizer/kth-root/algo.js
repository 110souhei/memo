Viz.define({
    inputHelp: '「A K」を 1 行に (K は 2〜9。A は 10 億までで、24 の K 乗より小さい数)。',
    presets: [
        { name: '基本の例', text: '500 2' },
        { name: 'ちょうど 3 乗', text: '4913 3' },
        { name: '1 だけ足りない', text: '9999 4' },
        { name: 'K が大きい', text: '1000000 7' },
    ],
    random() {
        const K = Viz.rand(2, 5);
        const maxA = Math.floor(Math.pow(24, K)) - 1;
        const A = Viz.rand(10, Math.min(maxA, 1e9));
        return `${A} ${K}`;
    },
    parse(text) {
        const a = Viz.intLines(text, '「A K」を 1 行に書いてください (A は 1〜1000000000、K は 2〜9)');
        if (a.length !== 1 || a[0].length !== 2) Viz.fail('「A K」を 1 行に書いてください (A は 1〜1000000000、K は 2〜9)');
        const [A, K] = a[0];
        if (A < 1 || A > 1e9 || K < 2 || K > 9) Viz.fail('「A K」を 1 行に書いてください (A は 1〜1000000000、K は 2〜9)');
        if (24 ** K <= A) Viz.fail('答えが 23 以下になるように、A を 24 の K 乗より小さくしてください');
        return { A, K };
    },

    run({ A, K }, step) {
        let lo = 0, hi = 24, x = -1, prods = [];
        const tests = [], xs = Array.from({ length: 25 }, (_, i) => i);
        const views = () => [
            { type: 'table', name: `x の ${K} 乗は ${A} 以下か`, head: xs, rows: [{ name: '条件', cells: xs.map(i => {
                const s = i <= lo ? 'done' : i >= hi ? 'off' : '';
                return { v: i <= lo ? '○' : i >= hi ? '×' : '', state: i === x ? (s + ' cur').trim() : s };
            }) }] },
            { type: 'table', name: '区間', head: ['lo', 'hi', 'x', 'x の累乗'], rows: tests.map((t, i) => ({ name: `${i + 1} 回目`, cells: t })) },
            { type: 'list', name: '計算 (x を掛けていく)', items: prods },
        ];
        step(['init'], `lo = 0 は条件を満たす。hi = 24 は 24^${K} が ${A} より大きいので満たさない。`, views());
        while (hi - lo > 1) {
            x = Math.floor((lo + hi) / 2);
            const before = [lo, hi, x];
            prods = [x];
            while (prods.length < K && prods[prods.length - 1] <= A) prods.push(prods[prods.length - 1] * x);
            const v = prods[prods.length - 1];
            if (v <= A) {
                lo = x;
                tests.push([...before, v]);
                step(['mid', 'ok'], `${x}^${K} = ${v} は ${A} 以下。lo = ${x}。`, views());
            } else {
                hi = x;
                tests.push([...before, `${v} 以上`]);
                step(['mid', 'ng'], `${x} を ${prods.length} 回掛けると ${v} になり、${A} を超える。hi = ${x}。`, views());
            }
        }
        x = -1;
        prods = [];
        step(['end'], `${A} の ${K} 乗根を切り捨てると ${lo}。`, views());
        return lo;
    },
});
