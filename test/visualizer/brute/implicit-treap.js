module.exports = ({ a, queries }) => {
    const res = [...a];
    for (const { kind, args } of queries) {
        if (kind === 'insert') res.splice(args[0], 0, args[1]);
        else res.splice(args[0], 1);
    }
    return res;
};
