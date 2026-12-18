module.exports = input => {
    const n = input.length;
    for (let i = 0; i < n; ++i) {
        if (!Array.isArray(input[i]) || input[i].length !== n) {
            throw new Error('invalid matrix');
        }
    }

    let det = 0;
    const perm = new Array(n);
    const used = new Array(n).fill(false);

    function backtrack(depth) {
        if (depth === n) {
            // compute sign via inversion count
            let inv = 0;
            for (let i = 0; i < n; ++i) {
                for (let j = i + 1; j < n; ++j) {
                    if (perm[i] > perm[j]) inv++;
                }
            }
            const sign = (inv & 1) === 0 ? 1 : -1;
            // compute product
            let prod = 1;
            for (let i = 0; i < n; ++i) {
                prod *= input[i][perm[i]];
            }
            det += sign * prod;
            return;
        }
        for (let j = 0; j < n; ++j) {
            if (!used[j]) {
                used[j] = true;
                perm[depth] = j;
                backtrack(depth + 1);
                used[j] = false;
            }
        }
    }

    backtrack(0);
    return det;
};
