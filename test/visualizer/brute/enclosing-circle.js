module.exports = input => {
    const points = input;
    const n = points.length;
    if (n <= 1) return Number(0.0.toFixed(4));
    const eps = 1e-7;
    let best = Infinity;

    const dist2 = (p, q) => {
        const dx = p[0] - q[0];
        const dy = p[1] - q[1];
        return dx * dx + dy * dy;
    };

    const allInside = (cx, cy, r) => {
        const r2 = r * r + eps;
        for (let k = 0; k < n; k++) {
            const p = points[k];
            const dx = p[0] - cx;
            const dy = p[1] - cy;
            if (dx * dx + dy * dy > r2) return false;
        }
        return true;
    };

    // Check all pairs as diameter
    for (let i = 0; i < n; i++) {
        for (let j = i + 1; j < n; j++) {
            const xi = points[i][0], yi = points[i][1];
            const xj = points[j][0], yj = points[j][1];
            const cx = (xi + xj) / 2;
            const cy = (yi + yj) / 2;
            const r = Math.sqrt(dist2(points[i], points[j])) / 2;
            if (allInside(cx, cy, r) && r < best) best = r;
        }
    }

    // Check all triples (circumcircle)
    for (let i = 0; i < n; i++) {
        for (let j = i + 1; j < n; j++) {
            for (let k = j + 1; k < n; k++) {
                const x1 = points[i][0], y1 = points[i][1];
                const x2 = points[j][0], y2 = points[j][1];
                const x3 = points[k][0], y3 = points[k][1];
                const D = 2 * (x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2));
                if (Math.abs(D) < 1e-9) continue; // collinear
                const ux = ((x1 * x1 + y1 * y1) * (y2 - y3) +
                            (x2 * x2 + y2 * y2) * (y3 - y1) +
                            (x3 * x3 + y3 * y3) * (y1 - y2)) / D;
                const uy = ((x1 * x1 + y1 * y1) * (x3 - x2) +
                            (x2 * x2 + y2 * y2) * (x1 - x3) +
                            (x3 * x3 + y3 * y3) * (x2 - x1)) / D;
                const r = Math.sqrt((ux - x1) ** 2 + (uy - y1) ** 2);
                if (allInside(ux, uy, r) && r < best) best = r;
            }
        }
    }

    return Number(best.toFixed(4));
};
