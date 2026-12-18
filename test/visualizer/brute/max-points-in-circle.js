module.exports = input => {
    const r = input.r;
    const points = input.points;
    const eps = 1e-7;
    const rSq = r * r;
    const centers = [];
    const n = points.length;
    for (let i = 0; i < n; i++) {
        centers.push(points[i]);
    }
    for (let i = 0; i < n; i++) {
        const p1 = points[i];
        for (let j = i + 1; j < n; j++) {
            const p2 = points[j];
            const dx = p2[0] - p1[0];
            const dy = p2[1] - p1[1];
            const dSq = dx * dx + dy * dy;
            const d = Math.sqrt(dSq);
            if (d > 2 * r + 1e-9) continue;
            if (d === 0) continue;
            const mx = (p1[0] + p2[0]) / 2;
            const my = (p1[1] + p2[1]) / 2;
            const h = Math.sqrt(r * r - (d / 2) * (d / 2));
            const ux = -dy / d;
            const uy = dx / d;
            centers.push([mx + ux * h, my + uy * h]);
            centers.push([mx - ux * h, my - uy * h]);
        }
    }
    let best = 0;
    for (const c of centers) {
        let count = 0;
        for (let k = 0; k < n; k++) {
            const dxc = points[k][0] - c[0];
            const dyc = points[k][1] - c[1];
            if (Math.sqrt(dxc * dxc + dyc * dyc) <= r + eps) {
                count++;
            }
        }
        if (count > best) best = count;
    }
    return best;
};
