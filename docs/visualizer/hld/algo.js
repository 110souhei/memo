Viz.define({
    inputHelp: '1 行目に頂点 1, 2, 3, ... の親を順に書く (根は 0、親は自分より小さい番号、15 頂点まで)。2 行目から「path u v」を 1 行ずつ。',
    presets: [
        {
            name: '基本の例',
            text: `0 0 1 1 2 3 3 4 6 6 5
path 9 8
path 10 11`,
        },
        {
            name: '一本道',
            text: `0 1 2 3 4 5
path 1 5`,
        },
        {
            name: '二分木',
            text: `0 0 1 1 2 2 3 3 4 4 5 5
path 8 12
path 7 3`,
        },
    ],
    random() {
        const n = 11;
        const parents = Array.from({ length: n - 1 }, (_, i) =>
            Viz.rand(Math.max(0, i + 1 - 4), i)
        );
        const q = 2;
        const queries = [];
        for (let i = 0; i < q; i++) {
            const u = Viz.rand(0, n - 1);
            const v = Viz.rand(0, n - 1);
            queries.push(`path ${u} ${v}`);
        }
        return parents.join(' ') + '\n' + queries.join('\n');
    },
    parse(text) {
        const { a, queries } = Viz.parseQueries(text, {
            array: { min: 1, max: 14, lo: 0, hi: 13 },
            forms: ['path u v'],
            maxQ: 5,
        });
        // Ensure that the number of operations (queries) is between 1 and 5.
        if (queries.length < 1 || queries.length > 5) {
            Viz.fail('操作は 1〜5 個にしてください');
        }
        return { parent: [-1, ...a], queries };
    },
    run({ parent, queries }, step) {
        const n = parent.length;
        const children = Array.from({ length: n }, () => []);
        for (let v = 1; v < n; v++) children[parent[v]].push(v);

        const depth = Array(n).fill(0);
        for (let v = 1; v < n; v++) depth[v] = depth[parent[v]] + 1;

        const size = Array(n).fill(0);
        const heavy = Array(n).fill(-1);
        const edgeState = Array(n).fill(''); // child edge state

        const sizeKnown = Array(n).fill(false);
        const numbered = Array(n).fill(false);
        const inNum = Array(n).fill(null); // initialize with null to avoid sparse array
        const head = Array(n).fill(null);
        const group = Array(n).fill(0);

        let timer = 0;

        let curU = -1, curV = -1;
        const answers = [];
        let parts = [];
        let used = Array(n).fill(false);

        function views() {
            const nodes = [];
            for (let v = 0; v < n; v++) {
                let sub = '';
                if (numbered[v]) sub = String(inNum[v]);
                else if (sizeKnown[v]) sub = String(size[v]);

                let state = '';
                if (v === curU || v === curV) state += ' cur';
                if (numbered[v]) state += ' done';

                nodes.push({
                    parent: parent[v],
                    label: v,
                    sub,
                    state: state.trim(),
                    group: numbered[v] ? group[v] : 0,
                    edgeState: edgeState[v],
                });
            }

            // table rows: one row for 'head', one for 'in'
            const at = Array(n).fill(null);
            for (let v = 0; v < n; v++) if (numbered[v]) at[inNum[v]] = v;
            const tableRows = [
                { name: '頂点', cells: at.map((v, i) => (v === null ? null : used[i] ? { v, state: 'done' } : v)) },
                { name: 'head', cells: at.map(v => (v === null ? null : head[v])) },
            ];
            const tableHead = at.map((_, i) => i);

            const listParts = { type: 'list', name: '区間', items: parts };
            const listAns = { type: 'list', name: '答え', items: answers };

            return [
                { type: 'tree', name: '木 (根は頂点 0)', nodes, directed: true },
                { type: 'table', name: '番号の順', head: tableHead, rows: tableRows },
                listParts,
                listAns,
            ];
        }

        // initial state
        step([], '各頂点の部分木の大きさを、葉から順に求める。', views());

        function dfsSize(v) {
            size[v] = 1;
            let maxSize = 0;
            let maxChild = -1;
            for (const u of children[v]) {
                dfsSize(u);
                size[v] += size[u];
                if (
                    size[u] > maxSize ||
                    (size[u] === maxSize && u < maxChild)
                ) {
                    maxSize = size[u];
                    maxChild = u;
                }
            }
            heavy[v] = maxChild;
            sizeKnown[v] = true;
        }

        dfsSize(0);

        // set edge states
        for (let v = 1; v < n; v++) {
            if (heavy[parent[v]] === v) edgeState[v] = 'use';
            else edgeState[v] = 'alt';
        }
        step(['size'], '部分木の大きさがわかった。いちばん大きい子への辺を重い辺にする。', views());

        let chains = 0;
        const chainId = Array(n).fill(0);

        function dfsNumber(v, h) {
            head[v] = h;
            inNum[v] = timer++;
            numbered[v] = true;
            if (h === v) chainId[v] = chains++;
            group[v] = chainId[h] % 8;
            curU = v;
            step(
                ['number', 'head'],
                `頂点 ${v}: 番号は ${inNum[v]}。重い道の先頭は ${head[v]}。`,
                views()
            );
            const hc = heavy[v];
            if (hc !== -1) dfsNumber(hc, h);
            for (const u of children[v]) {
                if (u !== hc) dfsNumber(u, u);
            }
        }

        dfsNumber(0, 0);
        curU = -1;

        for (const q of queries) {
            const [u0, v0] = q.args;
            let u = u0;
            let v = v0;
            curU = u;
            curV = v;
            parts = [];
            used = Array(n).fill(false);
            let count = 0;

            while (head[u] !== head[v]) {
                const deepHead =
                    depth[head[u]] >= depth[head[v]] ? head[u] : head[v];
                const l = inNum[deepHead];
                const r =
                    deepHead === head[u] ? inNum[u] : inNum[v];
                const p = parent[deepHead];
                parts.push(`[${l}, ${r}]`);
                for (let i = l; i <= r; i++) used[i] = true;
                count += r - l + 1;
                if (deepHead === head[u]) curU = p;
                else curV = p;

                step(
                    ['climb', 'part'],
                    `${u} と ${v} は別の道。先頭が深い ${deepHead} の道で区間 [${l}, ${r}] を使い、${p} へ上る。`,
                    views()
                );

                if (depth[head[u]] >= depth[head[v]]) {
                    u = p;
                    curU = u;
                } else {
                    v = p;
                    curV = v;
                }
            }

            const l = Math.min(inNum[u], inNum[v]);
            const r = Math.max(inNum[u], inNum[v]);
            parts.push(`[${l}, ${r}]`);
            for (let i = l; i <= r; i++) used[i] = true;
            count += r - l + 1;

            step(
                ['last'],
                `${u} と ${v} は同じ道の上。区間 [${l}, ${r}] を使って終わり。頂点は全部で ${count} 個。`,
                views()
            );

            answers.push(count);
            curU = curV = -1;
        }

        step([], '全部のパスを区間に分けた。', views());
        return answers;
    },
});
