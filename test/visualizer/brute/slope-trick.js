module.exports = input => {
    const minX = -40;
    const maxX = 60;
    const size = maxX - minX + 1;
    const f = new Array(size).fill(0);
    const mapIdx = x => x - minX;

    for (const op of input.queries || input) {
        const { kind, args } = op;
        if (kind === 'abs') {
            for (let x = minX; x <= maxX; x++) {
                f[mapIdx(x)] += Math.abs(x - args[0]);
            }
        } else if (kind === 'right') {
            for (let x = minX; x <= maxX; x++) {
                f[mapIdx(x)] += Math.max(0, x - args[0]);
            }
        } else if (kind === 'left') {
            for (let x = minX; x <= maxX; x++) {
                f[mapIdx(x)] += Math.max(0, args[0] - x);
            }
        } else if (kind === 'pmin') {
            for (let i = 1; i < size; i++) {
                f[i] = Math.min(f[i], f[i - 1]);
            }
        } else if (kind === 'smin') {
            for (let i = size - 2; i >= 0; i--) {
                f[i] = Math.min(f[i], f[i + 1]);
            }
        }
    }

    let minVal = f[0];
    let lo = null;
    let hi = null;
    for (let i = 0; i < size; i++) {
        if (f[i] < minVal) minVal = f[i];
    }
    for (let i = 0; i < size; i++) {
        if (f[i] === minVal) {
            const x = minX + i;
            if (x === minX) lo = null; else lo = x;
            break;
        }
    }
    for (let i = size - 1; i >= 0; i--) {
        if (f[i] === minVal) {
            const x = minX + i;
            if (x === maxX) hi = null; else hi = x;
            break;
        }
    }
    return { min: minVal, lo, hi };
};
