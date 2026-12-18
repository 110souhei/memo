Viz.define({
    inputHelp: '1 行目に数列 (16 個まで、0〜9)、続けて「mode l r」(l 番目から r-1 番目まで、0-indexed) を 1 行ずつ (5 個まで)。',
    presets: [
        { name: '基本の例', text: '3 1 3 2 1 1 3 2 3 3 1 2\nmode 1 11\nmode 0 6\nmode 4 8' },
        { name: '全部同じ', text: '7 7 7 7 7 7 7\nmode 0 7\nmode 2 3' },
        { name: 'ブロックが入らない', text: '1 2 2 1 3 3 3 2 5\nmode 2 4\nmode 1 5' },
    ],
    random() {
        const lines = [Viz.randomArray(12, 0, 4)];
        for (let i = 0; i < 3; i++) {
            const l = Viz.rand(0, 9);
            lines.push(`mode ${l} ${Viz.rand(l + 3, 12)}`);
        }
        return lines.join('\n');
    },
    parse(text) {
        const { a, queries } = Viz.parseQueries(text, { forms: ['mode l r'], array: { min: 1, max: 16, lo: 0, hi: 9 }, maxQ: 5 });
        for (const { args: [l, r] } of queries) if (l < 0 || l >= r || r > a.length) Viz.fail(`0 ≦ l < r ≦ ${a.length} にしてください`);
        return { a, queries: queries.map(q => q.args) };
    },
    run({ a, queries }, step) {
        const n = a.length, B = Math.max(1, Math.floor(Math.sqrt(n))), K = Math.ceil(n / B);
        const pos = {}, rank = [];      // 値ごとの位置の一覧と、その中での番号
        a.forEach((x, p) => {
            rank.push((pos[x] = pos[x] || []).length);
            pos[x].push(p);
        });
        const values = Object.keys(pos).map(Number).sort((x, y) => x - y), longest = Math.max(...values.map(x => pos[x].length));
        const f = Array.from({ length: K }, () => Array(K).fill(null)), val = f.map(r => [...r]);
        const answers = [], result = [];
        let query = null, seen = [], cur = -1, hit = [], mark = () => false, c = 0, value = null;
        const views = () => [
            {
                type: 'table', name: '配列', head: a.map((_, p) => `${p}`),
                rows: [
                    { name: 'a', cells: a.map((v, p) => ({ v, state: [seen.includes(p) ? 'done' : query && query[0] <= p && p < query[1] ? 'range' : '', p === cur ? 'cur' : ''].join(' ').trim() })) },
                    { name: 'ブロック', cells: a.map((_, p) => Math.floor(p / B)) },
                ],
            },
            {
                type: 'table', name: 'f (ブロック i〜j の最大の個数)', head: f.map((_, j) => `${j}`),
                rows: f.map((row, i) => ({ name: `i = ${i}`, cells: row.map((v, j) => v === null ? null : { v, state: mark(i, j) ? 'active' : '' }) })),
            },
            {
                type: 'table', name: '値の位置', head: Array.from({ length: longest }, (_, k) => `${k}`),
                rows: values.map(x => ({ name: `${x}`, cells: Array.from({ length: longest }, (_, k) => k < pos[x].length ? { v: pos[x][k], state: hit.includes(pos[x][k]) ? 'active' : '' } : null) })),
            },
            { type: 'list', name: 'いまの c', items: query ? [c ? `${value}: ${c} 個` : '0 個'] : [] },
            { type: 'list', name: '答え', items: [...answers], vertical: true },
        ];

        for (let i = 0; i < K; i++) {
            const count = {};
            let best = 0, who = null;
            for (let p = i * B; p < n; p++) {
                count[a[p]] = (count[a[p]] || 0) + 1;
                if (count[a[p]] > best) [best, who] = [count[a[p]], a[p]];
                const j = Math.floor(p / B);
                f[i][j] = best;
                val[i][j] = who;
            }
            mark = x => x === i;
            step(['pre'], `ブロック ${i} の先頭から右へ数える。f[${i}][${i}]${i < K - 1 ? `〜f[${i}][${K - 1}]` : ''} は ${f[i].slice(i).join(', ')}。`, views());
        }
        for (const [l, r] of queries) {
            query = [l, r];
            const bl = Math.ceil(l / B), br = Math.floor(r / B), full = bl < br;
            c = full ? f[bl][br - 1] : 0;
            value = full ? val[bl][br - 1] : null;
            mark = (i, j) => full && i === bl && j === br - 1;
            seen = full ? a.map((_, p) => p).slice(bl * B, br * B) : [];
            step(['base'], `mode ${l} ${r}: ${full ? `ブロック ${br - bl > 1 ? `${bl}〜${br - 1}` : bl} がすっぽり入る。` : 'すっぽり入るブロックはない。'}c = ${c} から始める。`, views());
            mark = () => false;
            const look = (key, p) => {
                const list = pos[a[p]], before = c;
                hit = [];
                cur = p;
                for (;;) {
                    const q = list[key === 'left' ? rank[p] + c : rank[p] - c];
                    if (q === undefined || q < l || q >= r) break;
                    hit.push(q);
                    c++;
                    value = a[p];
                }
                step([key], `${p} 番目の値 ${a[p]}: ${c > before ? `区間に ${c} 個あるとわかったので、c = ${c}。` : `${c + 1} 個はないので、c = ${c} のまま。`}`, views());
                seen.push(p);
            };
            if (full) for (let p = bl * B - 1; p >= l; p--) look('left', p);
            for (let p = full ? br * B : l; p < r; p++) look('right', p);
            cur = -1;
            hit = [];
            result.push([value, c]);
            answers.push(`${value} (${c} 個)`);
            step(['ans'], `mode ${l} ${r} の答えは ${value} で、${c} 個。`, views());
        }
        query = null;
        seen = [];
        step([], '全部の質問に答えた。', views());
        return result;
    },
});
