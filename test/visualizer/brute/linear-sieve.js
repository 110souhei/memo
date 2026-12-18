module.exports = input => {
    const N = input;
    const spf = new Array(N + 1).fill(0);
    for (let i = 2; i <= N; i += 1) {
        let found = false;
        const limit = Math.floor(Math.sqrt(i));
        for (let j = 2; j <= limit; j += 1) {
            if (i % j === 0) {
                spf[i] = j;
                found = true;
                break;
            }
        }
        if (!found) {
            spf[i] = i;
        }
    }
    return spf.slice(2);
};
