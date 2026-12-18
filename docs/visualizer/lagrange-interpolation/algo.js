Viz.define({
    inputHelp: '1 行目に値を求める X、続けて点「x y」を 1 行ずつ (2〜5 個、x は相異なる)。',
    presets: [
        {
            name: '基本の例',
            text: '4\n-2 3\n0 -1\n1 2\n3 1',
        },
        {
            name: '直線',
            text: '5\n0 1\n2 5',
        },
        {
            name: '2 次式',
            text: '-3\n-1 1\n0 0\n1 1',
        },
    ],
    random() {
        const X = Viz.rand(-6, 6);
        const xs = [];
        while (xs.length < 4) {
            const x = Viz.rand(-4, 4);
            if (!xs.includes(x)) xs.push(x);
        }
        const pts = xs.map(x => [x, Viz.rand(-6, 6)]);
        const lines = [X.toString(), ...pts.map(p => p.join(' '))];
        return lines.join('\n');
    },
    parse(text) {
        const rawLines = text.split(/\r?\n/);
        const lines = rawLines.filter(l => l.trim() !== '');
        if (lines.length === 0) {
            Viz.fail('1 行目に X を書いてください (-6〜6)');
        }
        const X = parseInt(lines[0].trim(), 10);
        if (isNaN(X) || X < -6 || X > 6) Viz.fail('1 行目に X を書いてください (-6〜6)');
        const pts = Viz.parsePoints(lines.slice(1).join('\n'), {});
        if (pts.length < 2 || pts.length > 5) Viz.fail('点は「x y」の形で 2〜5 行書いてください');
        const xs = new Set();
        for (const [x, y] of pts) {
            if (x < -5 || x > 5) Viz.fail('x は -5〜5 にしてください');
            if (y < -9 || y > 9) Viz.fail('y は -9〜9 にしてください');
            if (xs.has(x)) Viz.fail('x が同じ点は 1 つにしてください');
            xs.add(x);
        }
        return { X, points: pts };
    },
    run({ X, points }, step) {
        const n = points.length;
        const xsSorted = points.map(p => p[0]);
        const minX = Math.min(...xsSorted, X) - 1;
        const maxX = Math.max(...xsSorted, X) + 1;
        const SAMPLE = 80;
        const xs = Array.from({ length: SAMPLE }, (_, i) =>
            minX + (maxX - minX) * (i / (SAMPLE - 1))
        );
        function gcd(a, b) {
            a = Math.abs(a);
            b = Math.abs(b);
            while (b) {
                const t = a % b;
                a = b;
                b = t;
            }
            return a;
        }
        class Frac {
            constructor(n, d = 1) {
                if (d === 0) throw new Error('denominator 0');
                if (d < 0) { n = -n; d = -d; }
                const g = gcd(n, d);
                this.n = n / g;
                this.d = d / g;
            }
            mul(other) {
                return new Frac(this.n * other.n, this.d * other.d);
            }
            add(other) {
                const nval = this.n * other.d + other.n * this.d;
                const dval = this.d * other.d;
                return new Frac(nval, dval);
            }
            toString() {
                return this.d === 1 ? `${this.n}` : `${this.n}/${this.d}`;
            }
        }

        const lVals = Array(n).fill(null);
        const tVals = Array(n).fill(null);
        let sumFrac = null;
        const sumSamples = Array(SAMPLE).fill(0);
        let termLineSegments = [];
        let sumLineSegments = [];
        let currentIndex = -1;
        let finished = false;

        function makeSegments(vals, state) {
            const segs = [];
            for (let k = 0; k < SAMPLE - 1; ++k) {
                segs.push({
                    from: [xs[k], vals[k]],
                    to: [xs[k + 1], vals[k + 1]],
                    state,
                });
            }
            return segs;
        }

        function computeSamples(i) {
            const xi = points[i][0];
            const yi = points[i][1];
            const arr = [];
            for (const xk of xs) {
                let prod = 1;
                for (let j = 0; j < n; ++j) if (j !== i) {
                    prod *= (xk - points[j][0]) / (xi - points[j][0]);
                }
                arr.push(prod * yi);
            }
            return arr;
        }

        function views() {
            const planePoints = points.map((p, idx) => ({
                x: p[0],
                y: p[1],
                label: `(${p[0]}, ${p[1]})`,
                state: currentIndex === idx ? 'cur' : 'done',
                group: 0,
            }));
            if (finished) planePoints.push({ x: X, y: sumFrac.n / sumFrac.d, label: `P(${X})`, state: 'active' });

            const tableRows = Array.from({ length: n }, (_, i) => {
                const cells = [
                    currentIndex === i ? { v: i, state: 'active' } : i,
                    currentIndex === i ? { v: points[i][0], state: 'active' } : points[i][0],
                    currentIndex === i ? { v: points[i][1], state: 'active' } : points[i][1],
                    lVals[i] === null
                        ? null
                        : currentIndex === i
                        ? { v: lVals[i].toString(), state: 'active' }
                        : lVals[i].toString(),
                    tVals[i] === null
                        ? null
                        : currentIndex === i
                        ? { v: tVals[i].toString(), state: 'active' }
                        : tVals[i].toString(),
                ];
                return { name: '', cells };
            });

            const listItems = [{ v: sumFrac === null ? null : sumFrac.toString() }];

            return [
                {
                    type: 'plane',
                    name: '点と多項式',
                    points: planePoints,
                    lines: [...sumLineSegments, ...termLineSegments],
                    fitLines: false,
                },
                {
                    type: 'table',
                    name: '各項',
                    head: ['i', 'x_i', 'y_i', 'L_i(X)', 'y_i L_i(X)'],
                    rows: tableRows,
                },
                { type: 'list', name: 'P(X)', items: listItems, vertical: true },
            ];
        }

        // initial step
        step([], `${n} 点を通る多項式 P の、x = ${X} での値を求める。`, views());

        for (let i = 0; i < n; ++i) {
            currentIndex = i;

            // compute rational L_i(X)
            let num = 1, den = 1;
            for (let j = 0; j < n; ++j) if (j !== i) {
                num *= (X - points[j][0]);
                den *= (points[i][0] - points[j][0]);
            }
            const lFrac = new Frac(num, den);
            lVals[i] = lFrac;
            const tFrac = lFrac.mul(new Frac(points[i][1], 1));
            tVals[i] = tFrac;
            sumFrac = sumFrac === null ? tFrac : sumFrac.add(tFrac);

            const termVals = computeSamples(i);
            for (let k = 0; k < SAMPLE; ++k) sumSamples[k] += termVals[k];

            sumLineSegments = makeSegments(sumSamples, 'use');
            termLineSegments = makeSegments(termVals, 'alt');

            const lStr = lFrac.toString();
            const tStr = tFrac.toString();
            const sStr = sumFrac.toString();
            const xi = points[i][0];
            step(['basis', 'sum'],
                `項 ${i}: L_${i}(x) は x = ${xi} で 1、ほかの点で 0。L_${i}(${X}) = ${lStr}、y_${i} × L_${i}(${X}) = ${tStr}。和は ${sStr}。`,
                views()
            );
        }

        // final step
        currentIndex = -1;
        termLineSegments = [];
        sumLineSegments = makeSegments(sumSamples, 'use');
        finished = true;
        step(['end'], `P(${X}) = ${sumFrac.toString()}。`, views());
        return sumFrac.toString();
    },
});
