module.exports = input => {
    let best = Infinity;
    for (let i = 0; i < input.length; i++) {
        const [x1, y1] = input[i];
        for (let j = i + 1; j < input.length; j++) {
            const [x2, y2] = input[j];
            const dx = x1 - x2;
            const dy = y1 - y2;
            const d2 = dx * dx + dy * dy;
            if (d2 < best) best = d2;
        }
    }
    return best;
};
