module.exports = input => {
    const { p, q, poly } = input;
    const side = a => (q[0] - p[0]) * (a[1] - p[1]) - (q[1] - p[1]) * (a[0] - p[0]);
    const sides = poly.map(side);
    const points = [];
    for (let i = 0; i < poly.length; i++) {
        const a = poly[i];
        const b = poly[(i + 1) % poly.length];
        const si = sides[i];
        const sj = sides[(i + 1) % poly.length];
        if (si >= 0) points.push(a);
        if (si * sj < 0) {
            const t = si / (si - sj);
            const inter = [a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t];
            points.push(inter);
        }
    }
    if (points.length < 3) return 0;
    let cx = 0, cy = 0;
    for (const [x, y] of points) { cx += x; cy += y; }
    cx /= points.length; cy /= points.length;
    points.sort((A, B) => {
        const angA = Math.atan2(A[1] - cy, A[0] - cx);
        const angB = Math.atan2(B[1] - cy, B[0] - cx);
        return angA - angB;
    });
    let sum = 0;
    for (let i = 0; i < points.length; i++) {
        const [x1, y1] = points[i];
        const [x2, y2] = points[(i + 1) % points.length];
        sum += x1 * y2 - y1 * x2;
    }
    const area = Math.abs(sum) / 2;
    return Number(area.toFixed(3));
};
