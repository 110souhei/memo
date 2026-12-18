// docs/visualizer/prime/algo.js

Viz.define({
    inputHelp: '整数 N を 1 つ書く (2〜120)。N 以下の素数を全部求める。',
    presets: [
        { name: '50 まで', text: '50' },
        { name: '100 まで', text: '100' },
        { name: '120 まで', text: '120' }
    ],
    random() {
        return `${Viz.rand(20, 120)}`;
    },
    parse(text) {
        const n = parseInt(text.trim(), 10);
        if (Number.isNaN(n) || n < 2 || n > 120) {
            Viz.fail('2〜120 の整数を 1 つ書いてください');
        }
        return n;
    },
    run(input, step) {
        const N = input;
        const cells = Array(N + 1).fill(null);
        for (let i = 2; i <= N; ++i) cells[i] = { v: i, state: '' };
        const primes = [];

        function views() {
            const rows = [];
            const perRow = 10;
            const rowCount = Math.ceil(N / perRow);
            for (let r = 0; r < rowCount; ++r) {
                const cellsRow = [];
                const startNum = r * perRow + 1;
                for (let c = 0; c < perRow; ++c) {
                    const num = startNum + c;
                    if (num >= 2 && num <= N) {
                        cellsRow.push(cells[num]);
                    } else {
                        cellsRow.push(null);
                    }
                }
                rows.push({ name: `${startNum}〜`, cells: cellsRow });
            }
            return [
                { type: 'table', name: '2 から N までの数', rows },
                { type: 'list', name: '素数', items: primes.map(p => ({ v: p, state: 'done', group: 0 })) }
            ];
        }

        step(['init'], '2 から N までの数を並べる。', views());

        for (let p = 2; p * p <= N; ++p) {
            if (cells[p].state === 'off') {
                step(['loop', 'skip'], `${p} は消えているので、素数ではない。`, views());
                continue;
            }
            cells[p].state = 'cur';
            let removed = 0;
            const actives = [];
            for (let m = p * p; m <= N; m += p) {
                if (cells[m].state === '') {
                    cells[m].state = 'active';
                    actives.push(m);
                    removed++;
                }
            }
            primes.push(p);
            step(['loop', 'mark'], `${p} は消えていないので素数。${p}×${p} = ${p * p} から ${p} ごとに、${removed} 個の数を消す。`, views());
            cells[p].state = 'done';
            for (const idx of actives) cells[idx].state = 'off';
        }

        for (let i = 2; i <= N; ++i) {
            if (cells[i].state === '') {
                cells[i].state = 'done';
                primes.push(i);
            }
        }

        const r = Math.floor(Math.sqrt(N)) + 1;
        const q = r * r;
        step(['end'], `${r} × ${r} = ${q} は N を超えるので終わり。残った数は全部素数で、${primes.length} 個ある。`, views());

        return primes;
    }
});
