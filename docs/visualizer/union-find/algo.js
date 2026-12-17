Viz.define({
    inputHelp: '1 行目に頂点数 N (1〜12) を書いてください。2 行目から操作を 1 行ずつ: 「unite u v」は u と v のグループをまとめる、「same u v」は同じグループかを調べる (0 から数える)。',
    presets: [
        {
            name: '基本の例',
            text: '8\nunite 0 1\nunite 2 3\nunite 1 3\nsame 0 2\nunite 4 5\nunite 6 7\nunite 5 7\nunite 3 7\nsame 1 6'
        },
        {
            name: '経路圧縮',
            text: '8\nunite 0 1\nunite 2 3\nunite 0 2\nunite 4 5\nunite 6 7\nunite 4 6\nunite 0 4\nsame 7 3\nsame 7 1'
        },
        {
            name: 'まとめる必要がない',
            text: '6\nunite 0 1\nunite 1 2\nunite 2 0\nsame 3 4\nunite 3 4\nsame 3 4'
        }
    ],
    random() {
        const n = Viz.rand(2, 12);
        const Q = Viz.rand(1, 14);
        const ops = [];
        for (let i = 0; i < Q; ++i) {
            const type = Viz.rand(0, 1) ? 'unite' : 'same';
            const u = Viz.rand(0, n - 1);
            let v = Viz.rand(0, n - 1);
            while (v === u) v = Viz.rand(0, n - 1);
            ops.push(`${type} ${u} ${v}`);
        }
        return `${n}\n` + ops.join('\n');
    },
    parse(text) {
        const lines = text.replace(/\r?\n/g, '\n').trim().split('\n');
        if (!lines.length) Viz.fail('1 行目に頂点数 N (1〜12) を書いてください');
        const n = parseInt(lines[0].trim());
        if (!Number.isInteger(n) || n < 1 || n > 12) Viz.fail('1 行目に頂点数 N (1〜12) を書いてください');
        const rest = lines.slice(1).join('\n');
        const qs = Viz.parseQueries(rest, { forms: ['unite u v', 'same u v'], maxQ: 14 });
        qs.queries.forEach(q => {
            const [u, v] = q.args;
            if (u < 0 || u >= n || v < 0 || v >= n) {
                Viz.fail(`頂点の番号は 0 以上 ${n - 1} 以下にしてください`);
            }
        });
        return { n, queries: qs.queries };
    },
    run({ n, queries }, step) {
        const par = Array.from({ length: n }, (_, v) => v), size = Array(n).fill(1), answers = [];
        let cur = -1, path = [], moved = [];
        const views = () => [
            {
                type: 'tree', name: 'グループの木',
                nodes: par.map((p, v) => ({
                    parent: p === v ? -1 : p, label: v, sub: p === v ? size[v] : null, group: v % 8,
                    state: (p === v ? 'done' : path.includes(v) ? 'active' : '') + (v === cur ? ' cur' : ''),
                    edgeState: moved.includes(v) ? 'now' : '',
                })),
            },
            {
                type: 'table', name: '配列', head: par.map((_, v) => v),
                rows: [{ name: 'par', cells: par }, { name: 'size', cells: par.map((p, v) => (p === v ? size[v] : null)) }],
            },
            { type: 'list', name: '答え', items: answers.map(a => ({ v: a ? 'はい' : 'いいえ', state: 'done' })) },
        ];
        // 根を探し、通った頂点を根に直接つなぐ
        function find(v, key) {
            path = [v];
            while (par[path[path.length - 1]] !== path[path.length - 1]) path.push(par[path[path.length - 1]]);
            const r = path[path.length - 1];
            cur = v;
            moved = path.slice(0, -1).filter(u => par[u] !== r);
            for (const u of moved) par[u] = r;
            step([key, 'climb', ...(moved.length ? ['comp'] : [])],
                (v === r ? `頂点 ${v} は根。` : `頂点 ${v} の根は ${r} (通った道: ${path.join(' → ')})。`) +
                (moved.length ? `${moved.join(', ')} の親を ${r} につなぎ直す。` : ''), views());
            return r;
        }
        const clear = () => { cur = -1; path = []; moved = []; };
        step(['init'], `${n} 個の頂点が、それぞれ 1 人のグループ。`, views());
        for (const { kind, args: [u, v] } of queries) {
            if (kind === 'unite') {
                let a = find(u, 'find'), b = find(v, 'find');
                clear();
                if (a === b) {
                    step(['eq'], `根が同じ ${a} なので、${u} と ${v} はすでに同じグループ。`, views());
                    continue;
                }
                const text = `大きさは ${size[a]} と ${size[b]}。`;
                if (size[a] < size[b]) [a, b] = [b, a];
                par[b] = a; size[a] += size[b]; moved = [b];
                step(['link'], `${text}${b} の親を ${a} にする。大きさは ${size[a]} になる。`, views());
            } else {
                const a = find(u, 'same'), b = find(v, 'same');
                clear();
                answers.push(a === b);
                step(['same'], a === b ? `根が同じなので、${u} と ${v} は同じグループ。` : `根が ${a} と ${b} で違うので、${u} と ${v} は別のグループ。`, views());
            }
        }
        clear();
        const groups = par.filter((p, v) => p === v).length;
        step([], `全部の操作が終わった。グループは ${groups} 個。`, views());
        return { answers, groups };
    },
});
