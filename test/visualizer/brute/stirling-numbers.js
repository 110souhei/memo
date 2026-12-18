module.exports = input => {
    // Extract N and K whether input is {N, K} or {args: [N, K]}
    let N, K;
    if (Array.isArray(input.args)) {
        [N, K] = input.args;
    } else if ('N' in input && 'K' in input) {
        N = input.N;
        K = input.K;
    } else {
        // If the input format is unexpected, return a string with the reason
        return 'Invalid input format';
    }

    // Helper: Count partitions of N items into exactly K groups (second kind)
    const countSecondKind = (N, K) => {
        if (K < 0 || K > N) return 0;
        let count = 0;
        const assign = new Array(N);
        const rec = (idx, groups) => {
            if (idx === N) {
                if (groups === K) count++;
                return;
            }
            // Place idx into existing group
            for (let g = 0; g < groups; g++) {
                assign[idx] = g;
                rec(idx + 1, groups);
            }
            // Or create a new group
            assign[idx] = groups;
            rec(idx + 1, groups + 1);
        };
        rec(0, 0);
        return count;
    };

    // Helper: Count permutations of N items with exactly K cycles (first kind)
    const countFirstKind = (N, K) => {
        if (K < 0 || K > N) return 0;
        let count = 0;
        const perm = new Array(N);
        const used = new Array(N).fill(false);

        const rec = (idx) => {
            if (idx === N) {
                // Count cycles in permutation 'perm'
                const visited = new Array(N).fill(false);
                let cycles = 0;
                for (let i = 0; i < N; i++) {
                    if (!visited[i]) {
                        cycles++;
                        let cur = i;
                        while (!visited[cur]) {
                            visited[cur] = true;
                            cur = perm[cur];
                        }
                    }
                }
                if (cycles === K) count++;
                return;
            }
            for (let i = 0; i < N; i++) {
                if (!used[i]) {
                    used[i] = true;
                    perm[idx] = i;
                    rec(idx + 1);
                    used[i] = false;
                }
            }
        };

        rec(0);
        return count;
    };

    const second = countSecondKind(N, K);
    const first = countFirstKind(N, K);
    return [second, first];
};
