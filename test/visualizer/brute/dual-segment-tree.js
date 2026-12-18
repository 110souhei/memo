module.exports = ({ a, queries }) => {
    const b = a.slice(), answers = [];
    for (const { kind, args } of queries) {
        if (kind === 'add') for (let i = args[0]; i < args[1]; i++) b[i] += args[2];
        else answers.push(b[args[0]]);
    }
    return answers;
};
