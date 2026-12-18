module.exports = ({ a, queries }) => {
    const res = [];
    const arr = a.slice(); // copy original array

    for (const q of queries) {
        const { kind, args } = q;

        if (kind === 'chmin') {
            const [l, r, x] = args;
            // Ensure indices are within bounds
            const start = Math.max(0, Math.min(l, arr.length));
            const end   = Math.max(0, Math.min(r, arr.length));
            for (let i = start; i < end; i++) {
                arr[i] = Math.min(arr[i], x);
            }
        } else if (kind === 'sum') {
            const [l, r] = args;
            const start = Math.max(0, Math.min(l, arr.length));
            const end   = Math.max(0, Math.min(r, arr.length));
            let s = 0;
            for (let i = start; i < end; i++) s += arr[i];
            res.push(s);
        }
        // Unknown kinds are ignored
    }

    return res;
};
