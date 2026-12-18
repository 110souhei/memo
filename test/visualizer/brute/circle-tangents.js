module.exports = (input, result) => {
    const c1 = input.circles[0];
    const c2 = input.circles[1];
    const x1 = c1.x, y1 = c1.y, r1 = c1.r;
    const x2 = c2.x, y2 = c2.y, r2 = c2.r;

    const dx = x2 - x1;
    const dy = y2 - y1;
    const D = dx * dx + dy * dy;

    const diffR = r1 - r2;
    const diffR2 = diffR * diffR;
    const sumR  = r1 + r2;
    const sumR2 = sumR * sumR;

    const eps = 1e-9;
    const expectedOuter = (D > diffR2 + eps) ? 2
                         : (Math.abs(D - diffR2) <= eps) ? 1
                         : 0;
    const expectedInner = (D > sumR2 + eps) ? 2
                         : (Math.abs(D - sumR2) <= eps) ? 1
                         : 0;

    if (result.outer !== expectedOuter) {
        return `Expected outer ${expectedOuter} but got ${result.outer}`;
    }
    if (result.inner !== expectedInner) {
        return `Expected inner ${expectedInner} but got ${result.inner}`;
    }

    const total = result.outer + result.inner;
    if (!Array.isArray(result.lines) || result.lines.length !== total) {
        return `Expected ${total} lines but got ${result.lines ? result.lines.length : 'undefined'}`;
    }

    for (let i = 0; i < result.lines.length; ++i) {
        const line = result.lines[i];
        if (!Array.isArray(line) || line.length !== 4) {
            return `Line ${i} is malformed`;
        }
        const [ax, ay, bx, by] = line;
        const da1 = Math.hypot(ax - x1, ay - y1);
        if (Math.abs(da1 - r1) > 1e-6) {
            return `Line ${i} point A distance mismatch: expected ${r1} got ${da1}`;
        }
        const db1 = Math.hypot(bx - x2, by - y2);
        if (Math.abs(db1 - r2) > 1e-6) {
            return `Line ${i} point B distance mismatch: expected ${r2} got ${db1}`;
        }
        const dab = Math.hypot(bx - ax, by - ay);
        if (dab > 1e-6) {
            // Orthogonality checks
            const vxy = [bx - ax, by - ay];
            const ca  = [ax - x1, ay - y1];
            const cb  = [bx - x2, by - y2];
            const dot1 = vxy[0] * ca[0] + vxy[1] * ca[1];
            const dot2 = vxy[0] * cb[0] + vxy[1] * cb[1];
            if (Math.abs(dot1) > 1e-5) {
                return `Line ${i} not orthogonal to circle 1 center`;
            }
            if (Math.abs(dot2) > 1e-5) {
                return `Line ${i} not orthogonal to circle 2 center`;
            }
        }
    }

    return result;
};
