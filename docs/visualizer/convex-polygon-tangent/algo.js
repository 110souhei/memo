const cross3 = (a, b, c) => (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]);
const sides = (p, f) => p.map((a, i) => f(a, p[(i + 1) % p.length], i));
// 反時計回りの狭義の凸多角形か
const isConvex = p => sides(p, (a, b, i) => p.every((c, k) => k === i || k === (i + 1) % p.length || cross3(a, b, c) > 0)).every(v => v);
// q が外にあり、どの辺の延長の上にもないか
const outside = (p, q) => { const s = sides(p, (a, b) => cross3(a, b, q)); return s.every(v => v !== 0) && s.some(v => v < 0); };
// 凸包 (反時計回り、辺の途中の点は除く)
function hull(pts) {
    const p = [...new Set(pts.map(v => v.join()))].map(s => s.split(',').map(Number)).sort((a, b) => a[0] - b[0] || a[1] - b[1]);
    const half = a => a.reduce((h, v) => { while (h.length > 1 && cross3(h[h.length - 2], h[h.length - 1], v) <= 0) h.pop(); h.push(v); return h; }, []);
    return p.length < 3 ? p : [...half(p).slice(0, -1), ...half([...p].reverse()).slice(0, -1)];
}

Viz.define({
    inputHelp: '1 行目に点 Q「x y」、続けて凸多角形の頂点「x y」を反時計回りに 1 行ずつ (3〜14 個、0〜60 の整数)。',
    presets: [
        { name: '基本の例', text: '4 5\n22 14\n32 10\n43 13\n51 22\n53 33\n48 44\n38 51\n27 50\n18 42\n15 30\n17 20' },
        { name: '三角形', text: '55 50\n10 10\n40 12\n20 45' },
        { name: '上から', text: '33 59\n10 12\n25 5\n42 8\n52 20\n50 34\n36 42\n18 38\n9 25' },
    ],
    random() {
        for (;;) {
            const pts = Array.from({ length: 12 }, (_, i) => { const t = (30 * i + Viz.rand(0, 24)) * Math.PI / 180; return [Math.round(30 + 20 * Math.cos(t)), Math.round(30 + 20 * Math.sin(t))]; });
            const p = hull(pts), q = [Viz.rand(0, 60), Viz.rand(0, 60)];
            if (p.length >= 8 && outside(p, q)) return [q, ...p].map(v => v.join(' ')).join('\n');
        }
    },
    parse(text) {
        const a = Viz.intLines(text, '点は「x y」の形で、0〜60 の整数で書いてください'), bad = v => v.length !== 2 || v.some(c => c < 0 || c > 60);
        if (!a.length || bad(a[0])) Viz.fail('1 行目に点 Q「x y」を 0〜60 の整数で書いてください');
        const q = a[0], poly = a.slice(1);
        if (poly.length < 3 || poly.length > 14 || poly.some(bad)) Viz.fail('頂点は「x y」の形で 3〜14 行書いてください (0〜60 の整数)');
        if (!isConvex(poly)) Viz.fail('頂点は凸多角形になるように、反時計回りに書いてください');
        if (!outside(poly, q)) Viz.fail('Q は多角形の外の、どの辺の延長の上でもない所にしてください');
        return { q, poly };
    },

    run({ q, poly }, step) {
        const n = poly.length, at = i => poly[((i % n) + n) % n], found = [], rows = [];
        let lo = 0, hi = n, m = -1, searching = false;
        const names = ['左端', '右端'];
        const views = () => [
            { type: 'plane', name: '平面',
                polygons: [{ points: poly, state: 'range' }],
                points: [{ x: q[0], y: q[1], label: 'Q', state: 'cur' }, ...poly.map(([x, y], i) => ({ x, y, label: i, state: found.includes(i) ? 'done' : i === m ? 'active' : searching && i >= lo && i < hi ? 'range' : '' }))],
                lines: [...found.map(i => ({ from: q, to: [0, 1].map(k => q[k] + 1.15 * (poly[i][k] - q[k])), state: 'done' })), ...(m >= 0 ? [{ from: q, to: poly[m], state: 'now' }] : [])] },
            { type: 'table', name: '探索', head: ['lo', 'hi', 'm', '結果'], rows: rows.map((r, i) => ({ name: `${i + 1} 回目`, cells: r })) },
            { type: 'list', name: '接点', items: found.map((v, i) => `${names[i]}: ${v}`) },
        ];
        for (const dir of [1, -1]) {
            const side = names[dir > 0 ? 0 : 1];
            const cmp = (a, b) => { const [p, r] = [at(a), at(b)]; return dir * Math.sign((p[0] - q[0]) * (r[1] - q[1]) - (p[1] - q[1]) * (r[0] - q[0])); };
            const top = i => cmp(i + 1, i) >= 0 && cmp(i, i - 1) < 0;
            lo = 0;
            hi = n;
            m = 0;
            rows.length = 0;
            searching = true;
            let ans = top(0) ? 0 : -1;
            step(['start'], `${side}を探す。頂点 0 は${ans === 0 ? '頂上なので、これで決まる。' : `頂上ではない。範囲は 0〜${n - 1}。`}`, views());
            while (ans < 0 && lo + 1 < hi) {
                m = Math.floor((lo + hi) / 2);
                const before = [lo, hi, m];
                if (top(m)) {
                    ans = m;
                    rows.push([...before, '頂上']);
                    step(['mid'], `頂点 ${m} が頂上。`, views());
                    break;
                }
                const ls = cmp(lo + 1, lo), ms = cmp(m + 1, m), left = ls < ms || (ls === ms && ls === cmp(lo, m));
                if (left) hi = m;
                else lo = m;
                rows.push([...before, left ? '手前' : '先']);
                step(['mid', left ? 'up' : 'down'], `頂点 ${m} は頂上ではない。頂上は${left ? '手前' : '先'}にある。`, views());
            }
            if (ans < 0) ans = lo;
            m = -1;
            searching = false;
            found.push(ans);
            step(['end'], `${side}の接点は頂点 ${ans}。`, views());
        }
        return [found[1], found[0]];
    },
});
