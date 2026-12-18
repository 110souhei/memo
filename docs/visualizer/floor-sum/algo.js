Viz.define({
    inputHelp: '「n m a b」を 1 行に書く (Σ_{i=0}^{n-1} floor((a i + b) / m) を求める。n, m は 1〜12、a, b は 0〜20)。',
    presets: [
        { name: '基本の例', text: '8 5 3 2' },
        { name: 'a が大きい', text: '6 4 9 1' },
        { name: '入れ替えが何回も', text: '12 7 5 3' },
    ],
    random() {
        const n = Viz.rand(4, 12);
        const m = Viz.rand(2, 12);
        const a = Viz.rand(0, 20);
        const b = Viz.rand(0, 20);
        return `${n} ${m} ${a} ${b}`;
    },
    parse(text) {
        const arr = Viz.parseArray(text, { min: 4, max: 4, lo: 0, hi: 20 });
        const [n, m, a, b] = arr;
        if (n < 1 || n > 12 || m < 1 || m > 12)
            Viz.fail('n と m は 1〜12、a と b は 0〜20 にしてください');
        return { n, m, a, b };
    },
    run({ n: n0, m: m0, a: a0, b: b0 }, step) {
        let n = n0, m = m0, a = a0, b = b0;
        let ans = 0;

        // histories for dynamic table
        const histN = [], histM = [], histA = [], histB = [], histAns = [];
        function addColumn() {
            histN.push(n);
            histM.push(m);
            histA.push(a);
            histB.push(b);
            histAns.push(ans);
        }

        // helper: build a cell with optional state
        function cell(val, isCur) {
            if (isCur) return { v: val, state: 'cur' };
            return val;
        }

        // view generator
        function views() {
            const col = histN.length;
            const head = Array.from({ length: col }, (_, i) => String(i));
            // build table rows with 'cur' state on the newest column
            function buildCells(arr) {
                return arr.map((v, i) => cell(v, i === col - 1));
            }
            return [
                {
                    type: 'table',
                    name: '変数の移り変わり',
                    head,
                    rows: [
                        { name: 'n', cells: buildCells(histN) },
                        { name: 'm', cells: buildCells(histM) },
                        { name: 'a', cells: buildCells(histA) },
                        { name: 'b', cells: buildCells(histB) },
                        { name: '答え', cells: buildCells(histAns) },
                    ],
                },
                {
                    type: 'bars',
                    name: '元の和の各項 floor((a i + b) / m)',
                    values: Array.from({ length: n0 }, (_, i) => ({
                        v: Math.floor((a0 * i + b0) / m0),
                        label: String(i),
                        state: 'done',
                    })),
                },
            ];
        }

        // initial step
        addColumn();
        step([], `Σ_{i=0}^{${n0 - 1}} floor((${a0} i + ${b0}) / ${m0}) を求める。答えは 0 から。`, views());

        while (true) {
            if (a >= m) {
                const oldA = a;
                const q = Math.floor(a / m);
                const addVal = q * n * (n - 1) / 2;
                ans += addVal;
                const newA = a % m;
                a = newA;
                addColumn();
                step(['amod'],
                    `a = ${oldA} ≥ m = ${m}: ${q} × ${n}(${n} - 1)/2 = ${addVal} を足し、a = ${newA} にする。答えは ${ans}。`,
                    views());
                continue;
            }
            if (b >= m) {
                const oldB = b;
                const q = Math.floor(b / m);
                const addVal = q * n;
                ans += addVal;
                const newB = b % m;
                b = newB;
                addColumn();
                step(['bmod'],
                    `b = ${oldB} ≥ m = ${m}: ${q} × ${n} = ${addVal} を足し、b = ${newB} にする。答えは ${ans}。`,
                    views());
                continue;
            }
            const y = a * n + b;
            if (y < m) {
                step(['stop'],
                    `y_max = ${a} × ${n} + ${b} = ${y} < m = ${m} なので終わり。答えは ${ans}。`,
                    views());
                return ans;
            }
            const oldAforSwap = a, oldNforSwap = n, oldBforSwap = b;
            const n1 = Math.floor(y / m);
            const b1 = y % m;
            const m1 = a;
            const a1 = m;
            n = n1;
            b = b1;
            m = m1;
            a = a1;
            addColumn();
            step(['swap'],
                `y_max = ${oldAforSwap} × ${oldNforSwap} + ${oldBforSwap} = ${y}。n = ${n1}、b = ${b1} とし、m と a を入れ替えて m = ${m1}、a = ${a1}。`,
                views());
        }
    },
});
