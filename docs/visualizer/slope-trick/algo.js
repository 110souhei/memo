Viz.define({
    // 入力形式: それぞれの行は「abs a」「right a」「left a」「pmin」「smin」
    // a は 0〜20 の整数
    inputHelp: '「abs a」(|x - a| を足す)、「right a」(max(0, x - a) を足す)、「left a」(max(0, a - x) を足す)、「pmin」(左からの累積最小)、「smin」(右からの累積最小) を 1 行ずつ (a は 0〜20)。',
    presets: [
        {
            name: '基本の例',
            text: 'abs 5\nabs 12\nabs 8\npmin\nabs 3'
        },
        {
            name: '片側だけ',
            text: 'right 4\nleft 10\nright 7'
        },
        {
            name: '広義単調増加にする',
            text: 'abs 9\npmin\nabs 4\npmin\nabs 6\npmin\nabs 2'
        }
    ],
    random() {
        const ops = ['abs', 'right', 'left', 'pmin', 'smin'];
        const probs = [4, 4, 4, 2, 2]; // abs/right/left twice as likely as pmin/smin
        const total = probs.reduce((a, b) => a + b, 0);
        let res = [];
        for (let i = 0; i < 6; i++) {
            let r = Viz.rand(1, total);
            let idx = 0;
            while (r > probs[idx]) {
                r -= probs[idx++];
            }
            const op = ops[idx];
            if (op === 'pmin' || op === 'smin') {
                res.push(op);
            } else {
                res.push(`${op} ${Viz.rand(0, 20)}`);
            }
        }
        return res.join('\n');
    },
    parse(text) {
        const { queries } = Viz.parseQueries(text, {
            forms: ['abs a', 'right a', 'left a', 'pmin', 'smin'],
            maxQ: 8
        });
        for (const q of queries) {
            if (q.kind === 'abs' || q.kind === 'right' || q.kind === 'left') {
                const a = q.args[0];
                if (a < 0 || a > 20) {
                    Viz.fail('a は 0〜20 にしてください');
                }
            }
        }
        return { queries };
    },
    run(input, step) {
        // allow run to be called with raw text
        const queriesSrc = typeof input === 'string' ?
            Viz.parseQueries(input, {
                forms: ['abs a', 'right a', 'left a', 'pmin', 'smin'],
                maxQ: 8
            }).queries :
            input.queries;
        const queries = queriesSrc.map(q => {
            if (q.kind === 'abs' || q.kind === 'right' || q.kind === 'left') {
                const a = q.args[0];
                if (a < 0 || a > 20) {
                    Viz.fail('a は 0〜20 にしてください');
                }
            }
            return q;
        });

        // multisets L (active) and R (done), sorted ascending
        let L = [];
        let R = [];
        let min_f = 0;
        let curVal = null; // value being processed in this step

        function pushSorted(arr, val) {
            const i = arr.findIndex(v => v > val);
            if (i === -1) arr.push(val);
            else arr.splice(i, 0, val);
        }

        function popMaxL() {
            return L.pop();
        }
        function popMinR() {
            return R.shift();
        }

        // compute f(x)
        function fOf(x) {
            let res = min_f;
            for (const l of L) if (l > x) res += l - x;
            for (const r of R) if (r < x) res += x - r;
            return res;
        }

        // build view objects
        function views() {
            const xsSet = new Set([-2, 22, ...L, ...R]);
            const xs = Array.from(xsSet).sort((a, b) => a - b);

            const countL = new Map();
            for (const v of L) countL.set(v, (countL.get(v) || 0) + 1);
            const countR = new Map();
            for (const v of R) countR.set(v, (countR.get(v) || 0) + 1);

            const corners = xs.map(x => ({ x, y: fOf(x) }));
            const points = xs.filter(x => countL.has(x) || countR.has(x) || x === curVal).map(x => {
                const y = fOf(x);
                const cl = countL.get(x) || 0;
                const cr = countR.get(x) || 0;
                const label = cl + cr > 1 ? `x = ${x} ×${cl + cr}` : `x = ${x}`;
                let state = '';
                if (cl > 0) state += 'active';
                else if (cr > 0) state += 'done';
                if (curVal !== null && x === curVal) state += ' cur';
                return { x, y, label, state: state.trim() };
            });

            const lines = [];
            for (let i = 0; i + 1 < corners.length; i++) {
                const p1 = corners[i], p2 = corners[i + 1];
                lines.push({ from: [p1.x, p1.y], to: [p2.x, p2.y], state: '' });
            }

            const viewGraph = {
                type: 'plane',
                name: 'f(x)',
                points,
                lines,
                fitLines: true
            };

            const viewL = {
                type: 'list',
                name: 'L (最小の範囲より左の折れ点)',
                items: [...L],
                vertical: true
            };
            const viewR = {
                type: 'list',
                name: 'R (最小の範囲より右の折れ点)',
                items: [...R],
                vertical: true
            };
            const viewMin = {
                type: 'list',
                name: 'min_f',
                items: [min_f],
                vertical: true
            };
            return [viewGraph, viewL, viewR, viewMin];
        }

        // initial state
        step([], 'f(x) = 0 から始める。', views());

        for (const q of queries) {
            curVal = null;
            if (q.kind === 'abs') {
                const a = q.args[0];
                // right part
                const lmax = L.length ? L[L.length - 1] : -Infinity;
                if (lmax > a) min_f += lmax - a;
                pushSorted(L, a);
                if (L.length) {
                    const m = popMaxL();
                    pushSorted(R, m);
                }
                // left part
                const rmin = R.length ? R[0] : Infinity;
                if (a > rmin) min_f += a - rmin;
                pushSorted(R, a);
                if (R.length) {
                    const m = popMinR();
                    pushSorted(L, m);
                }
                curVal = a;
                step(["abs", "right", "left"], `|x - ${a}| を足す。min_f は ${min_f}。`, views());
            } else if (q.kind === 'right') {
                const a = q.args[0];
                const lmax = L.length ? L[L.length - 1] : -Infinity;
                if (lmax > a) min_f += lmax - a;
                pushSorted(L, a);
                if (L.length) {
                    const m = popMaxL();
                    pushSorted(R, m);
                }
                curVal = a;
                step(["right"], `max(0, x - ${a}) を足す。min_f は ${min_f}。`, views());
            } else if (q.kind === 'left') {
                const a = q.args[0];
                const rmin = R.length ? R[0] : Infinity;
                if (a > rmin) min_f += a - rmin;
                pushSorted(R, a);
                if (R.length) {
                    const m = popMinR();
                    pushSorted(L, m);
                }
                curVal = a;
                step(["left"], `max(0, ${a} - x) を足す。min_f は ${min_f}。`, views());
            } else if (q.kind === 'pmin') {
                R.length = 0;
                step(["pmin"], `左からの累積最小をとる。R を空にする。`, views());
            } else if (q.kind === 'smin') {
                L.length = 0;
                step(["smin"], `右からの累積最小をとる。L を空にする。`, views());
            }
        }

        const lo = L.length ? L[L.length - 1] : null;
        const hi = R.length ? R[0] : null;
        step(["min"], `f の最小値は ${min_f}。最小になる x は ${lo === null ? '-∞' : lo} 以上 ${hi === null ? '∞' : hi} 以下。`, views());
        return { min: min_f, lo, hi };
    }
});
