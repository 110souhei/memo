module.exports = ({ n, edges }) => {
  const adj = Array.from({ length: n }, () => []);
  for (const { u, v, w } of edges) adj[u].push({ to: v, w: BigInt(w) });

  let best = null; // {num: BigInt, den: BigInt}
  const visited = new Set();

  for (let s = 0; s < n; s++) {
    const dfs = (u, sum, len) => {
      for (const e of adj[u]) {
        if (e.to === s) {
          const num = sum + e.w;
          const den = BigInt(len + 1);
          if (!best || num * best.den < best.num * den) best = { num, den };
        } else if (e.to > s && !visited.has(e.to)) {
          visited.add(e.to);
          dfs(e.to, sum + e.w, len + 1);
          visited.delete(e.to);
        }
      }
    };
    dfs(s, 0n, 0);
  }

  if (!best) return null;

  const gcd = (a, b) => {
    while (b !== 0n) {
      const t = a % b;
      a = b;
      b = t;
    }
    return a;
  };

  const g = gcd(best.num >= 0n ? best.num : -best.num, best.den);
  let num = best.num / g;
  const den = best.den / g;
  if (den === 1n) return num.toString();
  return `${num}/${den}`;
};
