module.exports = input => {
    const a = input.a.slice()
    const res = []
    for (const q of input.queries) {
        if (q.kind === 'add') {
            const [l, r, x] = q.args
            for (let i = l; i < r; ++i) a[i] += x
        } else if (q.kind === 'min') {
            const [l, r] = q.args
            let min = Infinity
            for (let i = l; i < r; ++i) if (a[i] < min) min = a[i]
            res.push(min)
        }
    }
    return res
}
