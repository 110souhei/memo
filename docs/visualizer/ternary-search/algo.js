Viz.define({
    inputHelp: 'f(0), f(1), ... を空白区切りで (3〜16 個、0〜40、隣どうしの差が増えていく列)。',
    presets: [
        { name: '基本の例', text: '30 22 15 10 6 3 2 2 4 9 15 23 32' },
        { name: '端が最小', text: '2 4 7 11 16 22 29 37' },
        { name: '平らな谷', text: '20 12 6 3 3 3 3 5 9 14' },
    ],
    random() {
        const n = 12;                    // length 12
        const diffs = [];
        for (let i = 1; i < n; i++) diffs.push(Viz.rand(-6, 6));
        diffs.sort((a, b) => a - b);
        const f = Array(n).fill(0);
        for (let i = 1; i < n; i++) f[i] = f[i - 1] + diffs[i - 1];
        const minVal = Math.min(...f);
        const shift = Viz.rand(0, 3) - minVal;
        for (let i = 0; i < n; i++) f[i] += shift;
        if (Math.max(...f) > 40) return this.random(); // retry
        return f.join(' ');
    },
    parse(text) {
        const f = Viz.parseArray(text, { min: 3, max: 16, lo: 0, hi: 40 });
        // check convexity (differences non‑decreasing)
        for (let i = 2; i < f.length; i++) {
            if (f[i] - f[i - 1] < f[i - 1] - f[i - 2]) {
                Viz.fail('隣どうしの差が増えていく (凸な) 列にしてください');
            }
        }
        return f;
    },
    run(f, step) {
        const N = f.length;
        let lo = 0, hi = N - 1;

        function mid(lo, hi) {
            const d = Math.floor((hi - lo) / 3);
            return [lo + d, hi - d];
        }

        function makeViews(lo, hi, m1, m2, minIdx) {
            const from = lo, to = hi;
            const maxInRange = Math.max(...f.slice(from, to + 1));
            const vals = f.map((v, idx) => {
                let state = '';
                if (idx < from || idx > to) state = 'off';
                if (idx === minIdx) state = 'done';
                else if ((m1 !== null && idx === m1) || (m2 !== null && idx === m2))
                    state += ' cur';
                return { v, label: idx, state: state.trim() };
            });
            return [
                {
                    type: 'bars',
                    name: 'f(x)',
                    values: vals,
                    boxes: [{ from, to, height: maxInRange, state: 'range' }]
                },
                { type: 'list', name: '区間', items: [`lo = ${lo}`, `hi = ${hi}`], vertical: true }
            ];
        }

        // initial state
        let [m1, m2] = mid(lo, hi);
        step([], `区間 [${lo}, ${hi}] から始める。`, makeViews(lo, hi, m1, m2, null));

        while (hi - lo >= 3) {
            [m1, m2] = mid(lo, hi);
            const a = f[m1], b = f[m2];
            if (a > b) {
                const newLo = m1 + 1;
                step(
                    ['loop', 'left'],
                    `[${lo}, ${hi}]: f(${m1}) = ${a} > f(${m2}) = ${b} なので、最小は ${m1} より右。lo = ${newLo}。`,
                    makeViews(newLo, hi, m1, m2, null)
                );
                lo = newLo;
            } else {
                const newHi = m2 - 1;
                step(
                    ['loop', 'right'],
                    `[${lo}, ${hi}]: f(${m1}) = ${a} ≤ f(${m2}) = ${b} なので、最小の値は ${m2} より左にもある。hi = ${newHi}。`,
                    makeViews(lo, newHi, m1, m2, null)
                );
                hi = newHi;
            }
        }

        // check step
        let minVal = Infinity, minIdx = -1;
        const remain = [];
        for (let i = lo; i <= hi; i++) {
            remain.push(`f(${i}) = ${f[i]}`);
            if (f[i] < minVal) {
                minVal = f[i];
                minIdx = i;
            }
        }
        const msg = `残りの ${remain.join(', ')} を全部調べると、最小は f(${minIdx}) = ${minVal}。`;
        step(['check'], msg, makeViews(lo, hi, null, null, minIdx));

        return minVal;
    }
});
