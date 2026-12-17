Viz.define({
    inputHelp: '点を 1 行に 1 つずつ「x y」で書く (0〜50 の整数、2〜14 個)。',
    presets: [
        {
            name: '基本の例',
            text: [
                '3 8',
                '8 30',
                '12 14',
                '17 41',
                '21 22',
                '26 9',
                '28 24',
                '35 38',
                '41 12',
                '46 29',
            ].join('\n'),
        },
        {
            name: '境目をまたぐ',
            text: [
                '2 10',
                '9 33',
                '15 3',
                '23 25',
                '26 26',
                '34 8',
                '41 40',
                '48 18',
            ].join('\n'),
        },
        {
            name: '片側に固まる',
            text: [
                '5 5',
                '8 12',
                '11 4',
                '13 9',
                '40 45',
                '44 30',
                '48 10',
            ].join('\n'),
        },
    ],
    random() {
        const n = Viz.rand(2, 14);
        let out = [];
        for (let i = 0; i < n; i++) {
            out.push([Viz.rand(0, 50), Viz.rand(0, 50)].join(' '));
        }
        return out.join('\n');
    },
    parse(text) {
        return Viz.parsePoints(text, { min: 2, max: 14, lo: 0, hi: 50 });
    },
    run(points, step) {
        const p = points.map(q => q.slice()).sort((a, b) => a[0] - b[0] || a[1] - b[1]), n = p.length;
        const ids = p.map((_, i) => i);
        let best = Infinity, pair = null, seg = [0, n], band = [], split = null, now = null;
        const join = ([a, b], state) => ({ from: p[a], to: p[b], state });
        const views = () => [
            {
                type: 'plane', name: '平面',
                points: p.map(([x, y], i) => ({
                    x, y, label: i,
                    state: (pair && pair.includes(i) ? 'done' : band.includes(i) ? 'active' : i >= seg[0] && i < seg[1] ? 'range' : '') + (now && now.includes(i) ? ' cur' : ''),
                })),
                lines: [
                    ...(split === null ? [] : [{ from: [split, 0], to: [split, 50], state: 'alt' }]),
                    ...(pair ? [join(pair, 'done')] : []),
                    ...(now && now !== pair ? [join(now, 'now')] : []),
                ],
            },
            { type: 'list', name: '最短距離の 2 乗', items: [best === Infinity ? '∞' : best] },
            { type: 'list', name: '帯 (y の順)', items: band.map(v => ({ v, state: 'active' })) },
        ];
        function solve(l, r) {
            seg = [l, r];
            if (r - l === 1) {
                step(['leaf'], `点 ${l} だけなので、組はない。`, views());
                return;
            }
            const m = (l + r) >> 1;
            step(['split'], `区間 [${l}, ${r}) を、点 ${m} の前で左右に分ける。`, views());
            solve(l, m);
            solve(m, r);
            seg = [l, r];
            split = p[m][0];
            band = ids.slice(l, r).filter(i => (p[i][0] - split) ** 2 < best).sort((a, b) => p[a][1] - p[b][1] || a - b);
            step(['band'], best === Infinity
                ? `境目は x = ${split}。まだ組がないので、区間の全部の点を比べる。`
                : `境目 x = ${split} から距離の 2 乗が ${best} 未満の点は ${band.length} 個。`, views());
            for (let i = 0; i < band.length; i++) {
                for (let j = i - 1; j >= 0 && (p[band[i]][1] - p[band[j]][1]) ** 2 < best; j--) {
                    const a = band[j], b = band[i], e = (p[a][0] - p[b][0]) ** 2 + (p[a][1] - p[b][1]) ** 2;
                    const text = `点 ${a} と点 ${b}: 距離の 2 乗は ${e}`;
                    now = [a, b];
                    if (e < best) {
                        const old = best === Infinity ? '∞' : best;
                        best = e;
                        pair = now;
                        step(['near', 'upd'], `${text} で、${old} より小さい。更新する。`, views());
                    } else {
                        step(['near'], `${text}。${best} 以上なので変わらない。`, views());
                    }
                }
            }
            now = null; split = null; band = [];
        }
        step(['sort'], `${n} 個の点を x 座標の順に並べて番号をつける。`, views());
        solve(0, n);
        seg = [0, 0];
        step(['end'], `最近点対は点 ${pair[0]} と点 ${pair[1]} で、距離の 2 乗は ${best} (距離は約 ${Math.sqrt(best).toFixed(2)})。`, views());
        return best;
    },
});
