module.exports = input => {
    let count = 0;
    for (let i = 0; i < input.length; i += 1) {
        for (let j = i + 1; j < input.length; j += 1) {
            if (input[i] > input[j]) {
                count += 1;
            }
        }
    }
    return count;
};
