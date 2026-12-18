const cross3 = (a, b, c) => (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]);
// 反時計回りの狭義の凸多角形か
const isConvex = p => p.every((a, i) => p.every((c, k) => k === i || k === (i + 1) % p.length || cross3(a, p[(i + 1) % p.length], c) > 0));
// 凸包 (反時計回り、辺の途中の点は除く)
function hull(pts) {
    const p = [...new Set(pts.map(v => v.join()))].map(s => s.split(',').map(Number)).sort((a, b) => a[0] - b[0] || a[1] - b[1]);
    const half = a => a.reduce((h, v) => { while (h.length > 1 && cross3(h[h.length - 2], h[h.length - 1], v) <= 0) h.pop(); h.push(v); return h; }, []);
    return p.length < 3 ? p : [...half(p).slice(0, -1), ...half([...p].reverse()).slice(0, -1)];
}
// 線分 ab の上で、点 o に一番近い点
function nearest(o, a, b) {
    const d = [b[0] - a[0], b[1] - a[1]], t = Math.max(0, Math.min(1, ((o[0] - a[0]) * d[0] + (o[1] - a[1]) * d[1]) / (d[0] ** 2 + d[1] ** 2)));
    return [a[0] + t * d[0], a[1] + t * d[1]];
}

Viz.define({
    inputHelp: 'P の頂点「x y」を反時計回りに 1 行ずつ、「-」だけの行、続けて Q の頂点 (どちらも 3〜7 個、0〜40 の整数)。',
    presets: [
        { name: '基本の例', text: '2 4\n12 2\n16 10\n8 16\n2 12\n-\n24 18\n34 16\n36 28\n26 30' },
        { name: '重なっている', text: '5 5\n25 8\n18 24\n-\n15 12\n35 14\n30 32\n14 28' },
        { name: '辺と辺が向き合う', text: '2 2\n12 2\n12 14\n2 14\n-\n20 6\n32 4\n34 20\n20 18' },
    ],
    random() {
        for (;;) {
            const [a, b] = [Viz.rand(4, 22), Viz.rand(4, 22)];
            const pts = (x, y) => Array.from({ length: 6 }, () => [x + Viz.rand(0, 18), y + Viz.rand(0, 18)]);
            const p = hull(pts(0, 0)), q = hull(pts(a, b));
            if (p.length > 2 && q.length > 2) return [...p.map(v => v.join(' ')), '-', ...q.map(v => v.join(' '))].join('\n');
        }
    },
    parse(text) {
        const parts = text.split(/^\s*-\s*$/m);
        if (parts.length !== 2) Viz.fail('P の頂点、「-」だけの行、Q の頂点の順に書いてください');
        const [p, q] = parts.map(s => {
            const msg = '頂点は「x y」の形で 3〜7 行ずつ書いてください (0〜40 の整数)', a = Viz.intLines(s, msg);
            if (a.length < 3 || a.length > 7 || a.some(v => v.length !== 2 || v.some(c => c < 0 || c > 40))) Viz.fail(msg);
            if (!isConvex(a)) Viz.fail('どちらも凸多角形になるように、反時計回りに書いてください');
            return a;
        });
        return { p, q };
    },

    run({ p, q }, step) {
        const lowest = a => { const i = a.reduce((m, v, k) => v[1] < a[m][1] || (v[1] === a[m][1] && v[0] < a[m][0]) ? k : m, 0); return a.map((_, k) => a[(i + k) % a.length]); };
        const A = lowest(p), Q = lowest(q.map(([x, y]) => [-x || 0, -y || 0])), n = A.length, m = Q.length;
        const edge = (a, i) => { const [x, y] = a[i], [X, Y] = a[(i + 1) % a.length]; return [X - x, Y - y]; };
        const R = [], links = [];               // P − Q の頂点と、つないだ辺
        let i = 0, j = 0, now = [], start = false, closed = false, best = null, pair = null;
        const row = (name, a, used, key) => ({ name, cells: Array.from({ length: Math.max(n, m) }, (_, k) => k < a.length ? { v: `(${edge(a, k).join(', ')})`, state: now.includes(key) && k === used - 1 ? 'active' : k < used ? 'done' : '' } : null) });
        const views = () => [
            { type: 'plane', name: 'P と Q',
                polygons: [{ points: p, state: 'active' }, { points: q, state: 'range' }],
                points: [...p.map(([x, y], k) => ({ x, y, label: `P${k}` })), ...q.map(([x, y], k) => ({ x, y, label: `Q${k}` }))],
                lines: [...(now.includes('p') ? [{ from: A[(i - 1) % n], to: A[i % n], state: 'now' }] : []), ...(now.includes('q') ? [{ from: Q[(j - 1) % m].map(v => -v), to: Q[j % m].map(v => -v), state: 'now' }] : []), ...(pair ? [{ from: pair[0], to: pair[1], state: 'alt' }] : [])] },
            { type: 'plane', name: 'P − Q',
                polygons: closed ? [{ points: R, state: '' }] : [],
                points: [{ x: 0, y: 0, label: 'O', state: 'cur' }, ...R.map(([x, y]) => ({ x, y }))],
                lines: [...links.map((l, k) => ({ from: l[0], to: l[1], state: now.length && k === links.length - 1 ? 'now' : 'done' })), ...(best ? [{ from: [0, 0], to: best, state: 'alt' }] : [])] },
            { type: 'table', name: '辺の列 (向きの順)', head: Array.from({ length: Math.max(n, m) }, (_, k) => k), rows: [row('P の辺', A, i, 'p'), row('−Q の辺', Q, j, 'q')] },
        ];
        step(['neg'], 'Q を原点について反対にした −Q を考える。', views());
        let at = [A[0][0] + Q[0][0], A[0][1] + Q[0][1]];
        R.push(at);
        step(['start'], `どちらも一番下の頂点から始める。P − Q の最初の点は (${at.join(', ')})。`, views());
        while (i < n || j < m) {
            const ea = i < n ? edge(A, i) : null, eb = j < m ? edge(Q, j) : null, c = ea && eb ? ea[0] * eb[1] - ea[1] * eb[0] : ea ? 1 : -1;
            const d = [0, 0];
            now = [];
            if (c >= 0) { d[0] += ea[0]; d[1] += ea[1]; i++; now.push('p'); }
            if (c <= 0) { d[0] += eb[0]; d[1] += eb[1]; j++; now.push('q'); }
            const to = [at[0] + d[0], at[1] + d[1]];
            links.push([at, to]);
            if (i < n || j < m) R.push(to);
            at = to;
            step(['merge'], now.length === 2 ? '2 つの辺の向きが同じなので、まとめてつなぐ。' : `${ea && eb ? `${now[0] === 'p' ? 'P' : '−Q'} の辺 (${d.join(', ')}) の方が先。` : `残りは ${now[0] === 'p' ? 'P' : '−Q'} の辺 (${d.join(', ')})。`}P − Q につなぐ。`, views());
        }
        now = [];
        closed = true;
        if (R.every((a, k) => { const b = R[(k + 1) % R.length]; return a[0] * b[1] - a[1] * b[0] >= 0; })) {
            step(['inside'], '原点は P − Q の中にある。重なっているので、距離は 0。', views());
            return 0;
        }
        step(['inside'], '原点は P − Q の外にある。', views());
        let d = Infinity;
        R.forEach((a, k) => { const c = nearest([0, 0], a, R[(k + 1) % R.length]), l = Math.hypot(...c); if (l < d) { d = l; best = c; } });
        let e = Infinity;
        for (const [a, b, swap] of [[p, q, false], [q, p, true]]) for (const v of a) b.forEach((u, k) => {
            const c = nearest(v, u, b[(k + 1) % b.length]), l = Math.hypot(c[0] - v[0], c[1] - v[1]);
            if (l < e - 1e-9) { e = l; pair = swap ? [c, v] : [v, c]; }
        });
        step(['dist'], `原点と P − Q の辺の距離の最小値は ${Viz.fmt(d, 3)}。これが答え。`, views());
        return d;
    },
});
