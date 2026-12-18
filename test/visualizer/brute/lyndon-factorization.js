module.exports = input => {
    const list = [...input];
    while (true) {
        let merged = false;
        for (let i = 0; i < list.length - 1; i++) {
            if (list[i] < list[i + 1]) {
                list[i] = list[i] + list[i + 1];
                list.splice(i + 1, 1);
                merged = true;
                break;
            }
        }
        if (!merged) break;
    }
    return list;
};
