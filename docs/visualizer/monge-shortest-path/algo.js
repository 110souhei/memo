Viz.define({
    inputHelp: '1 行目に C (0〜60)、2 行目に足場の高さ (2〜10 個、0〜30、小さい順)。',
    presets: [
        { name: '基本の例', text: '12\n1 2 4 5 8 9 11 14 17' },
        { name: 'C が大きい', text: '60\n0 3 4 7 9 12 15 18 20' },
        { name: 'C が 0', text: '0\n1 3 6 8 13 15' },
    ],
    random() {
        const h = Viz.shuffle(Array.from({ length: 31 }, (_, i) => i)).slice(0, 9).sort((a, b) => a - b);
        return `${Viz.rand(0, 40)}\n${h.join(' ')}`;
    },
    parse(text) {
        const lines = text.split('\n').map(l => l.trim()).filter(l => l).map(l => l.split(/\s+/).map(x => /^\d+$/.test(x) ? +x : NaN));
        if (!lines[0] || lines[0].length !== 1 || !(lines[0][0] <= 60)) Viz.fail('1 行目に C を書いてください (0〜60)');
        const h = lines[1] || [];
        if (lines.length !== 2 || h.length < 2 || h.length > 10 || !h.every(x => x <= 30)) Viz.fail('2 行目に足場の高さを 2〜10 個書いてください (0〜30)');
        if (h.some((x, i) => i && h[i - 1] >= x)) Viz.fail('高さは小さい順に、同じ値なしで並べてください');
        return { c: lines[0][0], h };
    },
    run({ c, h }, step) {
        const N = h.length - 1, d = Array(N + 1).fill(Infinity), p = Array(N + 1).fill(null);
        const value = Array.from({ length: N }, () => Array(N + 1).fill(null));     // 調べた候補
        let now = [], changed = -1, path = [], count = 0;
        d[0] = 0;
        p[0] = 0;
        const state = (i, j) => p[j] === i ? 'done' : now.some(([a, b]) => a === i && b === j) ? 'active' : 'range';
        const views = () => [
            {
                type: 'table', name: '候補 d[i] + w(i, j)', head: h.map((_, j) => `${j}`),
                rows: value.map((row, i) => ({ name: `i = ${i}`, cells: row.map((v, j) => v === null ? null : { v, state: state(i, j) }) })),
            },
            {
                type: 'table', name: 'd と p', head: h.map((_, j) => `${j}`),
                rows: [
                    { name: 'h', cells: [...h] },
                    { name: 'd', cells: d.map((v, j) => v === Infinity ? null : { v, state: j === changed ? 'cur' : '' }) },
                    { name: 'p', cells: p.map((v, j) => j ? v : null) },
                ],
            },
            { type: 'bars', name: '足場', values: h.map((v, i) => ({ v, label: `${i}`, state: path.includes(i) ? 'done' : '' })) },
        ];
        // from..to の頂点から j への辺を調べる
        const check = (from, to, j) => {
            now = [];
            changed = -1;
            for (let i = from; i <= to && i < j; i++) {
                const v = d[i] + (h[j] - h[i]) ** 2 + c;
                value[i][j] = v;
                now.push([i, j]);
                count++;
                if (v < d[j]) {
                    d[j] = v;
                    p[j] = i;
                    changed = j;
                }
            }
        };
        const range = () => now.length > 1 ? `${now[0][0]}〜${now[now.length - 1][0]}` : `${now[0][0]}`;
        const solve = (l, r, from) => {
            if (r - l === 1) return;
            const m = (l + r) >> 1;
            check(p[l], p[r], m);
            step([...from, 'mid'], `solve(${l}, ${r}): d[${m}] は ${range()} からの辺だけを調べる。d[${m}] = ${d[m]} (直前は ${p[m]})。`, views());
            solve(l, m, ['left']);
            check(l + 1, m, r);
            step(['right'], `${range()} から ${r} への辺を調べる。d[${r}] = ${d[r]} (直前は ${p[r]})${changed < 0 ? ' のまま' : ''}。`, views());
            solve(m, r, ['rec']);
        };

        check(0, 0, N);
        step(['init'], `d[0] = 0。辺 0 → ${N} を調べて、d[${N}] を仮に ${d[N]} とする。`, views());
        solve(0, N, []);
        now = [];
        changed = -1;
        for (let v = N; v; v = p[v]) path.unshift(v);
        path.unshift(0);
        step(['end'], `${N} への最短路は ${path.join(' → ')}。長さは ${d[N]}。調べた辺は ${count} 本 (全部で ${N * (N + 1) / 2} 本)。`, views());
        return d;
    },
});
