Viz.define({
    inputHelp: '「N K」を 1 行に (N は 1〜8、K は 0〜N)。',
    presets: [
        { name: '基本の例', text: '5 3' },
        { name: '2 組に分ける', text: '6 2' },
        { name: '大きめ', text: '8 4' },
    ],
    random() {
        const N = Viz.rand(4, 8);
        const K = Viz.rand(1, N);  // K is at least 1
        return `${N} ${K}`;
    },
    parse(text) {
        const t = Viz.intLines(text, '「N K」を 1 行に書いてください (N は 1〜8)');
        if (t.length !== 1 || t[0].length !== 2 || t[0][0] < 1 || t[0][0] > 8) Viz.fail('「N K」を 1 行に書いてください (N は 1〜8)');
        const [N, K] = t[0];
        if (K < 0 || K > N) Viz.fail(`K は 0〜${N} にしてください`);
        return { N, K };
    },

    run({ N, K }, step) {
        const idx = Array.from({ length: N + 1 }, (_, i) => i), make = () => idx.map(() => idx.map(() => null)), S = make(), C = make();
        let mark = {};                          // `${表} ${n} ${k}` -> 状態
        const table = (name, t, key) => ({ type: 'table', name, head: idx.map(k => `k=${k}`), rows: idx.map(n => ({ name: `n=${n}`, cells: idx.map(k => t[n][k] === null ? null : { v: t[n][k], state: mark[`${key} ${n} ${k}`] || '' }) })) });
        const views = () => [table('第二種 S(n, k)', S, 'S'), table('第一種 c(n, k)', C, 'C')];
        S[0][0] = C[0][0] = 1;
        mark = { 'S 0 0': 'active', 'C 0 0': 'active' };
        step(['init'], '0 個のものを 0 組に分ける方法は 1 通り。', views());
        for (let n = 1; n <= N; n++) {
            S[n][0] = C[n][0] = 0;
            const kinds = [['S', S, 'second', k => k], ['C', C, 'first', () => n - 1]];
            const fill = (t, k, f) => { t[n][k] = t[n - 1][k - 1] + f(k) * (t[n - 1][k] || 0); };
            if (N > 5) {
                for (const [key, t, at, f] of kinds) {
                    mark = {};
                    for (let k = 1; k <= n; k++) { fill(t, k, f); mark[`${key} ${n} ${k}`] = 'active'; }
                    for (let k = 0; k < n; k++) mark[`${key} ${n - 1} ${k}`] = 'range';
                    step(['row', at], `n = ${n} の行: ${key === 'S' ? 'S' : 'c'} は k = 1 から順に ${t[n].slice(1, n + 1).join(', ')}。`, views());
                }
                continue;
            }
            for (let k = 1; k <= n; k++) for (const [key, t, at, f] of kinds) {
                fill(t, k, f);
                const name = key === 'S' ? 'S' : 'c', x = t[n - 1][k - 1], y = t[n - 1][k] || 0;
                mark = { [`${key} ${n - 1} ${k - 1}`]: 'range', [`${key} ${n - 1} ${k}`]: 'range', [`${key} ${n} ${k}`]: 'active' };
                step(['row', at], `${name}(${n}, ${k}) = ${name}(${n - 1}, ${k - 1}) + ${f(k)} × ${name}(${n - 1}, ${k}) = ${x} + ${f(k)} × ${y} = ${t[n][k]}。`, views());
            }
        }
        mark = { [`S ${N} ${K}`]: 'done', [`C ${N} ${K}`]: 'done' };
        step([], `${N} 個を ${K} 組に分ける方法は ${S[N][K]} 通り、${K} 個の輪に分ける方法は ${C[N][K]} 通り。`, views());
        return [S[N][K], C[N][K]];
    },
});
