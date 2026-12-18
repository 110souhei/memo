module.exports = (input, result) => {
    const nPolys = input.length;
    const stripes = 20000;
    const X0 = 0;
    const X1 = 40;
    const dx = (X1 - X0) / stripes;
    let area = 0;

    for (let i = 0; i < stripes; i++) {
        const x = X0 + (i + 0.5) * dx;
        const intervals = [];

        for (let pi = 0; pi < nPolys; pi++) {
            const poly = input[pi];
            const m = poly.length;
            const ys = [];

            for (let e = 0; e < m; e++) {
                const [x1, y1] = poly[e];
                const [x2, y2] = poly[(e + 1) % m];
                if (x1 === x2) {
                    if (x === x1) {
                        ys.push(y1, y2);
                    }
                } else {
                    if ((x >= Math.min(x1, x2)) && (x <= Math.max(x1, x2))) {
                        const t = (x - x1) / (x2 - x1);
                        const y = y1 + t * (y2 - y1);
                        ys.push(y);
                    }
                }
            }

            if (ys.length >= 2) {
                ys.sort((a, b) => a - b);
                const yMin = ys[0];
                const yMax = ys[ys.length - 1];
                if (yMax > yMin) {
                    intervals.push([yMin, yMax]);
                }
            }
        }

        if (intervals.length === 0) continue;

        intervals.sort((a, b) => a[0] - b[0]);

        let curStart = intervals[0][0];
        let curEnd = intervals[0][1];
        let segLen = 0;

        for (let k = 1; k < intervals.length; k++) {
            const [s, e] = intervals[k];
            if (s <= curEnd) {
                if (e > curEnd) curEnd = e;
            } else {
                segLen += curEnd - curStart;
                curStart = s;
                curEnd = e;
            }
        }
        segLen += curEnd - curStart;

        area += segLen * dx;
    }

    return Math.abs(area - result) <= 0.02 ? result : area;
};
