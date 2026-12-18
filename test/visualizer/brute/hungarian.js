module.exports = input => {
    const { n, a } = input;
    const perm = Array.from({ length: n }, (_, i) => i);
    let min = Infinity;
    let sum = 0;
    for (let i = 0; i < n; i++) {
        sum += a[i][perm[i]];
    }
    min = sum;

    const nextPermutation = arr => {
        let i = arr.length - 2;
        while (i >= 0 && arr[i] >= arr[i + 1]) i--;
        if (i < 0) return false;
        let j = arr.length - 1;
        while (arr[j] <= arr[i]) j--;
        [arr[i], arr[j]] = [arr[j], arr[i]];
        let l = i + 1, r = arr.length - 1;
        while (l < r) {
            [arr[l], arr[r]] = [arr[r], arr[l]];
            l++; r--;
        }
        return true;
    };

    while (nextPermutation(perm)) {
        let s = 0;
        for (let k = 0; k < n; k++) {
            s += a[k][perm[k]];
        }
        if (s < min) min = s;
    }

    return min;
};
