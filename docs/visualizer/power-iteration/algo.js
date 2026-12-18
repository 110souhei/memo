Viz.define({
    inputHelp: '対称行列 a b / b c を「a b c」で 1 行に書く (-9〜9 の整数)。',
    presets: [
        { name: '基本の例', text: '2 1 3' },
        { name: 'ゆっくりそろう', text: '5 1 4' },
        { name: '負の固有値', text: '-4 2 1' },
        { name: '速くそろう', text: '9 3 1' },
    ],
    random() {
        function randInt(a, b) { return Viz.rand(a, b); }
        // generate until the dominant eigenvalue is at least 1.15 times the other
        while (true) {
            const a = randInt(-6, 9);
            const c = randInt(-6, 9);
            const b = randInt(1, 5);
            const t = a + c;
            const d = (a - c) / 2;
            const sq = Math.sqrt(d * d + b * b);
            const lam1 = t / 2 + sq;
            const lam2 = t / 2 - sq;
            if (Math.abs(lam1) > Math.abs(lam2) * (1.15 + 1e-12)) return `${a} ${b} ${c}`;
            if (Math.abs(lam2) > Math.abs(lam1) * (1.15 + 1e-12)) return `${a} ${b} ${c}`;
        }
    },
    parse(text) {
        const t = Viz.intLines(text, '「a b c」を 1 行に書いてください (-9〜9 の整数)');
        if (t.length !== 1 || t[0].length !== 3 || t[0].some(v => Math.abs(v) > 9)) Viz.fail('「a b c」を 1 行に書いてください (-9〜9 の整数)');
        const [a, b, c] = t[0], mid = (a + c) / 2, r = Math.hypot((a - c) / 2, b), [p, q] = [Math.abs(mid + r), Math.abs(mid - r)];
        if (Math.max(p, q) < 1e-9 || Math.max(p, q) < 1.15 * Math.min(p, q)) Viz.fail('2 つの固有値の絶対値が近すぎます。別の行列にしてください');
        return t[0];
    },

    run([a, b, c], step) {
        const fmt = v => Viz.fmt(v, 4), vec = v => `(${v.map(fmt).join(', ')})`, mid = (a + c) / 2, r = Math.hypot((a - c) / 2, b);
        const big = Math.abs(mid + r) > Math.abs(mid - r) ? mid + r : mid - r;
        const e = b ? [b, big - a] : a === big ? [1, 0] : [0, 1], el = Math.hypot(...e), eig = e.map(v => v / el);
        let v = b ? [1, 0] : [0.8, 0.6], w = null, lambda = null, last = null, end = false, fresh = [];
        if (Math.abs(v[0] * eig[0] + v[1] * eig[1]) < 1e-9) v = [0.6, 0.8];
        const old = [], rows = [];
        const long = u => { const l = Math.hypot(...u) || 1; return u.map(x => 1.3 * x / l); };
        const views = () => [
            { type: 'plane', name: 'ベクトルの向き', fitLines: true,
                circles: [{ x: 0, y: 0, r: 1, state: '' }],
                points: [{ x: 0, y: 0, label: 'O' }],
                lines: [{ from: [-1.35, 0], to: [1.35, 0] }, { from: [0, -1.35], to: [0, 1.35] }, ...(end ? [{ from: long(eig), to: long(eig).map(x => -x), state: 'done' }] : []), ...old.slice(-4).map(u => ({ from: [0, 0], to: u, state: 'off' })), ...(w ? [{ from: [0, 0], to: long(w), state: 'alt' }] : []), { from: [0, 0], to: v, state: 'now' }] },
            { type: 'table', name: '近似値', head: ['v', 'w = A v', 'λ'], rows: rows.slice(-8).map((o, i, all) => ({ name: o.name, cells: o.cells.map((x, j) => x === null ? null : { v: x, state: i === all.length - 1 && fresh.includes(j) ? 'active' : '' }) })) },
        ];
        const mul = () => {
            w = [a * v[0] + b * v[1], b * v[0] + c * v[1]];
            last = lambda;
            lambda = v[0] * w[0] + v[1] * w[1];
        };
        const norm = () => { const l = Math.hypot(...w); old.push(v); v = w.map(x => x / l); w = null; };
        rows.push({ name: '1 回目', cells: [vec(v), null, null] });
        fresh = [0];
        step(['init'], `長さ 1 のベクトル ${vec(v)} から始める。`, views());
        const settled = () => last !== null && Math.abs(lambda - last) < 1e-10;
        let k = 0;
        while (k < 10 && !settled()) {
            mul();
            k++;
            rows[rows.length - 1].cells = [vec(v), vec(w), fmt(lambda)];
            fresh = [1, 2];
            step(['mul', 'rayleigh'], `A を掛けて ${vec(w)}。固有値の近似値は ${fmt(lambda)}。`, views());
            if (settled()) break;
            norm();
            rows.push({ name: `${k + 1} 回目`, cells: [vec(v), null, null] });
            fresh = [0];
            step(['norm'], `長さを 1 にそろえて、v = ${vec(v)}。`, views());
        }
        if (!settled()) {
            const from = k;
            while (k < 400 && !settled()) { mul(); k++; if (!settled()) norm(); }
            rows[rows.length - 1] = { name: `${k} 回目`, cells: [vec(v), w ? vec(w) : null, fmt(lambda)] };
            fresh = [0, 1, 2];
            step(['mul', 'rayleigh', 'norm'], `さらに ${k - from} 回くり返した。固有値の近似値は ${fmt(lambda)}。`, views());
        }
        end = true;
        w = null;
        fresh = [];
        step(['end'], `値が変わらなくなった。絶対値が一番大きい固有値は ${fmt(lambda)}。`, views());
        return lambda;
    },
});
