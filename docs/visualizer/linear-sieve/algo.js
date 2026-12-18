// ドキュメント：docs/visualizer/linear-sieve/algo.js

Viz.define({
    inputHelp: '整数 N を 1 つ書く (2〜60)。',
    presets: [
        { name: '30 まで', text: '30' },
        { name: '50 まで', text: '50' },
        { name: '60 まで', text: '60' },
    ],
    random() { return `${Viz.rand(12, 60)}`; },

    parse(text) {
        const n = parseInt(text.trim(), 10);
        if (isNaN(n) || n < 2 || n > 60) {
            return Viz.fail('2〜60 の整数を 1 つ書いてください');
        }
        return n;
    },

    run(n, step) {
        const lpf = Array(n + 1);          // lpf[2..n] (undefined means not yet set)
        const primes = [];
        let iCur = null;
        let activeSet = new Set();

        // Build the same array of views each step
        function views() {
            const rows = [];
            for (let r = 0; r * 10 <= n; r++) {
                const cells = [];
                for (let c = 0; c < 10; c++) {
                    const num = r * 10 + c;
                    if (num < 2 || num > n) {
                        cells.push(null);
                        continue;
                    }
                    const val = lpf[num];
                    const stateParts = [];
                    if (num === iCur) stateParts.push('cur');
                    if (val !== undefined) {
                        if (val === num) stateParts.push('done');
                        else if (activeSet.has(num)) stateParts.push('active');
                        else stateParts.push('range');
                    }
                    const cell = {
                        v: val === undefined ? '' : val,
                    };
                    if (stateParts.length) cell.state = stateParts.join(' ');
                    cells.push(cell);
                }
                rows.push({ name: `${10 * r}`, cells });
            }

            return [
                {
                    type: 'table',
                    name: 'lpf (最小の素因数)',
                    head: [0,1,2,3,4,5,6,7,8,9],
                    rows,
                },
                {
                    type: 'list',
                    name: 'primes',
                    items: primes.map(p => ({ v: p, state: 'done' })),
                },
            ];
        }

        // Initial state
        step(['init'], '表は空。i = 2 から順に見る。', views());

        // Main loop
        for (let i = 2; i <= n; i++) {
            iCur = i;
            const at = ['loop'];
            const msgParts = [];

            // Prime part
            if (lpf[i] === undefined) {
                lpf[i] = i;
                primes.push(i);
                at.push('prime');
                msgParts.push(`i = ${i} は空なので素数。`);
            } else {
                msgParts.push(`i = ${i} の最小の素因数は ${lpf[i]}。`);
            }

            // Multiplication part
            const writes = [];
            for (let pIdx = 0; pIdx < primes.length; pIdx++) {
                const p = primes[pIdx];
                if (p > lpf[i]) break;
                const x = i * p;
                if (x > n) break;
                if (lpf[x] === undefined) {
                    lpf[x] = p;
                    writes.push(x);
                }
            }
            if (writes.length) {
                at.push('mul', 'write');
                activeSet = new Set(writes);
                const pairs = writes.map(x => `${i} × ${lpf[x]} = ${x}`);
                msgParts.push(pairs.join('、') + ' に書き込む。');
            } else {
                activeSet = new Set();
                msgParts.push(`${i} × 2 = ${2 * i} は N を超えるので、書き込みはない。`);
            }

            step(at, msgParts.join(""), views());
            activeSet = new Set(); // clear for next step
        }

        // Finished
        iCur = null;
        step(['end'], `全部の lpf が決まった。素数は ${primes.length} 個。`, views());

        return lpf.slice(2);
    },
});
