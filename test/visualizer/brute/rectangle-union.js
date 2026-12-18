module.exports = input => {
    let count = 0;
    for (let x = 0; x < 20; x++) {
        for (let y = 0; y < 20; y++) {
            for (const rect of input) {
                let x1, y1, x2, y2;
                if (Array.isArray(rect)) {
                    [x1, y1, x2, y2] = rect;
                } else {
                    ({x1, y1, x2, y2} = rect);
                }
                if (x1 <= x && x < x2 && y1 <= y && y < y2) {
                    count++;
                    break;
                }
            }
        }
    }
    return count;
};
