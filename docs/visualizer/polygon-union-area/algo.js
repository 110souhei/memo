const cross3 = (a, b, c) => (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]);
// 反時計回りの狭義の凸多角形か
const isConvex = p => p.every((a, i) => p.every((c, k) => k === i || k === (i + 1) % p.length || cross3(a, p[(i + 1) % p.length], c) > 0));
// 凸包 (反時計回り、辺の途中の点は除く)
function hull(pts) {
    const p = [...new Set(pts.map(v => v.join()))].map(s => s.split(',').map(Number)).sort((a, b) => a[0] - b[0] || a[1] - b[1]);
    const half = a => a.reduce((h, v) => { while (h.length > 1 && cross3(h[h.length - 2], h[h.length - 1], v) <= 0) h.pop(); h.push(v); return h; }, []);
    return p.length < 3 ? p : [...half(p).slice(0, -1), ...half([...p].reverse()).slice(0, -1)];
}

Viz.define({
    inputHelp: '1 行に 1 つの凸多角形を、頂点「x y x y …」で反時計回りに書く (3〜6 頂点、0〜40 の整数、4 個まで)。',
    presets: [
        { name: '基本の例', text: '2 4 22 2 20 20 6 22\n14 10 36 12 24 34' },
        { name: '3 つ重なる', text: '4 4 24 4 24 18 4 18\n14 10 36 10 36 26 14 26\n10 14 22 14 16 36' },
        { name: '辺が重なる', text: '4 4 20 4 20 20 4 20\n20 8 34 8 34 24 20 24\n8 4 16 4 12 14' },
        { name: '中に隠れる', text: '2 2 38 2 38 34 2 34\n10 10 24 8 18 26' },
    ],
    random() {
        const one = () => {
            for (;;) {
                const [x, y] = [Viz.rand(0, 18), Viz.rand(0, 16)], p = hull(Array.from({ length: 5 }, () => [x + Viz.rand(0, 20), y + Viz.rand(0, 20)]));
                if (p.length > 2) return p.flat().join(' ');
            }
        };
        return [one(), one(), one()].join('\n');
    },
    parse(text) {
        const msg = '1 行に 1 つの多角形を、頂点の x と y を並べて書いてください (3〜6 頂点、0〜40 の整数)', a = Viz.intLines(text, msg);
        if (a.some(r => r.length % 2 || r.length < 6 || r.length > 12 || r.some(v => v < 0 || v > 40))) Viz.fail(msg);
        if (a.length < 1 || a.length > 4) Viz.fail('多角形は 1〜4 個にしてください');
        const polys = a.map(r => r.reduce((p, v, i) => { if (i % 2) p[p.length - 1].push(v); else p.push([v]); return p; }, []));
        if (!polys.every(isConvex)) Viz.fail('頂点は凸多角形になるように、反時計回りに書いてください');
        return polys;
    },

    run(polys, step) {
        const fmt = v => Viz.fmt(v, 2), vec = (a, b) => [b[0] - a[0], b[1] - a[1]], cr = (u, v) => u[0] * v[1] - u[1] * v[0], dot = (u, v) => u[0] * v[0] + u[1] * v[1];
        const parts = [], rows = [];
        let now = null, total = null, fresh = false;
        const views = () => [
            { type: 'plane', name: '多角形', polygons: polys.map(points => ({ points, state: 'range' })), points: polys.flat().map(([x, y]) => ({ x, y })), lines: [...parts, ...(now ? [{ from: now[0], to: now[1], state: 'now' }] : [])] },
            { type: 'table', name: '辺ごとの和', head: ['見えている t の区間', 'w', 'A × B', '足す面積'], rows: rows.slice(-8).map((r, i, a) => ({ name: r.name, cells: r.cells.map(v => ({ v, state: fresh && i === a.length - 1 ? 'active' : '' })) })) },
            { type: 'list', name: '面積の合計', items: total === null ? [] : [fmt(total)] },
        ];
        step([], `${polys.length} 個の多角形の辺を、1 本ずつ調べる。`, views());
        total = 0;
        polys.forEach((p, i) => p.forEach((A, e) => {
            const B = p[(e + 1) % p.length], ab = vec(A, B), ev = [[0, 0], [1, 0]];
            polys.forEach((q, j) => { if (j !== i) q.forEach((C, f) => {
                const D = q[(f + 1) % q.length], cd = vec(C, D), sc = Math.sign(cr(ab, vec(A, C))), sd = Math.sign(cr(ab, vec(A, D)));
                if (sc !== sd) {
                    const sa = cr(cd, vec(C, A)), sb = cr(cd, vec(C, B));
                    if (Math.min(sc, sd) < 0) ev.push([sa / (sa - sb), Math.sign(sc - sd)]);
                } else if (sc === 0 && j < i && dot(ab, cd) > 0) {
                    ev.push([dot(vec(A, C), ab) / dot(ab, ab), 1], [dot(vec(A, D), ab) / dot(ab, ab), -1]);
                }
            }); });
            now = [A, B];
            fresh = false;
            step(['each', 'events'], `多角形 ${i} の辺 ${e}: ほかの多角形に入るか出る所が ${ev.filter(v => v[1] && v[0] >= 0 && v[0] <= 1).length} か所。`, views());
            ev.sort((a, b) => a[0] - b[0] || a[1] - b[1]);
            const clamp = t => Math.max(0, Math.min(1, t)), at = t => [A[0] + ab[0] * t, A[1] + ab[1] * t], open = [], line = (a, b, state) => parts.push({ from: at(a), to: at(b), state });
            let z = clamp(ev[0][0]), d = ev[0][1], w = 0;
            for (const [t, v] of ev.slice(1)) {
                const y = clamp(t);
                if (y > z) {
                    if (d === 0) {
                        w += y - z;
                        if (open.length && z - open[open.length - 1][1] < 1e-9) open[open.length - 1][1] = y;
                        else open.push([z, y]);
                    }
                    line(z, y, d === 0 ? 'done' : 'off');
                }
                d += v;
                z = y;
            }
            const c = cr(A, B), s = c * w / 2;
            total += s;
            rows.push({ name: `${i}-${e}`, cells: [open.map(([a, b]) => `${fmt(a)}〜${fmt(b)}`).join(', ') || 'なし', fmt(w), c, fmt(s)] });
            now = null;
            fresh = true;
            step(['sort', 'cover', 'add'], `見えている割合は ${fmt(w)}。${fmt(w)} × ${c < 0 ? `(${c})` : c} / 2 = ${fmt(s)} を足す。`, views());
        }));
        fresh = false;
        step(['end'], `和集合の面積は ${fmt(total)}。`, views());
        return total;
    },
});
