module.exports = input => {
    const EPS = 1e-9;
    const MIN_DIST2 = EPS * EPS;

    const fromPoly = poly => {
        const res = [];
        for (const v of poly) {
            if (Array.isArray(v)) res.push([v[0], v[1]]);
            else res.push([v.x, v.y]);
        }
        return res;
    };

    const cross2 = (a, b) => a[0] * b[1] - a[1] * b[0];

    const pointInsideConvex = (p, poly) => {
        let sign = 0;
        const n = poly.length;
        for (let i = 0; i < n; i++) {
            const a = poly[i];
            const b = poly[(i + 1) % n];
            const edge = [b[0] - a[0], b[1] - a[1]];
            const vp = [p[0] - a[0], p[1] - a[1]];
            const cr = cross2(edge, vp);
            let cur;
            if (cr > EPS) cur = 1;
            else if (cr < -EPS) cur = -1;
            else cur = 0;
            if (cur !== 0) {
                if (sign === 0) sign = cur;
                else if (sign !== cur) return false;
            }
        }
        return true;
    };

    const segmentIntersection = (p1, p2, q1, q2) => {
        const r = [p2[0] - p1[0], p2[1] - p1[1]];
        const s = [q2[0] - q1[0], q2[1] - q1[1]];
        const denom = cross2(r, s);
        if (Math.abs(denom) < 1e-12) return null;
        const qp = [q1[0] - p1[0], q1[1] - p1[1]];
        const t = cross2(qp, s) / denom;
        const u = cross2(qp, r) / denom;
        if (t >= -1e-12 && t <= 1 + 1e-12 && u >= -1e-12 && u <= 1 + 1e-12) {
            return [p1[0] + t * r[0], p1[1] + t * r[1]];
        }
        return null;
    };

    const dedup = points => {
        const uniq = [];
        for (const p of points) {
            let found = false;
            for (const q of uniq) {
                const dx = p[0] - q[0];
                const dy = p[1] - q[1];
                if (dx * dx + dy * dy < MIN_DIST2) {
                    found = true;
                    break;
                }
            }
            if (!found) uniq.push(p);
        }
        return uniq;
    };

    const A = fromPoly(input.A);
    const B = fromPoly(input.B);

    const candidates = [];

    for (const p of A) if (pointInsideConvex(p, B)) candidates.push(p);
    for (const p of B) if (pointInsideConvex(p, A)) candidates.push(p);

    const na = A.length;
    const nb = B.length;
    for (let i = 0; i < na; i++) {
        const a1 = A[i];
        const a2 = A[(i + 1) % na];
        for (let j = 0; j < nb; j++) {
            const b1 = B[j];
            const b2 = B[(j + 1) % nb];
            const inter = segmentIntersection(a1, a2, b1, b2);
            if (inter) candidates.push(inter);
        }
    }

    const points = dedup(candidates);

    if (points.length < 3) return 0;

    let cx = 0, cy = 0;
    for (const p of points) {
        cx += p[0];
        cy += p[1];
    }
    cx /= points.length;
    cy /= points.length;

    points.sort((p, q) => {
        const angP = Math.atan2(p[1] - cy, p[0] - cx);
        const angQ = Math.atan2(q[1] - cy, q[0] - cx);
        return angP - angQ;
    });

    let area2 = 0;
    const m = points.length;
    for (let i = 0; i < m; i++) {
        const p = points[i];
        const q = points[(i + 1) % m];
        area2 += p[0] * q[1] - p[1] * q[0];
    }
    const area = Math.abs(area2) / 2;
    return Math.round(area * 1e6) / 1e6;
};
