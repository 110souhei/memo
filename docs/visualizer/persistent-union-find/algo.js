Viz.define({
    inputHelp: '1 行目に頂点数 (2〜9)、続けて「unite k u v」(版 k から新しい版を作る)「same k u v」を 1 行ずつ (10 行まで)。',
    presets: [
        { name: '基本の例', text: '6\nunite 0 0 1\nunite 1 2 3\nunite 2 0 2\nsame 3 1 3\nunite 1 1 4\nsame 4 4 0\nsame 4 2 3\nsame 2 2 3' },
        { name: '枝分かれ', text: '5\nunite 0 0 1\nunite 0 1 2\nunite 0 3 4\nunite 3 0 3\nsame 1 0 1\nsame 4 0 4\nsame 2 0 1' },
        { name: 'もう同じ集合', text: '4\nunite 0 0 1\nunite 1 1 0\nsame 2 0 1' },
    ],
    random() {
        const kinds = ['unite', 'unite', ...Viz.shuffle(['unite', 'unite', 'unite', 'same', 'same', 'same', 'same'])];
        let count = 1;
        const lines = kinds.map(kind => {
            const k = Viz.rand(Math.max(0, count - 3), count - 1), [u, v] = Viz.shuffle([0, 1, 2, 3, 4, 5, 6]);
            if (kind === 'unite') count++;
            return `${kind} ${k} ${u} ${v}`;
        });
        return ['7', ...lines].join('\n');
    },
    parse(text) {
        const lines = text.split('\n').map(l => l.trim()).filter(l => l);
        const n = /^\d+$/.test(lines[0] || '') ? +lines[0] : 0;
        if (n < 2 || n > 9) Viz.fail('1 行目に頂点数を書いてください (2〜9)');
        if (lines.length < 2 || lines.length > 11) Viz.fail('質問は 1〜10 個にしてください');
        let count = 1;
        const queries = lines.slice(1).map(line => {
            const m = /^(unite|same)\s+(\d+)\s+(\d+)\s+(\d+)$/.exec(line);
            if (!m) Viz.fail('質問は「unite k u v」か「same k u v」の形にしてください');
            const [k, u, v] = [+m[2], +m[3], +m[4]];
            if (k >= count) Viz.fail(`版 ${k} はまだありません`);
            if (u >= n || v >= n || u === v) Viz.fail(`頂点は 0〜${n - 1} の違う 2 つにしてください`);
            if (m[1] === 'unite') count++;
            return { kind: m[1], args: [k, u, v] };
        });
        return { n, queries };
    },
    run({ n, queries }, step) {
        const ver = [Array(n).fill(-1)], from = [-1];       // 根には −大きさを入れる。from: もとにした版
        const answers = [], result = [];
        let shown = 0, used = -1, made = -1, pair = [], way = [], joined = -1, written = [];
        const path = (k, x) => {
            const list = [x];
            while (ver[k][x] >= 0) list.push(x = ver[k][x]);
            return list;
        };
        const views = () => [
            {
                type: 'tree', name: 'Union-Find の森',
                nodes: ver[shown].map((p, v) => ({
                    parent: Math.max(p, -1), label: `${v}`, sub: p < 0 ? `${-p}個` : null,
                    state: [v === joined ? 'done' : way.includes(v) ? 'active' : '', pair.includes(v) ? 'cur' : ''].join(' ').trim(),
                })),
            },
            {
                type: 'table', name: '版ごとの親 (根は −大きさ)', head: ver[0].map((_, v) => `${v}`),
                rows: ver.map((row, k) => ({
                    name: `版 ${k}`,
                    cells: row.map((x, v) => ({ v: x, state: k === used ? 'range' : k === made && written.includes(v) ? 'active' : '' })),
                })),
            },
            { type: 'tree', name: '版の木', nodes: from.map((p, k) => ({ parent: p, label: `${k}`, state: k === made ? 'done cur' : k === used ? 'cur' : '' })) },
            { type: 'list', name: '答え', items: [...answers] },
        ];

        step([], `版 0: ${n} 個の頂点がばらばらにある。`, views());
        for (const { kind, args: [k, u, v] } of queries) {
            shown = used = k;
            made = joined = -1;
            written = [];
            pair = [u, v];
            const pu = path(k, u), pv = path(k, v);
            let x = pu[pu.length - 1], y = pv[pv.length - 1];
            way = [...pu, ...pv];
            const found = `${kind} ${k} ${u} ${v}: 版 ${k} で、${u} の根は ${x}、${v} の根は ${y}。`;
            if (kind === 'same') {
                result.push(x === y);
                answers.push(x === y ? '同じ' : '違う');
                step(['same', 'find'], `${found}${x === y ? '同じ集合。' : '違う集合。'}`, views());
                continue;
            }
            step(['unite', 'find'], found, views());
            const next = [...ver[k]];
            if (x !== y) {
                if (-next[x] < -next[y]) [x, y] = [y, x];
                next[x] += next[y];
                next[y] = x;
                joined = y;
                written = [x, y];
            }
            ver.push(next);
            from.push(k);
            shown = made = ver.length - 1;
            way = [];
            if (joined >= 0) step(['merge'], `小さい方の根 ${y} を ${x} につないで、版 ${made} にする。書き換えたのは 2 か所だけ。`, views());
            else step(['noop'], `根が同じなので、版 ${k} と同じ中身の版 ${made} を作る。`, views());
        }
        shown = ver.length - 1;
        used = made = joined = -1;
        pair = [];
        way = [];
        written = [];
        step([], `全部の質問に答えた。版は ${ver.length} 個。`, views());
        return result;
    },
});
