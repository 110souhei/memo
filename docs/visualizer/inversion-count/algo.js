Viz.define({
    inputHelp: '数列を空白で区切って書く (1〜20 の整数、1〜16 個まで)',
    presets: [
        { name: '基本の例', text: '3 8 5 1 9 4 7 2' },
        { name: '小さい順', text: '1 2 3 4 5 6' },
        { name: '大きい順', text: '6 5 4 3 2 1' },
        { name: '同じ値を含む', text: '3 1 3 2 1 2' },
    ],
    random() {
        const len = Viz.rand(3, 10);
        const arr = [];
        for (let i = 0; i < len; i++) arr.push(Viz.rand(1, 20));
        return arr.join(' ');
    },
    parse(text) {
        return Viz.parseArray(text, { min: 1, max: 16, lo: 1, hi: 20 });
    },
    run(A, step) {
        const N = A.length;
        const distinct = [...new Set(A)].sort((a, b) => a - b);
        const rank = new Map();
        distinct.forEach((v, i) => rank.set(v, i + 1));
        const m = distinct.length;
        const cnt = Array(m + 1).fill(0);
        const front = Array(N).fill(null);
        let ans = 0;
        let cur = -1;
        let phase = '';

        function views() {
            // Bars
            const bars = A.map((v, i) => {
                let state = '';
                if (i === cur) state = 'cur';
                else if (i < cur) state = v > A[cur] ? 'active' : 'range';
                if (phase === 'end') state = 'range';
                return { v, label: i, state };
            });

            // Count table
            const countCells = distinct.map(v => {
                const r = rank.get(v);
                const val = cnt[r];
                let cell = val;
                let st = '';
                if (phase === 'query' && v > A[cur]) st = 'range';
                else if (phase === 'put' && v === A[cur]) st = 'cur';
                if (st) cell = { v: val, state: st };
                return cell;
            });

            const countTable = {
                type: 'table',
                name: 'count (値ごとの個数)',
                head: distinct,
                rows: [{ name: '個数', cells: countCells }],
            };

            // Front table
            const frontTable = {
                type: 'table',
                name: '前にある大きい数の個数',
                head: Array.from({ length: N }, (_, i) => i),
                rows: [{ name: 'c', cells: front }],
            };

            // List of answer
            const ansList = {
                type: 'list',
                name: '答え',
                items: [ans],
            };

            return [
                { type: 'bars', name: '数列 A', values: bars },
                countTable,
                frontTable,
                ansList,
            ];
        }

        // init
        step(['init'], 'count は全部 0、答えは 0。', views());

        for (let j = 0; j < N; j++) {
            cur = j;
            const v = A[j];
            const r = rank.get(v);

            // query
            let c = 0;
            for (let k = r + 1; k <= m; k++) c += cnt[k];
            const before = ans;
            ans += c;
            front[j] = c;
            phase = 'query';
            step(
                ['loop', 'query', 'add'],
                `A[${j}] = ${v} より大きい数が、前に ${c} 個ある。答えは ${before} + ${c} = ${ans}。`,
                views()
            );

            // put
            phase = 'put';
            const newCnt = ++cnt[r];
            step(
                ['put'],
                `count[${v}] を ${newCnt} に増やす。`,
                views()
            );
        }

        cur = -1;
        phase = 'end';
        step(
            ['end'],
            `転倒数は ${ans}。`,
            views()
        );

        return ans;
    },
});
