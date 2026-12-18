module.exports = input => {
  const { a, queries } = input;
  const n = a.length;
  const answers = [];
  for (const q of queries) {
    if (q.kind !== 'go') continue; // ignore other kinds
    let [v, k] = q.args;
    for (let i = 0; i < k; i++) {
      v = a[v];
      // if indices become invalid, break to prevent infinite loop
      if (v < 0 || v >= n) break;
    }
    answers.push(v);
  }
  return answers;
};
