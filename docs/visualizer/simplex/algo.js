Viz.define({
    inputHelp: '1 行目に最大にする式の係数「c1 c2」、続けて条件 a1 x + a2 y ≤ b を「a1 a2 b」で 1 行ずつ (5 行まで)。x ≥ 0、y ≥ 0 はいつも付く。',
    presets: [
        {
            name: '基本の例',
            text: '3 2\n1 1 8\n2 1 12\n1 3 18',
        },
        {
            name: '頂点を何度も通る',
            text: '2 5\n1 0 8\n1 1 11\n1 3 25\n-1 2 12',
        },
        {
            name: '非有界',
            text: '1 1\n-1 1 4\n1 -2 6',
        },
        {
            name: '原点が最大',
            text: '-1 -2\n1 1 9\n2 1 14',
        },
    ],
    random() {
        const c = [Viz.rand(-9, 9), Viz.rand(-9, 9)];
        let n = Viz.rand(1, 5);
        const rows = [];
        for (let i = 0; i < n; i++) {
            let a1 = Viz.rand(-9, 9);
            let a2 = Viz.rand(-9, 9);
            while (a1 === 0 && a2 === 0) {
                a1 = Viz.rand(-9, 9);
                a2 = Viz.rand(-9, 9);
            }
            const b = Viz.rand(0, 90);
            rows.push([a1, a2, b]);
        }
        const lines = [c.join(' ')];
        for (const r of rows) lines.push(r.join(' '));
        return lines.join('\n');
    },
    parse(text) {
        const t = Viz.intLines(text, '整数を空白で区切って書いてください'), c = t[0] || [], rows = t.slice(1);
        if (c.length !== 2 || c.some(v => Math.abs(v) > 9)) Viz.fail('1 行目に「c1 c2」を書いてください (-9〜9 の整数)');
        if (rows.length < 1 || rows.length > 5 || rows.some(r => r.length !== 3)) Viz.fail('条件は「a1 a2 b」の形で 1〜5 行書いてください');
        if (rows.some(([p, q]) => Math.abs(p) > 9 || Math.abs(q) > 9 || (!p && !q))) Viz.fail('a1 と a2 は -9〜9 で、どちらかは 0 以外にしてください');
        if (rows.some(r => r[2] < 0 || r[2] > 90)) Viz.fail('b は 0〜90 にしてください');
        return { c, rows };
    },

    run({ c, rows }, step) {
        const m = rows.length, W = m + 3, fmt = v => Viz.fmt(v, 2), names = ['x', 'y', ...rows.map((_, i) => `s${i + 1}`)];
        const T = rows.map(([p, q, b], i) => [p, q, ...rows.map((_, j) => i === j ? 1 : 0), b]);
        T.push([-c[0], -c[1], ...Array(m + 1).fill(0)]);
        const basis = rows.map((_, i) => i + 2);
        // 描く範囲: 条件を満たす交点の座標の最大値から決める
        const half = [...rows, [-1, 0, 0], [0, -1, 0]], ok = p => half.every(([a, b, d]) => a * p[0] + b * p[1] <= d + 1e-7);
        let L = 0;
        half.forEach(([a, b, d], i) => half.slice(i + 1).forEach(([e, f, g]) => {
            const det = a * f - b * e;
            if (!det) return;
            const p = [(d * f - b * g) / det, (a * g - d * e) / det];
            if (ok(p)) L = Math.max(L, p[0], p[1]);
        }));
        L = Math.max(4, L * 1.15);
        const clip = (poly, [a, b, d]) => poly.flatMap((p, i) => {
            const q = poly[(i + 1) % poly.length], u = a * p[0] + b * p[1] - d, v = a * q[0] + b * q[1] - d, res = u <= 1e-9 ? [p] : [];
            if ((u < -1e-9 && v > 1e-9) || (u > 1e-9 && v < -1e-9)) res.push([0, 1].map(k => p[k] + (q[k] - p[k]) * u / (u - v)));
            return res;
        });
        const region = rows.reduce(clip, [[0, 0], [L, 0], [L, L], [0, L]]);
        const borders = rows.map(([a, b, d]) => {
            const pts = [];
            if (b) pts.push([0, d / b], [L, (d - a * L) / b]);
            if (a) pts.push([d / a, 0], [(d - b * L) / a, L]);
            const on = pts.filter(p => p.every(v => v >= -1e-9 && v <= L + 1e-9));
            const far = on.find(p => Math.hypot(p[0] - on[0][0], p[1] - on[0][1]) > 1e-6);
            return far ? { from: on[0], to: far, state: 'alt' } : null;
        }).filter(l => l);
        const path = [[0, 0]], values = ['0'];
        let col = -1, row = -1, moving = false;
        const views = () => [
            { type: 'plane', name: '条件を満たす範囲', fitLines: true,
                polygons: region.length > 2 ? [{ points: region, state: 'range' }] : [],
                lines: [{ from: [0, 0], to: [L, 0] }, { from: [0, 0], to: [0, L] }, ...borders, ...(moving ? [{ from: path[path.length - 2], to: path[path.length - 1], state: 'now' }] : [])],
                points: [...path.map((p, i) => ({ x: p[0], y: p[1], label: `(${p.map(fmt).join(', ')})`, state: i === path.length - 1 ? 'active' : 'done' }))] },
            { type: 'table', name: '単体表', head: [...names, '右辺'], rows: T.map((r, i) => ({ name: i < m ? names[basis[i]] : '目的', cells: r.map((v, j) => ({ v: fmt(v), state: i === row && j === col ? 'active' : i === row ? 'range' : j === col ? 'cur' : '' })) })) },
            { type: 'list', name: '目的の値', items: values },
        ];
        step(['init'], '原点から始める。目的の値は 0。', views());
        for (;;) {
            moving = false;
            let s = 0;
            for (let j = 1; j < W - 1; j++) if (T[m][j] < T[m][s] - 1e-9) s = j;
            if (T[m][s] >= -1e-9) break;
            col = s;
            step(['enter'], `目的の行で一番小さいのは ${names[s]} の列の ${fmt(T[m][s])}。${names[s]} を増やすと値がよくなる。`, views());
            let r = -1;
            for (let i = 0; i < m; i++) {
                if (T[i][s] <= 1e-9) continue;
                const d = r < 0 ? -1 : T[i][W - 1] / T[i][s] - T[r][W - 1] / T[r][s];
                if (r < 0 || d < -1e-9 || (d < 1e-9 && basis[i] < basis[r])) r = i;
            }
            if (r < 0) {
                step(['unbounded'], `${names[s]} の列に正の係数がない。いくらでも大きくできるので、最大値はない。`, views());
                return null;
            }
            row = r;
            const out = names[basis[r]];
            step(['leave'], `(右辺) ÷ (係数) が一番小さいのは ${out} の行で ${fmt(T[r][W - 1] / T[r][s])}。${out} が先に 0 になる。`, views());
            const p = T[r][s];
            T[r] = T[r].map(v => v / p);
            T.forEach((q, i) => { if (i !== r) { const k = q[s]; T[i] = q.map((v, j) => { const w = v - k * T[r][j]; return Math.abs(w) < 1e-9 ? 0 : w; }); } });
            basis[r] = s;
            const at = v => basis.includes(v) ? T[basis.indexOf(v)][W - 1] : 0;
            path.push([at(0), at(1)]);
            values.push(fmt(T[m][W - 1]));
            col = row = -1;
            moving = true;
            step(['pivot'], `${names[s]} と ${out} を入れ替えた。(${fmt(at(0))}, ${fmt(at(1))}) に移り、目的の値は ${fmt(T[m][W - 1])}。`, views());
        }
        step(['end'], `目的の行に負の数がない。最大値は ${fmt(T[m][W - 1])}。`, views());
        return T[m][W - 1];
    },
});
