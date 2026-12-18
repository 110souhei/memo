Viz.define({
    inputHelp: '1 行目に「1, 2, …, n-1 の親」を空白で区切って (根は 0)。2 行目に「選ぶ頂点」を空白で区切って (0 以上 n-1 以下) 書く。',
    presets: [
        {
            name: '基本の例',
            text: '0 0 1 1 2 2 3 4 4 6 6\n7 9 10 5',
        },
        {
            name: '一本道に近い',
            text: '0 1 2 3 3 5\n4 6',
        },
        {
            name: '葉を全部',
            text: '0 0 1 1 2 2\n3 4 5 6',
        },
    ],
    random() {
        const n = 12; // 11 parents
        const parents = [];
        for (let i = 1; i < n; i++) {
            parents.push(Viz.rand(Math.max(0, i - 4), i - 1));
        }
        const chosen = [];
        while (chosen.length < 4) {
            const v = Viz.rand(0, n - 1);
            if (!chosen.includes(v)) chosen.push(v);
        }
        return parents.join(' ') + '\n' + chosen.join(' ');
    },
    parse(text) {
        const lines = text.split('\n').filter(l => l.trim() !== '');
        if (lines.length !== 2) {
            Viz.fail('1 行目に親、2 行目に選ぶ頂点を書いてください');
        }
        const parTokens = lines[0].trim().split(/\s+/);
        const n = parTokens.length + 1;
        const parent = Array(n).fill(-1);
        for (let i = 1; i < n; i++) {
            const p = Number(parTokens[i - 1]);
            if (!Number.isInteger(p) || p < 0 || p >= i) {
                Viz.fail(`頂点 ${i} の親は ${i} より小さい番号にしてください`);
            }
            parent[i] = p;
        }
        const chosenTokens = lines[1].trim().split(/\s+/).filter(t => t !== '');
        if (chosenTokens.some(t => !/^-?\d+$/.test(t)))
            Viz.fail('選ぶ頂点は整数で書いてください');
        const chosen = chosenTokens.map(t => Number(t));
        if (chosen.some(v => v < 0 || v >= n)) {
            Viz.fail(`選ぶ頂点は 0 以上 ${n - 1} 以下にしてください`);
        }
        const uniq = new Set(chosen);
        if (uniq.size !== chosen.length) {
            Viz.fail('選ぶ頂点は違う番号にしてください');
        }
        return { parent, chosen };
    },
    run({ parent, chosen }, step) {
        const n = parent.length;
        const children = Array.from({ length: n }, () => []);
        for (let v = 1; v < n; v++) children[parent[v]].push(v);
        const inOrder = Array(n).fill(0);
        const depth = Array(n).fill(0);
        let timer = 0;
        const dfs = v => {
            inOrder[v] = timer++;
            for (const c of children[v]) {
                depth[c] = depth[v] + 1;
                dfs(c);
            }
        };
        dfs(0);
        const lca = (u, v) => {
            let a = u, b = v;
            while (depth[a] > depth[b]) a = parent[a];
            while (depth[b] > depth[a]) b = parent[b];
            while (a !== b) {
                a = parent[a];
                b = parent[b];
            }
            return a;
        };
        let kept = [];          // the current sequence of vertices
        let curSet = [];        // vertices of this step
        const edges = [];
        const views = () => [
            {
                type: 'tree',
                name: '元の木 (下の数字は in)',
                nodes: Array.from({ length: n }, (_, v) => ({
                    parent: parent[v],
                    label: String(v),
                    sub: String(inOrder[v]),
                    state: [chosen.includes(v) ? 'active' : '', kept.includes(v) ? 'done' : '', curSet.includes(v) ? 'cur' : ''].filter(Boolean).join(' '),
                })),
            },
            { type: 'list', name: '並べた順', items: kept.slice() },
            { type: 'list', name: 'Auxiliary Tree の辺', items: edges.map(([p, v]) => `${p}-${v}`) },
        ];

        kept = [...chosen].sort((a, b) => inOrder[a] - inOrder[b]);
        step(['sort'], `選んだ頂点を in の小さい順に並べる: ${kept.join(', ')}。`, views());

        const sorted = kept.slice();
        for (let i = 0; i + 1 < sorted.length; i++) {
            const a = sorted[i], b = sorted[i + 1];
            const p = lca(a, b);
            kept.push(p);
            curSet = [a, b, p];
            step(['lca'], `LCA(${a}, ${b}) = ${p} を加える。`, views());
        }

        kept = kept.slice().sort((a, b) => inOrder[a] - inOrder[b]).filter((v, i, arr) => i === 0 || arr[i - 1] !== v);
        curSet = [];
        step(['uniq'], `並べ直して重複を除く: ${kept.join(', ')}。`, views());

        for (let i = 1; i < kept.length; i++) {
            const prev = kept[i - 1], v = kept[i];
            const p = lca(prev, v);
            edges.push([p, v]);
            curSet = [prev, v, p];
            step(['link'], `LCA(${prev}, ${v}) = ${p} なので、${v} の親は ${p}。`, views());
        }

        curSet = [];
        step(['end'], `頂点 ${kept.length} 個の Auxiliary Tree ができた。`, views());
        return edges.slice().sort((x, y) => x[1] - y[1]);
    },
});
