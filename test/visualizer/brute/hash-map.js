module.exports = input => {
    const mp = new Map();
    const result = [];
    for (const q of input) {
        const { kind, args } = q;
        if (kind === 'set') {
            const [key, value] = args;
            mp.set(key, value);
        } else if (kind === 'get') {
            const [key] = args;
            result.push(mp.has(key) ? mp.get(key) : -1);
        } else if (kind === 'erase') {
            const [key] = args;
            mp.delete(key);
        }
    }
    return result;
};
