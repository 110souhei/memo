module.exports = input => {
    const queue = [];
    const ans = [];
    for (const q of input.queries) {
        if (q.kind === 'push') {
            queue.push(q.args[0]);
        } else if (q.kind === 'pop') {
            queue.shift();
        } else if (q.kind === 'min') {
            ans.push(Math.min(...queue));
        }
    }
    return ans;
};
