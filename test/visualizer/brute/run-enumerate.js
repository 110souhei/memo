module.exports = input => {
    const S = input;
    const n = S.length;
    const result = [];

    for (let L = 0; L < n; L++) {
        for (let R = L + 2; R <= n; R++) {
            const maxP = Math.floor((R - L) / 2);
            let found = false;
            for (let p = 1; p <= maxP; p++) {
                let equal = true;
                for (let i = L; i < R - p; i++) {
                    if (S[i] !== S[i + p]) {
                        equal = false;
                        break;
                    }
                }
                if (!equal) continue;
                // smallest p found for this L,R
                const canExtendLeft = L > 0 && S[L - 1] === S[L - 1 + p];
                const canExtendRight = R < n && S[R] === S[R - p];
                if (!canExtendLeft && !canExtendRight) {
                    result.push([p, L, R]);
                }
                found = true;
                break; // no need to check larger p
            }
        }
    }

    result.sort((a, b) => a[0] - b[0] || a[1] - b[1]);
    return result;
};
