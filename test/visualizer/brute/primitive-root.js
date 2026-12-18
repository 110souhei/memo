module.exports = function (p) {
  for (let g = 2; g < p; g++) {
    let cur = 1;
    let ok = true;
    for (let i = 0; i < p - 2; i++) {
      cur = (cur * g) % p;
      if (cur === 1) {
        ok = false;
        break;
      }
    }
    cur = (cur * g) % p;
    if (ok && cur !== 1) {
      ok = false;
    }
    if (ok) {
      return g;
    }
  }
  return -1;
};
