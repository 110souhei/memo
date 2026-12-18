Viz.define({
    inputHelp: '英小文字の文字列を 1 つ (16 文字まで)。',
    presets: [
        { name: '基本の例', text: 'mississippi' },
        { name: 'くり返しの中のくり返し', text: 'aabaabaab' },
        { name: '全部同じ', text: 'aaaaaa' },
        { name: 'くり返しがない', text: 'abcab' },
    ],
    random() {
        return Viz.randomWord(12, 'ab');
    },
    parse(text) {
        const s = text.trim();
        if (!/^[a-z]{1,16}$/.test(s)) Viz.fail('英小文字を 1〜16 文字書いてください');
        return s;
    },
    run(S, step) {
        const n = S.length, half = Math.max(1, Math.ceil(n / 2)), found = [];
        let grow = null, range = null, mid = -1, hit = null, kept = null;     // hit: いま見つけたくり返し、grow: [左 x, 左 y, 右 x, 右 y]
        const blank = () => Array.from({ length: 4 }, () => Array(half).fill(null));
        const letter = i => {
            const inside = hit ? hit.L <= i && i < hit.R : range && range[0] <= i && i < range[1];
            return [inside ? (hit ? 'active' : 'range') : '', i === mid ? 'cur' : ''].join(' ').trim();
        };
        const show = ({ p, L, R }) => `p=${p} [${L}, ${R}) ${S.slice(L, R)}`;
        const views = () => [
            { type: 'table', name: '文字列', head: [...S].map((_, i) => `${i}`), rows: [{ name: 'S', cells: [...S].map((v, i) => ({ v, state: letter(i) })) }] },
            {
                type: 'table', name: '真ん中からの伸び', head: Array.from({ length: half }, (_, i) => `p=${i + 1}`),
                rows: (grow || blank()).map((row, k) => ({
                    name: ['左: x', '左: y', '右: x', '右: y'][k],
                    cells: row.map((v, i) => v === null ? null : { v, state: hit && hit.p === i + 1 && hit.right === k >> 1 ? 'done' : '' }),
                })),
            },
            { type: 'list', name: '見つかったくり返し', vertical: true, items: (kept || found).map(r => ({ v: show(r), state: r === hit ? 'active' : '' })) },
        ];
        // 区間 [l, r) の中で、i と i + p から左右に何文字伸びるか (左は i − 1 から)
        const extend = (i, p, l, r) => {
            let x = 0, y = 0;
            while (i - 1 - x >= l && S[i - 1 - x] === S[i - 1 - x + p]) x++;
            while (i + p + y < r && S[i + y] === S[i + p + y]) y++;
            return [x, y];
        };

        step([], `長さ ${n} の文字列の、くり返しを全部探す。`, views());
        const stack = [[0, n]];
        while (stack.length) {
            const [l, r] = stack.pop();
            if (r - l < 2) continue;
            const m = (l + r) >> 1, list = [];
            stack.push([m, r], [l, m]);
            range = [l, r];
            mid = m;
            grow = blank();
            for (let p = 1; p <= m - l; p++) {
                const [x, y] = [grow[0][p - 1], grow[1][p - 1]] = extend(m - p, p, l, r);
                if (y > 0 && x + y >= p) list.push({ p, L: m - p - x, R: m + y, right: 0 });
            }
            for (let p = 1; p <= r - m; p++) {
                const [x, y] = [grow[2][p - 1], grow[3][p - 1]] = extend(m, p, l, r);
                if (x > 0 && x < p && x + y >= p) list.push({ p, L: m - x, R: m + p + y, right: 1 });
            }
            step([...(l || r < n ? ['rec'] : []), 'split', 'left', 'right'], `[${l}, ${r}) を ${m} で分け、${m} をまたぐくり返しを調べる。`, views());
            for (const c of list) {
                const { p, L, R } = c;
                if ((L > 0 && S[L - 1] === S[L - 1 + p]) || (R < n && S[R] === S[R - p])) continue;     // 全体の中では、まだ伸ばせる
                found.push(c);
                hit = c;
                step(['add'], `周期 ${p}: ${S.slice(L, R)} ([${L}, ${R})) は、もう左右に伸ばせない。`, views());
            }
            hit = null;
        }
        range = grow = null;
        mid = -1;
        kept = found.filter(a => !found.some(b => b.L === a.L && b.R === a.R && b.p < a.p)).sort((a, b) => a.p - b.p || a.L - b.L);
        step(['uniq'], `同じ区間では最小の周期だけを残す。連は ${kept.length} 個。`, views());
        return kept.map(({ p, L, R }) => [p, L, R]);
    },
});
