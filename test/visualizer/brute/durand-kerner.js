module.exports = (input, result) => {
    const n = input.length - 1
    if (result.length !== n) {
        return `Wrong number of roots: expected ${n}, got ${result.length}`
    }
    const roots = result.map(p => ({ re: p[0], im: p[1] }))
    // start polynomial with leading coefficient
    let poly = [{ re: input[input.length - 1], im: 0 }]
    const mulPoly = (a, b) => {
        const res = new Array(a.length + b.length - 1).fill(null)
        for (let i = 0; i < a.length; i++) {
            for (let j = 0; j < b.length; j++) {
                const r = a[i].re * b[j].re - a[i].im * b[j].im
                const im = a[i].re * b[j].im + a[i].im * b[j].re
                if (res[i + j] == null) res[i + j] = { re: 0, im: 0 }
                res[i + j].re += r
                res[i + j].im += im
            }
        }
        return res
    }
    for (const z of roots) {
        const negZ = { re: -z.re, im: -z.im }
        const factor = [negZ, { re: 1, im: 0 }]
        poly = mulPoly(poly, factor)
    }
    const maxCoeff = Math.max(...input.map(v => Math.abs(v)))
    const tol = 1e-3 * (1 + maxCoeff)
    for (let i = 0; i <= n; i++) {
        const coeff = poly[i] || { re: 0, im: 0 }
        const realDiff = Math.abs(coeff.re - input[i])
        const imagDiff = Math.abs(coeff.im)
        if (realDiff > tol || imagDiff > tol) {
            return `Mismatch at index ${i}: expected ${input[i]} + 0i, got ${coeff.re} + ${coeff.im}i`
        }
    }
    return result
}
