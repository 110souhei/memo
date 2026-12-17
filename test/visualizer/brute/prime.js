module.exports = input => {
    const N = Math.floor(input);
    if (N < 2) return [];
    const result = [];
    for (let i = 2; i <= N; i++) {
        let isPrime = true;
        const limit = Math.floor(Math.sqrt(i));
        for (let j = 2; j <= limit; j++) {
            if (i % j === 0) {
                isPrime = false;
                break;
            }
        }
        if (isPrime) result.push(i);
    }
    return result;
};
