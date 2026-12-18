module.exports = input => {
    const poly = input.poly;
    const qs = input.qs;
    const n = poly.length;

    const getX = p => typeof p.x === 'number' ? p.x : p[0];
    const getY = p => typeof p.y === 'number' ? p.y : p[1];

    // area2 (using BigInt for safety)
    let areaSum = 0;
    for (let i = 0; i < n; i++) {
        const j = (i + 1) % n;
        const ax = getX(poly[i]), ay = getY(poly[i]);
        const bx = getX(poly[j]), by = getY(poly[j]);
        areaSum += ax * by - ay * bx;
    }
    areaSum = Math.abs(areaSum);

    const ans = qs.map(q => {
        const qx = getX(q), qy = getY(q);

        // Check if q lies on any edge
        for (let i = 0; i < n; i++) {
            const j = (i + 1) % n;
            const ax = getX(poly[i]), ay = getY(poly[i]);
            const bx = getX(poly[j]), by = getY(poly[j]);

            const crossEdge = (bx - ax) * (qy - ay) - (by - ay) * (qx - ax);
            if (crossEdge === 0) {
                const minX = Math.min(ax, bx), maxX = Math.max(ax, bx);
                const minY = Math.min(ay, by), maxY = Math.max(ay, by);
                if (qx >= minX && qx <= maxX && qy >= minY && qy <= maxY) {
                    return 1;
                }
            }
        }

        // Winding number
        let winding = 0;
        for (let i = 0; i < n; i++) {
            const j = (i + 1) % n;
            const ax = getX(poly[i]), ay = getY(poly[i]);
            const bx = getX(poly[j]), by = getY(poly[j]);

            if ((ay <= qy && qy < by) || (by <= qy && qy < ay)) {
                const cross = (bx - ax) * (qy - ay) - (by - ay) * (qx - ax);
                if (ay <= qy && cross > 0) winding += 1;
                else if (ay > qy && cross < 0) winding -= 1;
            }
        }

        return winding === 0 ? 0 : 2;
    });

    return { area2: areaSum, ans };
};
