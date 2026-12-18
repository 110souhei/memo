module.exports = (input, result) => {
    const tolBox = 1e-6, tolDist = 1e-6, tolCross = 1e-6, tolArea = 1e-5;
    const n = input.length;
    if (!Array.isArray(result) || result.length !== n) {
        return `length mismatch: expected ${n} polygons, got ${result ? result.length : 'undefined'}`;
    }

    const boxMin = -3, boxMax = 23;
    let totalArea = 0;

    const shoelaceArea = (poly) => {
        let a = 0;
        const m = poly.length;
        for (let i = 0; i < m; i++) {
            const [x1, y1] = poly[i];
            const [x2, y2] = poly[(i + 1) % m];
            a += x1 * y2 - x2 * y1;
        }
        return Math.abs(a) * 0.5;
    };

    const dist = (p, q) => Math.hypot(p[0] - q[0], p[1] - q[1]);

    const containsPoint = (poly, pt) => {
        let sign = 0;
        const m = poly.length;
        for (let i = 0; i < m; i++) {
            const [x1, y1] = poly[i];
            const [x2, y2] = poly[(i + 1) % m];
            const cross = (x2 - x1) * (pt[1] - y1) - (y2 - y1) * (pt[0] - x1);
            if (Math.abs(cross) <= tolCross) continue;
            const c = cross > 0 ? 1 : -1;
            if (sign === 0) sign = c;
            if (c !== sign) return false;
        }
        return true;
    };

    // Vertex bounds and local distance checks
    for (let i = 0; i < n; i++) {
        const site = input[i];
        const poly = result[i];
        if (!Array.isArray(poly)) return `polygon ${i} is not an array`;
        const area = shoelaceArea(poly);
        totalArea += area;
        for (let j = 0; j < poly.length; j++) {
            const v = poly[j];
            if (v[0] < boxMin - tolBox || v[0] > boxMax + tolBox ||
                v[1] < boxMin - tolBox || v[1] > boxMax + tolBox) {
                return `vertex ${j} of site ${i} out of bounds: (${v[0]},${v[1]})`;
            }
            const d0 = dist(v, site);
            for (let k = 0; k < n; k++) if (k !== i) {
                const d1 = dist(v, input[k]);
                if (d0 > d1 + tolDist) {
                    return `vertex ${j} of site ${i} closer to site ${k}`;
                }
            }
        }
    }

    if (Math.abs(totalArea - 676) > tolArea) {
        return `total area ${totalArea} differs from 676`;
    }

    // Grid point checks
    for (let xi = -3; xi <= 22; xi++) {
        for (let yi = -3; yi <= 22; yi++) {
            const pt = [xi + 0.37, yi + 0.41];
            let minDist = Infinity, secondMin = Infinity, minIdx = -1;
            for (let i = 0; i < n; i++) {
                const d = dist(pt, input[i]);
                if (d < minDist) {
                    secondMin = minDist;
                    minDist = d;
                    minIdx = i;
                } else if (d < secondMin) {
                    secondMin = d;
                }
            }
            if (secondMin - minDist > tolDist) {
                const poly = result[minIdx];
                if (!containsPoint(poly, pt)) {
                    return `point (${pt[0]},${pt[1]}) not in cell of site ${minIdx}`;
                }
            }
        }
    }

    return result;
};
