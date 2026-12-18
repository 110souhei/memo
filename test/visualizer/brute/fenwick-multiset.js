module.exports = input => {
    const arr = [];
    const result = [];
    for (const q of input) {
        const { kind, args } = q;
        if (kind === 'insert') {
            arr.push(args[0]);
        } else if (kind === 'erase') {
            const x = args[0];
            const idx = arr.indexOf(x);
            if (idx !== -1) arr.splice(idx, 1);
        } else if (kind === 'rank') {
            const x = args[0];
            let cnt = 0;
            for (const v of arr) {
                if (v < x) cnt++;
            }
            result.push(cnt);
        } else if (kind === 'kth') {
            const k = args[0];
            if (k >= arr.length) {
                result.push(-1);
            } else {
                const sorted = [...arr].sort((a, b) => a - b);
                result.push(sorted[k]);
            }
        }
    }
    return result;
};
