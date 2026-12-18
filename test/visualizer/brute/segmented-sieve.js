module.exports = input => {
    const { L, R } = input;
    const primes = [];
    for (let n = L; n < R; n++) {
        if (n < 2) continue;
        let isPrime = true;
        const limit = Math.floor(Math.sqrt(n));
        for (let d = 2; d <= limit; d++) {
            if (n % d === 0) {
                isPrime = false;
                break;
            }
        }
        if (isPrime) primes.push(n);
    }
    return primes;
};
