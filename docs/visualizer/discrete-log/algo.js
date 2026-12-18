(() => {
Viz.define({
    inputHelp: '「a b p」を空白で区切って書く (p は 199 までの素数)。a を何乗すると、p で割った余りが b になるかを求める。',
    presets: [
        {
            name: '基本の例',
            text: '3 13 101',
        },
        {
            name: '大きい法',
            text: '2 100 197',
        },
        {
            name: '解がない',
            text: '4 3 23',
        },
        {
            name: '小さい法',
            text: '5 6 23',
        },
        {
            name: '0 乗',
            text: '7 1 11',
        },
    ],
    random() {
        const primes = [23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 97];
        const p = primes[Viz.rand(0, primes.length - 1)];
        const a = Viz.rand(2, p - 1);
        const b = Viz.rand(2, p - 1);
        return `${a} ${b} ${p}`;
    },
    parse(text) {
        const vals = text.trim().split(/\s+/).map(Number);
        if (vals.length !== 3) throw Viz.fail('「a b p」を整数 3 つで書いてください');
        const [a, b, p] = vals;
        if (!Number.isInteger(a) || !Number.isInteger(b) || !Number.isInteger(p))
            throw Viz.fail('「a b p」を整数 3 つで書いてください');
        if (p < 3 || p > 199) throw Viz.fail('p は 3〜199 の素数にしてください');
        if (!isPrime(p)) throw Viz.fail('p は 3〜199 の素数にしてください');
        if (a < 1 || a >= p) throw Viz.fail('a と b は 1 以上 p 未満にしてください');
        if (b < 1 || b >= p) throw Viz.fail('a と b は 1 以上 p 未満にしてください');
        return { a, b, p };
    },
    run({ a, b, p }, step) {
        const m = Math.ceil(Math.sqrt(p));
        let answer = -1;

        const baby = Array(m).fill(null);      // stores { v, j, state }
        const giant = Array(m + 1).fill(null); // index 1..m, stores { v, state }
        const babyMap = new Map();            // v -> latest j

        let curBabyJ = null;
        let curGiantI = null;

        function views() {
            const babyCells = baby.map((cell, j) => {
                if (!cell) return { v: null, state: '' };
                let st = cell.state;
                if (j === curBabyJ && st !== 'done') st = (st ? st + ' cur' : 'cur');
                return { v: cell.v, state: st };
            });

            const giantCells = [];
            for (let i = 1; i <= m; i++) {
                if (!giant[i]) {
                    giantCells.push({ v: null, state: '' });
                } else {
                    const st = giant[i].state;
                    let cellState = st;
                    if (i === curGiantI && cellState !== 'done') cellState = (cellState ? cellState + ' cur' : 'cur');
                    giantCells.push({ v: giant[i].v, state: cellState });
                }
            }

            const listItems = answer === -1 ? [] : [{ v: answer, state: 'done' }];

            return [
                {
                    type: 'table',
                    name: '小さい歩み: b × a^j',
                    head: Array.from({ length: m }, (_, idx) => idx),
                    rows: [{ name: '値', cells: babyCells }],
                },
                {
                    type: 'table',
                    name: '大きい歩み: a^(i×m)',
                    head: Array.from({ length: m }, (_, idx) => idx + 1),
                    rows: [{ name: '値', cells: giantCells }],
                },
                {
                    type: 'list',
                    name: '答え',
                    vertical: true,
                    items: listItems,
                },
            ];
        }

        step([], `${a}^x を ${p} で割った余りが ${b} になる x を探す。m = ${m}。`, views());

        if (b === 1) {
            answer = 0;
            step(['zero'], 'b = 1 なので、x = 0。', views());
            return answer;
        }

        // Baby steps
        for (let j = 0; j < m; j++) {
            curBabyJ = j;
            const v = (b * modPow(a, j, p)) % p;
            baby[j] = { v, j, state: 'active' };
            babyMap.set(v, j); // overwrite with larger j
            step(['baby'], `j = ${j}: ${b} × ${a}^${j} mod ${p} = ${v} を表に書く。`, views());
        }

        // Giant steps
        for (let i = 1; i <= m; i++) {
            curGiantI = i;
            const y = modPow(a, i * m, p);
            giant[i] = { v: y, state: 'active' };
            if (babyMap.has(y)) {
                const j = babyMap.get(y);
                answer = i * m - j;
                baby[j].state = 'done';
                giant[i].state = 'done';
                step(
                    ['giant', 'hit'],
                    `i = ${i}: ${a}^${i * m} mod ${p} = ${y} は j = ${j} のところにある。x = ${i} × ${m} - ${j} = ${answer}。`,
                    views()
                );
                return answer;
            } else {
                step(['giant', 'miss'], `i = ${i}: ${a}^${i * m} mod ${p} = ${y} は表にない。`, views());
            }
        }

        step(
            ['none'],
            `どの i でも表にない。${a} を何乗しても ${b} にはならない。`,
            views()
        );
        return answer;
    },
});

function modPow(base, exp, mod) {
    let res = 1;
    let b = base % mod;
    let e = exp;
    while (e > 0) {
        if (e & 1) res = (res * b) % mod;
        b = (b * b) % mod;
        e >>= 1;
    }
    return res;
}

function isPrime(n) {
    if (n < 2) return false;
    for (let i = 2; i * i <= n; i++) if (n % i === 0) return false;
    return true;
}
})();
