module.exports = input => {
    const { points, queries } = input;
    const result = [];
    for (let qi = 0; qi < queries.length; qi++) {
        const [x1, y1, x2, y2] = queries[qi];
        let cnt = 0;
        for (let pi = 0; pi < points.length; pi++) {
            const [x, y] = points[pi];
            if (x1 <= x && x <= x2 && y1 <= y && y <= y2) cnt++;
        }
        result.push(cnt);
    }
    return result;
};
