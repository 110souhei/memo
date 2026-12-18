module.exports = (input, result) => {
    const EPS = 1e-7;
    const LIMIT = 100000;
    const { c, rows } = input;
    const baseCons = rows.concat([[-1, 0, 0], [0, -1, 0]]);
    const allCons = baseCons;
    const consWithLimit = baseCons.concat([[1, 1, LIMIT]]);

    const bestFor = (cons) => {
        let best = -Infinity;
        const len = cons.length;
        for (let i = 0; i < len; i++) {
            for (let j = i + 1; j < len; j++) {
                const [a1, a2, b1] = cons[i];
                const [c1, c2, b2] = cons[j];
                const det = a1 * c2 - a2 * c1;
                if (Math.abs(det) < 1e-12) continue;
                const x = (b1 * c2 - a2 * b2) / det;
                const y = (a1 * b2 - b1 * c1) / det;
                let ok = true;
                for (let k = 0; k < len; k++) {
                    const [ta, tb, tc] = cons[k];
                    if (ta * x + tb * y > tc + EPS) {
                        ok = false;
                        break;
                    }
                }
                if (ok) {
                    const val = c[0] * x + c[1] * y;
                    if (val > best) best = val;
                }
            }
        }
        return best;
    };

    const best = bestFor(allCons);
    const bestWithLimit = bestFor(consWithLimit);
    let expected = null;
    if (Number.isFinite(best)) {
        if (bestWithLimit > best + 1e-3) {
            expected = null;
        } else {
            expected = best;
        }
    }

    const res = result;
    if (
        (expected === null && res === null) ||
        (Number.isFinite(expected) &&
            Number.isFinite(res) &&
            Math.abs(expected - res) <= 1e-6)
    ) {
        return res;
    } else {
        return `expected ${expected}`;
    }
};
