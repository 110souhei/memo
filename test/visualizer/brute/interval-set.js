module.exports = input => {
    const n = 21
    const present = new Array(n).fill(false)
    const answers = []

    for (const q of input.queries) {
        const { kind, args } = q
        if (kind === 'add') {
            const [l, r] = args
            for (let i = l; i < r; i++) present[i] = true
        } else if (kind === 'del') {
            const [l, r] = args
            for (let i = l; i < r; i++) present[i] = false
        } else if (kind === 'mex') {
            const [x] = args
            let y = x
            while (y < n && present[y]) y++
            answers.push(y)
        }
    }

    const intervals = []
    let start = null
    for (let i = 0; i < n; i++) {
        if (present[i]) {
            if (start === null) start = i
        } else {
            if (start !== null) {
                intervals.push([start, i])
                start = null
            }
        }
    }
    if (start !== null) intervals.push([start, n])

    return { answers, intervals }
}
