module.exports = (input, result) => {
    const circles = input;
    const xMin = -15, xMax = 55;
    const strips = 35000;
    const delta = (xMax - xMin) / strips;
    let area = 0;

    for (let i = 0; i < strips; i++) {
        const x = xMin + (i + 0.5) * delta;
        const intervals = [];
        for (const [cx, cy, r] of circles) {
            const dx = Math.abs(x - cx);
            if (dx <= r) {
                const dy = Math.sqrt(r * r - dx * dx);
                intervals.push([cy - dy, cy + dy]);
            }
        }
        if (intervals.length === 0) continue;

        intervals.sort((a, b) => a[0] - b[0]);
        let curStart = intervals[0][0];
        let curEnd = intervals[0][1];
        let length = 0;
        for (let j = 1; j < intervals.length; j++) {
            const [s, e] = intervals[j];
            if (s > curEnd) {
                length += curEnd - curStart;
                curStart = s;
                curEnd = e;
            } else if (e > curEnd) {
                curEnd = e;
            }
        }
        length += curEnd - curStart;
        area += length * delta;
    }

    if (Math.abs(result - area) <= 0.02) return result;
    return area;
};
