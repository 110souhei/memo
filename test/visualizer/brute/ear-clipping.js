module.exports = (input, result) => {
    const n = input.length;
    if (!Array.isArray(result) || result.length !== n - 2) {
        return 'invalid number of triangles';
    }
    const vertices = input;
    const edges = [];
    for (let i = 0; i < n; i++) {
        edges.push([i, (i + 1) % n]);
    }
    const isEdge = (a, b) => {
        for (const [u, v] of edges) {
            if ((a === u && b === v) || (a === v && b === u)) return true;
        }
        return false;
    };
    const cross = (ax, ay, bx, by, cx, cy) =>
        (bx - ax) * (cy - ay) - (by - ay) * (cx - ax);
    const area2 = (i, j, k) => {
        const [xi, yi] = vertices[i];
        const [xj, yj] = vertices[j];
        const [xk, yk] = vertices[k];
        return cross(xi, yi, xj, yj, xk, yk);
    };
    const polygonArea2 = () => {
        let sum = 0;
        for (let i = 0; i < n; i++) {
            const [xi, yi] = vertices[i];
            const [xj, yj] = vertices[(i + 1) % n];
            sum += xi * yj - xj * yi;
        }
        return Math.abs(sum);
    };
    // Check triangles
    let totalArea = 0;
    for (let t = 0; t < result.length; t++) {
        const tri = result[t];
        if (!Array.isArray(tri) || tri.length !== 3) return 'triangle not 3 indices';
        const [a, b, c] = tri;
        if (a === b || b === c || a === c) return 'duplicate indices in a triangle';
        if (a < 0 || a >= n || b < 0 || b >= n || c < 0 || c >= n)
            return 'index out of bounds';
        const ar = area2(a, b, c);
        if (ar === 0) return 'zero area triangle';
        totalArea += Math.abs(ar);
    }
    if (totalArea !== polygonArea2()) return 'area mismatch';

    // Point in polygon test
    const pointOnEdge = (px, py, ix, iy, jx, jy) => {
        const crossp = (ix - px) * (jy - py) - (iy - py) * (jx - px);
        if (crossp !== 0) return false;
        const minx = Math.min(ix, jx), maxx = Math.max(ix, jx);
        const miny = Math.min(iy, jy), maxy = Math.max(iy, jy);
        return px >= minx && px <= maxx && py >= miny && py <= maxy;
    };
    const pointInPolygon = (px, py) => {
        // on boundary is outside
        for (let i = 0; i < n; i++) {
            const [ix, iy] = vertices[i];
            const [jx, jy] = vertices[(i + 1) % n];
            if (pointOnEdge(px, py, ix, iy, jx, jy)) return false;
        }
        let cnt = 0;
        for (let i = 0; i < n; i++) {
            const [ix, iy] = vertices[i];
            const [jx, jy] = vertices[(i + 1) % n];
            const y1 = iy, y2 = jy;
            if ((py > Math.min(y1, y2)) && (py <= Math.max(y1, y2))) {
                const intersectX = ix + (py - y1) * (jx - ix) / (y2 - y1);
                if (intersectX > px) cnt++;
            }
        }
        return cnt % 2 === 1;
    };

    // Segment intersection
    const orientation = (ax, ay, bx, by, cx, cy) => {
        const val = (by - ay) * (cx - bx) - (bx - ax) * (cy - by);
        return val === 0 ? 0 : (val > 0 ? 1 : 2); // 0=colinear,1=clockwise,2=counterclockwise
    };
    const onSegment = (ax, ay, bx, by, cx, cy) => {
        return Math.min(ax, cx) <= bx && bx <= Math.max(ax, cx) &&
               Math.min(ay, cy) <= by && by <= Math.max(ay, cy);
    };
    const segmentsIntersect = (a1, a2, b1, b2) => {
        const [x1, y1] = a1;
        const [x2, y2] = a2;
        const [x3, y3] = b1;
        const [x4, y4] = b2;
        const o1 = orientation(x1, y1, x2, y2, x3, y3);
        const o2 = orientation(x1, y1, x2, y2, x4, y4);
        const o3 = orientation(x3, y3, x4, y4, x1, y1);
        const o4 = orientation(x3, y3, x4, y4, x2, y2);
        if (o1 !== o2 && o3 !== o4) return true;
        if (o1 === 0 && onSegment(x1, y1, x3, y3, x2, y2)) return true;
        if (o2 === 0 && onSegment(x1, y1, x4, y4, x2, y2)) return true;
        if (o3 === 0 && onSegment(x3, y3, x1, y1, x4, y4)) return true;
        if (o4 === 0 && onSegment(x3, y3, x2, y2, x4, y4)) return true;
        return false;
    };

    // Diagonal validation
    const isDiagonalOk = (a, b) => {
        const [xa, ya] = vertices[a];
        const [xb, yb] = vertices[b];
        for (const [u, v] of edges) {
            if (a === u || a === v || b === u || b === v) continue;
            if (segmentsIntersect([xa, ya], [xb, yb], vertices[u], vertices[v])) return false;
        }
        const midx = (xa + xb) / 2;
        const midy = (ya + yb) / 2;
        if (!pointInPolygon(midx, midy)) return false;
        return true;
    };

    for (const tri of result) {
        const [a, b, c] = tri;
        const sides = [
            [a, b],
            [b, c],
            [c, a],
        ];
        for (const [p, q] of sides) {
            if (isEdge(p, q)) continue;
            if (!isDiagonalOk(p, q)) return `invalid side ${p}-${q}`;
        }
    }
    return result;
};
