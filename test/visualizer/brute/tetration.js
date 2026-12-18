module.exports = input => {
  const { a, b, m } = input
  const LIMIT = 1000000n

  const powLimited = (base, exp, limit) => {
    let result = 1n
    let baseB = BigInt(base)
    let e = exp
    while (e > 0n) {
      if (e & 1n) {
        result = result * baseB
        if (result > limit) return null
      }
      e >>= 1n
      if (e) {
        baseB = baseB * baseB
        if (baseB > limit) baseB = limit + 1n
      }
    }
    return result
  }

  const tower = h => {
    if (h === 1) return BigInt(a)
    const prev = tower(h - 1)
    if (prev === null) return null
    return powLimited(a, prev, LIMIT)
  }

  const powMod = (base, exp, mod) => {
    let result = 1n
    let b = BigInt(base) % BigInt(mod)
    let e = exp
    const m = BigInt(mod)
    while (e > 0n) {
      if (e & 1n) result = (result * b) % m
      e >>= 1n
      if (e) b = (b * b) % m
    }
    return result
  }

  const f = (h, mod) => {
    if (h === 1) return Number(BigInt(a) % BigInt(mod))

    const exact = tower(h)
    if (exact !== null) return Number(exact % BigInt(mod))

    const modB = BigInt(mod)
    const seq = []
    const seen = new Map()
    let val = 1n % modB
    let idx = 0
    while (!seen.has(val)) {
      seen.set(val, idx)
      seq.push(val)
      val = (val * BigInt(a)) % modB
      idx++
    }
    const s = seen.get(val)
    const c = idx - s

    const prevKnown = tower(h - 1)
    if (prevKnown !== null && prevKnown < BigInt(s)) {
      return Number(powMod(BigInt(a), prevKnown, mod))
    }

    const eModC = f(h - 1, c)
    const bigS = BigInt(s)
    const expC = BigInt(c)
    const diff =
      (BigInt(eModC) - (bigS % expC) + expC) % expC
    const exponent = bigS + diff
    return Number(powMod(BigInt(a), exponent, mod))
  }

  return f(b, m)
}
