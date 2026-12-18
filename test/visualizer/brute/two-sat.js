module.exports = (input, result) => {
    const { n, clauses } = input;

    const evalLit = (lit, assignment) => {
        const idx = Math.abs(lit) - 1;
        if (idx < 0 || idx >= n) return null;
        const val = assignment[idx];
        return lit > 0 ? val : !val;
    };

    const satisfiesAll = (assignment) => {
        for (const [a, b] of clauses) {
            if (!evalLit(a, assignment) && !evalLit(b, assignment)) {
                return false;
            }
        }
        return true;
    };

    // Validate result if it is an array
    if (Array.isArray(result)) {
        if (result.length !== n) return 'result length mismatch';
        for (let i = 0; i < n; i++) {
            if (typeof result[i] !== 'boolean') return 'result contains non-boolean';
        }
        if (!satisfiesAll(result)) return 'result does not satisfy all clauses';
        return result;
    }

    // result should be null
    if (result === null) {
        // Check for existence of any satisfying assignment
        const limit = 1 << n;
        for (let mask = 0; mask < limit; mask++) {
            const assignment = new Array(n);
            for (let i = 0; i < n; i++) {
                assignment[i] = !!(mask & (1 << i));
            }
            if (satisfiesAll(assignment)) return 'result is null but a satisfying assignment exists';
        }
        return result;
    }

    return 'result is neither an array nor null';
};
