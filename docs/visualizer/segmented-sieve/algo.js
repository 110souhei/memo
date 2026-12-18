Viz.define({
    inputHelp: '「L R」(区間 [L, R) の素数を求める。2 ≦ L < R ≦ 100000、R − L ≦ 24)。',
    presets: [
        { name: '基本の例', text: '100 124' },
        { name: '小さい区間', text: '2 26' },
        { name: '大きな数', text: '99980 100000' },
    ],
    random() {
        const L = Viz.rand(2, 99000);
        const R = L + Viz.rand(10, 24);
        return `${L} ${R}`;
    },
    parse(text) {
        const parts = text.trim().split(/\s+/);
        if (parts.length !== 2) Viz.fail('「L R」の 2 つの整数を書いてください');
        const L = Number(parts[0]), R = Number(parts[1]);
        if (Number.isNaN(L) || Number.isNaN(R)) Viz.fail('「L R」の 2 つの整数を書いてください');
        if (!(2 <= L && L < R && R <= 100000)) Viz.fail('2 ≦ L < R ≦ 100000 にしてください');
        if ((R - L) > 24) Viz.fail('R − L は 24 以下にしてください');
        return { L, R };
    },
    run({ L, R }, step) {
        const limit = Math.floor(Math.sqrt(R - 1));

        // --- small primes (≤ √R) ---
        const isPrime = Array(limit + 1).fill(true);
        isPrime[0] = isPrime[1] = false;
        for (let i = 2; i * i <= limit; i++) {
            if (isPrime[i]) {
                for (let j = i * i; j <= limit; j += i) isPrime[j] = false;
            }
        }
        const smallPrimes = [];
        for (let i = 2; i <= limit; i++) if (isPrime[i]) smallPrimes.push(i);

        // numbers in the interval
        const nums = Array.from({ length: R - L }, (_, i) => L + i);
        const cellState = Array(nums.length).fill(''); // '', 'active', 'off', 'done'

        // primes that actually remove something
        const usedPrimes = [];
        for (const p of smallPrimes) {
            const start = Math.max(p * p, L + ((p - L % p) % p));
            if (start < R) usedPrimes.push({ p, start });
        }

        // state of each used prime: '', 'cur', 'done'
        const primeState = Array(usedPrimes.length).fill('');

        // ----- views helper -----
        function views() {
            const head = nums.map(String);
            const rowCells = cellState.map((s, i) =>
                s === '' ? head[i] : { v: head[i], state: s }
            );
            const listItems = usedPrimes.map((e, i) => ({
                v: e.p,
                state: primeState[i] ?? '',
            }));
            return [
                {
                    type: 'table',
                    name: '区間の数',
                    head,
                    rows: [{ name: 'ふるい', cells: rowCells }],
                },
                {
                    type: 'list',
                    name: '使う素数',
                    items: listItems,
                },
            ];
        }

        // --- initial step (before any operation) ---

        // --- small primes step ---
        const smallMsg = `√(${R - 1}) 以下の素数は ${smallPrimes.length} 個 (${smallPrimes.slice(0, 8).join(', ')}${smallPrimes.length > 8 ? ', …' : ''})。そのうち区間に消す数があるのは ${usedPrimes.length} 個。`;
        step(['small'], smallMsg, views());

        // --- iterate over used primes ---
        for (let idx = 0; idx < usedPrimes.length; idx++) {
            const { p, start } = usedPrimes[idx];
            const removedIndices = [];
            for (let n = start; n < R; n += p) removedIndices.push(n - L);

            // mark current prime and active cells
            primeState[idx] = 'cur';
            for (const i of removedIndices) cellState[i] = 'active';

            const numbersStr = removedIndices.map(i => nums[i]).join(', ');
            const markMsg = `素数 ${p}: ${start} から ${p} おきに ${numbersStr} を消す。`;
            step(['mark'], markMsg, views());

            // after step: mark cells off, prime as done
            for (const i of removedIndices) cellState[i] = 'off';
            primeState[idx] = 'done';
        }

        // --- remaining numbers are primes ---
        const remaining = [];
        for (let i = 0; i < cellState.length; i++) {
            if (cellState[i] === '') {
                cellState[i] = 'done';
                remaining.push(nums[i]);
            }
        }

        const primesStr = remaining.length ? remaining.join(', ') : 'なし';
        const endMsg = `残った ${remaining.length} 個が素数: ${primesStr}。`;
        step(['end'], endMsg, views());

        return remaining;
    },
});
