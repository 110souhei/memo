module.exports = input => {
    const { n, m, a, b } = input
    let sum = 0
    for (let i = 0; i < n; i++) {
        sum += Math.floor((a * i + b) / m)
    }
    return sum
}
