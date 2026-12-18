module.exports = input => {
    const heaps = {}; // map heap id -> array of values
    const output = [];

    const ensure = id => {
        if (!heaps[id]) heaps[id] = [];
    };

    // push: args = [value]
    // pop: args = []
    // meld: args = [a, b]
    for (const cmd of input) {
        const { kind, args } = cmd;
        switch (kind) {
            case 'push': {
                const [h, value] = args;
                ensure(h);
                heaps[h].push(value);
                break;
            }
            case 'pop': {
                ensure(args[0]);
                const heap = heaps[args[0]];
                if (heap.length === 0) {
                    output.push(null);
                } else {
                    // find min
                    let minIdx = 0;
                    for (let i = 1; i < heap.length; ++i) {
                        if (heap[i] < heap[minIdx]) minIdx = i;
                    }
                    const minVal = heap[minIdx];
                    heap.splice(minIdx, 1);
                    output.push(minVal);
                }
                break;
            }
            case 'meld': {
                const a = args[0];
                const b = args[1];
                ensure(a);
                ensure(b);
                const heapA = heaps[a];
                const heapB = heaps[b];
                // move all elements from B to A
                for (let i = 0; i < heapB.length; ++i) {
                    heapA.push(heapB[i]);
                }
                // clear heap B
                heapB.length = 0;
                break;
            }
            default:
                // ignore unknown commands
                break;
        }
    }
    return output;
};
