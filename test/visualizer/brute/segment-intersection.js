const one = input => {
  const [A, B, C, D] = input;
  const [Ax, Ay] = A;
  const [Bx, By] = B;
  const [Cx, Cy] = C;
  const [Dx, Dy] = D;

  const ABx = Bx - Ax;
  const ABy = By - Ay;
  const DCx = Dx - Cx;
  const DCy = Dy - Cy;

  const cross = (px, py, qx, qy) => px * qy - py * qx;

  const den = cross(ABx, ABy, DCx, DCy);

  if (den !== 0) {
    const tNum = cross(Cx - Ax, Cy - Ay, DCx, DCy);
    const uNum = cross(Cx - Ax, Cy - Ay, ABx, ABy);

    const between = (num, den) => (den > 0 ? num >= 0 && num <= den : den <= num && num <= 0);

    return between(tNum, den) && between(uNum, den);
  }

  // Parallel case: check if collinear
  if (cross(Cx - Ax, Cy - Ay, ABx, ABy) !== 0) return false;

  // Collinear: check 1D overlap on appropriate axis
  const useX = Ax !== Bx;
  const minA = useX ? Math.min(Ax, Bx) : Math.min(Ay, By);
  const maxA = useX ? Math.max(Ax, Bx) : Math.max(Ay, By);
  const minC = useX ? Math.min(Cx, Dx) : Math.min(Cy, Dy);
  const maxC = useX ? Math.max(Cx, Dx) : Math.max(Cy, Dy);

  return Math.max(minA, minC) <= Math.min(maxA, maxC);
};
module.exports = input => input.map(one);
