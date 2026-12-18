module.exports = input => {
    const [qx, qy] = input.q;
    const poly = input.poly;
    const qxBig = BigInt(qx);
    const qyBig = BigInt(qy);
    let right = -1;
    let left = -1;
    for (let i = 0; i < poly.length; i++) {
        const [ix, iy] = poly[i];
        const ixBig = BigInt(ix) - qxBig;
        const iyBig = BigInt(iy) - qyBig;
        let okRight = true;
        let okLeft = true;
        for (let k = 0; k < poly.length; k++) {
            const [kx, ky] = poly[k];
            const kxBig = BigInt(kx) - qxBig;
            const kyBig = BigInt(ky) - qyBig;
            const cross = ixBig * kyBig - iyBig * kxBig;
            if (cross < 0n) okRight = false;
            if (cross > 0n) okLeft = false;
            if (!okRight && !okLeft) break;
        }
        if (okRight && right === -1) right = i;
        if (okLeft && left === -1) left = i;
    }
    return [right, left];
};
