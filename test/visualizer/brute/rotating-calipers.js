module.exports = input => {
    let max = 0;
    const n = input.length;
    for (let i = 0; i < n; i++) {
        const [x1, y1] = input[i];
        for (let j = i + 1; j < n; j++) {
            const [x2, y2] = input[j];
            const dx = x1 - x2;
            const dy = y1 - y2;
            const d2 = dx * dx + dy * dy;
            if (d2 > max) max = d2;
        }
    }
    return max;
};
