module.exports = input => {
    const { n, edges } = input;
    const neighbors = Array.from({ length: n + 1 }, () => new Set());
    for (const { u, v } of edges) {
        neighbors[u + 1].add(v + 1);
        neighbors[v + 1].add(u + 1);
    }

    const popcount = x => {
        let c = 0;
        while (x) {
            x &= x - 1;
            c++;
        }
        return c;
    };

    const isConnected = mask => {
        if (mask === 0) return false;
        let start = 0;
        while (((mask >> start) & 1) === 0) start++;
        const stack = [start];
        let visited = 0;
        while (stack.length) {
            const u = stack.pop();
            visited |= 1 << u;
            for (const v of neighbors[u + 1]) {
                const idx = v - 1;
                if ((mask & (1 << idx)) && !(visited & (1 << idx))) {
                    stack.push(idx);
                }
            }
        }
        return visited === mask;
    };

    const allCandidates = [];
    const totalMask = (1 << n) - 1;
    for (let mask = 1; mask <= totalMask; mask++) {
        const sz = popcount(mask);
        if (sz < 2) continue;
        if (!isConnected(mask)) continue;
        if (sz >= 3) {
            const verts = [];
            for (let i = 0; i < n; i++) {
                if ((mask >> i) & 1) verts.push(i + 1);
            }
            let ok = true;
            for (const v of verts) {
                const newMask = mask & (~(1 << (v - 1)));
                if (!isConnected(newMask)) {
                    ok = false;
                    break;
                }
            }
            if (!ok) continue;
        }
        const block = [];
        for (let i = 0; i < n; i++) if ((mask >> i) & 1) block.push(i + 1);
        allCandidates.push(block);
    }

    const maximal = [];
    for (let i = 0; i < allCandidates.length; i++) {
        const a = allCandidates[i];
        let contained = false;
        for (let j = 0; j < allCandidates.length; j++) {
            if (i === j) continue;
            const b = allCandidates[j];
            if (a.length < b.length) {
                let allIn = true;
                for (const x of a) {
                    if (!b.includes(x)) {
                        allIn = false;
                        break;
                    }
                }
                if (allIn) {
                    contained = true;
                    break;
                }
            }
        }
        if (!contained) maximal.push(a);
    }

    const isolated = [];
    for (let v = 1; v <= n; v++) {
        if (neighbors[v].size === 0) isolated.push([v]);
    }

    const result = maximal.concat(isolated);

    result.sort((a, b) => {
        const len = Math.min(a.length, b.length);
        for (let i = 0; i < len; i++) {
            if (a[i] !== b[i]) return a[i] - b[i];
        }
        return a.length - b.length;
    });

    return result.map(b => b.map(x => x - 1));
};
