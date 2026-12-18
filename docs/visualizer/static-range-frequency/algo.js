Viz.define({
    inputHelp: '1 行目に数列 (14 個まで、0〜9)、続けて質問「l r x」([l, r) にある x の個数) を 1 行ずつ (4 行まで)。',
    presets: [
        {
            name: '基本の例',
            text: '3 1 4 1 5 1 2 6 1 3 5 1\n1 9 1\n0 12 3\n2 8 7',
        },
        {
            name: '全部同じ',
            text: '2 2 2 2 2 2 2\n1 5 2\n0 7 1',
        },
        {
            name: '2 種類だけ',
            text: '1 0 1 1 0 0 1 0 1 1\n2 9 0\n2 9 1',
        },
    ],
    random() {
        const len = Viz.rand(1, 14);
        const a = Array.from({ length: len }, () => Viz.rand(0, 9)).join(' ');
        const qn = Viz.rand(1, 4);
        const queries = [];
        for (let i = 0; i < qn; ++i) {
            const l = Viz.rand(0, len - 1);
            const r = Viz.rand(l + 1, len);
            const x = Viz.rand(0, 9);
            queries.push(`${l} ${r} ${x}`);
        }
        return [a, ...queries].join('\n');
    },
    parse(text) {
        const t = Viz.intLines(text, '整数を空白で区切って書いてください'), a = t[0] || [], queries = t.slice(1), n = a.length;
        if (n < 1 || n > 14 || a.some(v => v < 0 || v > 9)) Viz.fail('1 行目に数列を書いてください (1〜14 個、0〜9)');
        if (queries.length < 1 || queries.length > 4 || queries.some(q => q.length !== 3)) Viz.fail('質問は「l r x」の形で 1〜4 行書いてください');
        if (queries.some(([l, r]) => l < 0 || l >= r || r > n)) Viz.fail(`0 ≦ l < r ≦ ${n} にしてください`);
        if (queries.some(q => q[2] < 0 || q[2] > 9)) Viz.fail('x は 0〜9 にしてください');
        return { a, queries };
    },

    run({ a, queries }, step) {
        const n = a.length, pairs = a.map((v, i) => [v, i]).sort((p, q) => p[0] - q[0] || p[1] - q[1]), out = [];
        let q = null, lo = 0, hi = 0, mid = -1, hit = [-1, -1];
        const state = i => i >= hit[0] && i < hit[1] ? 'active' : i === mid ? 'range cur' : i >= lo && i < hi ? 'range' : '';
        const views = () => [
            { type: 'bars', name: '数列', values: a.map((v, i) => ({ v, state: q && i >= q[0] && i < q[1] ? (hit[0] >= 0 && v === q[2] ? 'active' : 'range') : '' })) },
            { type: 'table', name: '並べた組', head: pairs.map((_, i) => i), rows: ['値', '場所'].map((name, k) => ({ name, cells: pairs.map((p, i) => ({ v: p[k], state: state(i) })) })) },
            { type: 'list', name: '答え', vertical: true, items: out.map((c, i) => `[${queries[i][0]}, ${queries[i][1]}) に ${queries[i][2]} は ${c} 個`) },
        ];
        step(['sort'], '(値, 場所) の組を作って並べた。同じ値の中では、場所の小さい順になる。', views());
        for (q of queries) {
            const [l, r, x] = q, ends = [];
            hit = [-1, -1];
            for (const [key, p] of [['left', l], ['right', r]]) {
                lo = 0;
                hi = n;
                while (lo < hi) {
                    mid = Math.floor((lo + hi) / 2);
                    const [v, i] = pairs[mid], less = v < x || (v === x && i < p);
                    step([key], `(${x}, ${p}) 以上の最初の組を探す。組 (${v}, ${i}) は${less ? 'それより小さいので、右を探す' : 'それ以上なので、左を探す'}。`, views());
                    if (less) lo = mid + 1;
                    else hi = mid;
                }
                ends.push(lo);
            }
            mid = -1;
            lo = hi = 0;
            hit = ends;
            out.push(ends[1] - ends[0]);
            step(['count'], ends[0] === ends[1] ? '合う組はない。答えは 0。' : `位置 ${ends[0]} から ${ends[1]} の手前までの ${ends[1] - ends[0]} 個が、質問に合う。`, views());
        }
        return out;
    },
});
