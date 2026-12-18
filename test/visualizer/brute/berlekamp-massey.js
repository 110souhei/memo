'use strict';
module.exports = (input, result) => {
    const a = input.map(v => ((v % 7) + 7) % 7);
    const N = a.length;

    const minimal = (() => {
        // L = 0
        if (a.every(v => v === 0)) return [];
        for (let L = 1; L <= N; L++) {
            const total = Math.pow(7, L);
            for (let idx = 0; idx < total; idx++) {
                const c = new Array(L);
                let tmp = idx;
                for (let pos = 0; pos < L; pos++) {
                    c[pos] = tmp % 7;
                    tmp = Math.floor(tmp / 7);
                }
                let ok = true;
                for (let i = L; i < N; i++) {
                    let sum = 0;
                    for (let j = 1; j <= L; j++) {
                        sum = (sum + c[j - 1] * a[i - j]) % 7;
                    }
                    if (sum !== a[i]) {
                        ok = false;
                        break;
                    }
                }
                if (ok) return c;
            }
        }
        return null;
    })();

    if (!minimal) return 'No recurrence found';
    if (!Array.isArray(result)) return `Result must be array`;
    if (result.length !== minimal.length) {
        return `Wrong length: expected ${minimal.length} got ${result.length}`;
    }
    // 最短の漸化式は一意とは限らない (2L > N のとき) ので、満たすかどうかを確かめる
    const L = minimal.length;
    if (!result.every(v => Number.isInteger(v) && v >= 0 && v <= 6)) return 'Coefficients must be 0..6';
    for (let i = L; i < N; i++) {
        let sum = 0;
        for (let j = 1; j <= L; j++) sum = (sum + result[j - 1] * a[i - j]) % 7;
        if (sum !== a[i]) return `The recurrence fails at ${i}: predicts ${sum}, actual ${a[i]}`;
    }
    return result;
};
