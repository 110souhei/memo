module.exports = input => {
    // Helpers
    const abs = n => (n < 0n ? -n : n);
    const gcd = (a, b) => {
        a = abs(a); b = abs(b);
        while (b !== 0n) [a, b] = [b, a % b];
        return a;
    };
    const toBigInt = v => {
        if (typeof v === 'bigint') return v;
        if (typeof v === 'number') return BigInt(v);
        if (typeof v === 'string') return BigInt(v);
        throw new Error('Invalid number');
    };
    const normalize = f => {
        let n = f.num, d = f.den;
        if (d < 0n) { n = -n; d = -d; }
        if (n === 0n) return { num: 0n, den: 1n };
        const g = gcd(n, d);
        return { num: n / g, den: d / g };
    };
    const frac = (n, d) => normalize({ num: toBigInt(n), den: toBigInt(d) });
    const add = (a, b) => normalize({
        num: a.num * b.den + b.num * a.den,
        den: a.den * b.den
    });
    const sub = (a, b) => normalize({
        num: a.num * b.den - b.num * a.den,
        den: a.den * b.den
    });
    const mul = (a, b) => normalize({
        num: a.num * b.num,
        den: a.den * b.den
    });
    const div = (a, b) => normalize({
        num: a.num * b.den,
        den: a.den * b.num
    });

    // Parse input
    const X = toBigInt(input.X);
    const pts = input.points;
    const n = pts.length;
    const xs = new Array(n);
    const ys = new Array(n);
    for (let i = 0; i < n; i++) {
        const p = pts[i];
        if (Array.isArray(p) && p.length >= 2) {
            xs[i] = toBigInt(p[0]);
            ys[i] = toBigInt(p[1]);
        } else if (p && typeof p === 'object' && 'x' in p && 'y' in p) {
            xs[i] = toBigInt(p.x);
            ys[i] = toBigInt(p.y);
        } else throw new Error('point format');
    }

    // Build augmented matrix
    const M = Array.from({ length: n }, () => Array(n + 1));
    for (let i = 0; i < n; i++) {
        let pow = frac(1n, 1n);
        for (let k = 0; k < n; k++) {
            M[i][k] = pow;
            pow = mul(pow, frac(xs[i], 1n));
        }
        M[i][n] = frac(ys[i], 1n);
    }

    // Gaussian elimination
    for (let i = 0; i < n; i++) {
        // Find pivot
        let pivotRow = -1;
        for (let r = i; r < n; r++) {
            if (M[r][i].num !== 0n) { pivotRow = r; break; }
        }
        if (pivotRow === -1) throw new Error('Singular matrix');
        if (pivotRow !== i) {
            const tmp = M[i];
            M[i] = M[pivotRow];
            M[pivotRow] = tmp;
        }
        const pivot = M[i][i];
        for (let col = i; col <= n; col++) M[i][col] = div(M[i][col], pivot);
        for (let r = 0; r < n; r++) {
            if (r === i) continue;
            const factor = M[r][i];
            if (factor.num === 0n) continue;
            for (let col = i; col <= n; col++) {
                M[r][col] = sub(M[r][col], mul(factor, M[i][col]));
            }
        }
    }

    // Coefficients
    const coeffs = M.map(row => row[n]);

    // Evaluate polynomial at X
    let result = frac(0n, 1n);
    let Xpow = frac(1n, 1n);
    for (let k = 0; k < n; k++) {
        result = add(result, mul(coeffs[k], Xpow));
        Xpow = mul(Xpow, frac(X, 1n));
    }

    // Output
    if (result.den === 1n) return result.num.toString();
    return `${result.num.toString()}/${result.den.toString()}`;
};
