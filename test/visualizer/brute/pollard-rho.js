module.exports = input => {
    let n = Number(input);
    const result = [];
    let tmp = n;
    for (let i = 2; i * i <= tmp; i++) {
        while (tmp % i === 0) {
            result.push(i);
            tmp = Math.floor(tmp / i);
        }
    }
    if (tmp > 1) result.push(tmp);
    return result;
};
