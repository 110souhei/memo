module.exports = input => {
    const A = input.A;
    const B = input.B;
    const points = [];
    for (let i = 0; i < A.length; i++) {
        const ax = A[i][0];
        const ay = A[i][1];
        for (let j = 0; j < B.length; j++) {
            points.push([ax + B[j][0], ay + B[j][1]]);
        }
    }
    if (points.length === 0) return [];
    points.sort((p, q) => (p[0] === q[0] ? p[1] - q[1] : p[0] - q[0]));
    const cross = (o, a, b) => (a[0] - o[0]) * (b[1] - o[1]) - (a[1] - o[1]) * (b[0] - o[0]);
    const lower = [];
    for (let p of points) {
        while (lower.length >= 2 && cross(lower[lower.length - 2], lower[lower.length - 1], p) <= 0) {
            lower.pop();
        }
        lower.push(p);
    }
    const upper = [];
    for (let i = points.length - 1; i >= 0; i--) {
        const p = points[i];
        while (upper.length >= 2 && cross(upper[upper.length - 2], upper[upper.length - 1], p) <= 0) {
            upper.pop();
        }
        upper.push(p);
    }
    lower.pop();
    upper.pop();
    const hull = lower.concat(upper);
    if (hull.length === 0) return points;
    let idx = 0;
    for (let i = 1; i < hull.length; i++) {
        if (hull[i][1] < hull[idx][1] || (hull[i][1] === hull[idx][1] && hull[i][0] < hull[idx][0])) {
            idx = i;
        }
    }
    const rotated = hull.slice(idx).concat(hull.slice(0, idx));
    return rotated;
};
