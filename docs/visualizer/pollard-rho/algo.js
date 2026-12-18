Viz.define({
    inputHelp: '素因数分解する整数 n を 1 つ (2〜1000000)。',
    presets: [
        { name: '基本の例', text: '8051' },
        { name: '455459', text: '455459' },
        { name: '10403', text: '10403' },
        { name: '偶数を含む', text: '720' },
    ],
    random() {
        const primes = [11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97];
        if (Viz.rand(3) === 0) { // probability 1/3
            return `${Viz.rand(2, 100000)}`;
        } else { // probability 2/3
            const a = primes[Viz.rand(0, primes.length - 1)];
            const b = primes[Viz.rand(0, primes.length - 1)];
            return `${a * b}`;
        }
    },
    parse(text) {
        const n = Viz.parseArray(text, { min: 1, max: 1, lo: 2, hi: 1000000 })[0];
        return n;
    },
    run(n, step) {
        // ---- Helpers ----
        const gcd = (a, b) => {
            while (b !== 0) {
                const t = b;
                b = a % b;
                a = t;
            }
            return a;
        };
        const isPrime = (x) => {
            if (x < 2) return false;
            for (let i = 2; i * i <= x; i++) if (x % i === 0) return false;
            return true;
        };
        const addPrime = (p) => {
            primes.push(p);
            primes.sort((a, b) => a - b);
        };
        // ---- State ----
        let primes = [];
        let workstack = []; // stack of numbers to factor
        // View data
        const tableX = [], tableY = [], tableD = [];
        // Initialize table with 12 empty cells for the initial state
        for (let i = 0; i < 12; i++) {
            tableX.push(null);
            tableY.push(null);
            tableD.push(null);
        }
        // ---- Initial even division ----
        const original = n;
        let m = n;
        let twoCnt = 0;
        while (m % 2 === 0) {
            m /= 2;
            twoCnt++;
            addPrime(2);
        }
        if (m > 1) workstack.push(m);
        // ---- View builder ----
        function views() {
            return [
                {
                    type: 'table',
                    name: '列 (x は 1 歩、y は 2 歩ずつ)',
                    head: Array.from({ length: 12 }, (_, i) => i + 1),
                    rows: [
                        { name: 'x', cells: tableX },
                        { name: 'y', cells: tableY },
                        { name: 'd', cells: tableD },
                    ],
                },
                {
                    type: 'list',
                    name: '分解を待つ数',
                    items: workstack.slice().reverse(),
                },
                {
                    type: 'list',
                    name: '素因数',
                    vertical: true,
                    items: primes.slice(),
                },
            ];
        }
        // ---- Step helper for table updates ----
        function pushColumns(x, y, d, curState, doneState) {
            // shift if more than 12
            if (tableX.length >= 12) {
                tableX.shift();
                tableY.shift();
                tableD.shift();
            }
            tableX.push({ v: x, state: curState, group: doneState });
            tableY.push({ v: y, state: curState, group: doneState });
            tableD.push({ v: d, state: curState, group: doneState });
        }
        // ---- Factorization routine ----
        function factor(v) {
            if (v === 1) return;
            if (isPrime(v)) {
                step(['prime'], `${v} は素数なので、素因数に加える。`, views());
                addPrime(v);
                return;
            }
            let c = 1;
            while (true) {
                let x = 2, y = 2;
                step(['start'], `${v} を分ける。x = y = 2、c = ${c}。`, views());
                while (true) {
                    x = (x * x + c) % v;
                    y = (y * y + c) % v;
                    y = (y * y + c) % v;
                    const d = gcd(Math.abs(x - y), v);
                    if (d > 1 && d < v) {
                        pushColumns(x, y, d, 'done', 0);
                        step(['step', 'found'], `x = ${x}、y = ${y}、gcd(|${x} - ${y}|, ${v}) = ${d}。${v} = ${d} × ${v / d} に分かれた。`, views());
                        factor(d);
                        factor(v / d);
                        return;
                    }
                    pushColumns(x, y, d, 'cur', 0);
                    if (d === v) {
                        step(['step', 'fail'], `x = ${x}、y = ${y}、gcd(|${x} - ${y}|, ${v}) = ${v}。x と y が同じになったので、c = ${c + 1} でやり直す。`, views());
                        c++;
                        break;
                    }
                    step(['step'], `x = ${x}、y = ${y}、gcd(|${x} - ${y}|, ${v}) = ${d}。`, views());
                }
            }
        }
        // ---- Run ----
        if (twoCnt > 0) step(['even'], `${original} は偶数なので 2 で割れるだけ割る。2 が ${twoCnt} 個で、残りは ${m}。`, views());
        while (workstack.length) {
            const cur = workstack.pop();
            factor(cur);
        }
        step([], `素因数分解は ${primes.join(' × ')}。`, views());
        return primes;
    },
});
