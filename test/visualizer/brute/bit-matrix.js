module.exports = (input, result) => {
  const a = input.a;
  const b = input.b;
  const rows = a.length;
  const cols = a[0] ? a[0].length : 0;

  // Convert each row of 'a' into a bit mask.
  const masks = a.map(row => {
    let mask = 0;
    for (let j = 0; j < cols; ++j) if (row[j]) mask |= 1 << j;
    return mask;
  });

  // Helper: count ones in a 32‑bit integer.
  const popcnt = n => {
    n = n - ((n >>> 1) & 0x55555555);
    n = (n & 0x33333333) + ((n >>> 2) & 0x33333333);
    return (((n + (n >>> 4)) & 0x0F0F0F0F) * 0x01010101) >>> 24;
  };

  let found = null;
  const limit = 1 << cols;

  for (let xMask = 0; xMask < limit; ++xMask) {
    let ok = true;
    for (let i = 0; i < rows; ++i) {
      const xor = popcnt(masks[i] & xMask) & 1;
      if (xor !== (b[i] & 1)) { ok = false; break; }
    }
    if (ok) {
      found = [];
      for (let j = 0; j < cols; ++j) found.push((xMask >>> j) & 1);
      break;
    }
  }

  // Validate result
  if (found === null) {
    // No solution
    if (result === null) return result;
    return "Expected null but got an array";
  }

  // A solution exists
  if (!Array.isArray(result)) return "Expected an array of bits but got null";
  if (result.length !== cols) return "Result length mismatch";
  for (let j = 0; j < cols; ++j) {
    const v = result[j];
    if (v !== 0 && v !== 1) return "Result contains invalid bits";
    if (v !== found[j]) return "Result does not satisfy all equations";
  }

  return result;
};
