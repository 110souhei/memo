module.exports = input => {
    const heap = [];
    const result = [];
    for (const q of input) {
        if (q.kind === 'add' || q.kind === 'push') {
            heap.push(...q.args);
        } else if (q.kind === 'pop') {
            if (heap.length === 0) continue;
            let minIdx = 0;
            let minVal = heap[0];
            for (let i = 1; i < heap.length; i++) {
                if (heap[i] < minVal) {
                    minVal = heap[i];
                    minIdx = i;
                }
            }
            heap.splice(minIdx, 1);
            result.push(minVal);
        }
    }
    return result;
};
