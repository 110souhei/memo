module.exports = input => {
  const present = new Array(48).fill(false)
  const out = []

  for (const q of input) {
    switch (q.kind) {
      case 'insert':
        const a = q.args[0]
        if (a < 0 || a >= 48) throw new Error(`insert out of range: ${a}`)
        present[a] = true
        break

      case 'erase':
        present[q.args[0]] = false
        break

      case 'next': {
        const a = q.args[0]
        if (a < 0 || a >= 48) throw new Error(`next out of range: ${a}`)
        let res = -1
        for (let i = a; i < 48; i++) {
          if (present[i]) {
            res = i
            break
          }
        }
        out.push(res)
        break
      }

      case 'prev': {
        const a = q.args[0]
        if (a < 0 || a >= 48) throw new Error(`prev out of range: ${a}`)
        let res = -1
        for (let i = a; i >= 0; i--) {
          if (present[i]) {
            res = i
            break
          }
        }
        out.push(res)
        break
      }

      default:
        throw new Error(`unknown query kind: ${q.kind}`)
    }
  }

  return out
}
