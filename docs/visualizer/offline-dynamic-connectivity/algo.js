Viz.define({
    inputHelp: '1 行目に頂点数 N (2〜6)。2 行目から「add u v」(辺を足す)、「del u v」(辺を消す)、「conn u v」(つながっているか) を 1 行ずつ (8 個まで)。',
    presets: [
        {
            name: '基本の例',
            text: '4\nadd 0 1\nadd 1 2\nconn 0 2\ndel 0 1\nconn 0 2\nadd 2 3\nadd 0 3\nconn 0 1',
        },
        {
            name: '消して足し直す',
            text: '3\nadd 0 1\nconn 0 1\ndel 0 1\nconn 0 1\nadd 0 1\nconn 0 1',
        },
        {
            name: '三角形',
            text: '3\nadd 0 1\nadd 1 2\nadd 0 2\ndel 0 1\nconn 0 1\ndel 1 2\nconn 0 1\nconn 1 2',
        },
    ],
    random() {
        const N = Viz.rand(2, 6);
        const pairs = [];
        for (let u = 0; u < N; u++) for (let v = u + 1; v < N; v++) pairs.push([u, v]);
        Viz.shuffle(pairs);
        const Q = Viz.rand(1, 8);
        const queries = [];
        const present = new Set();
        for (let i = 0; i < Q; i++) {
            const options = [];
            if (present.size > 0) options.push('del');
            if (pairs.length > 0) options.push('add');
            options.push('conn');
            const kind = options[Viz.rand(0, options.length - 1)];
            if (kind === 'add') {
                const [u, v] = pairs.shift();
                queries.push(`add ${u} ${v}`);
                present.add(`${u}-${v}`);
            } else if (kind === 'del') {
                const key = [...present][Viz.rand(0, present.size - 1)];
                const [u, v] = key.split('-').map(Number);
                queries.push(`del ${u} ${v}`);
                present.delete(key);
            } else {
                const [u, v] = pairs[0] || [0, 1];
                queries.push(`conn ${u} ${v}`);
            }
        }
        if (!queries.some(q => q.startsWith('conn'))) queries[queries.length - 1] = `conn 0 1`;
        return `${N}\n${queries.join('\n')}`;
    },
    parse(text) {
        const lines = text.trim().split(/\n/);
        if (lines.length < 2) Viz.fail('入力は最低2行必要です。');
        const N = parseInt(lines[0], 10);
        if (!(2 <= N && N <= 6)) Viz.fail(`頂点数は 2 以上 6 以下でなければなりません。`);
        const queryText = lines.slice(1).join('\n');
        const parsed = Viz.parseQueries(queryText, {
            forms: ['add u v', 'del u v', 'conn u v'],
            maxQ: 8,
        });
        const queries = parsed.queries;
        const edgeSet = new Set();
        let hasConn = false;
        for (const { kind, args } of queries) {
            const [u, v] = args;
            if (u < 0 || u >= N || v < 0 || v >= N) Viz.fail(`頂点番号は 0 以上 ${N-1} 以下である必要があります。`);
            if (u === v) Viz.fail(`u と v は異なる頂点である必要があります。`);
            const key = u < v ? `${u}-${v}` : `${v}-${u}`;
            if (kind === 'add') {
                if (edgeSet.has(key)) Viz.fail(`すでにある辺は add できません。`);
                edgeSet.add(key);
            } else if (kind === 'del') {
                if (!edgeSet.has(key)) Viz.fail(`ない辺は del できません。`);
                edgeSet.delete(key);
            } else { // conn
                hasConn = true;
            }
        }
        if (!hasConn) Viz.fail('少なくとも1つの conn を書いてください。');
        return { n: N, queries };
    },
    run({ n, queries }, step) {
        const Q = queries.length;
        let size = 1;
        while (size < Q) size <<= 1;
        const seg = Array(2 * size).fill(0).map(() => []);
        const edgeInfoList = [];
        const uniqueEdges = [];
        const present = new Map();

        // helper to add an edge to the segment tree
        const addEdgeToSeg = (node, nl, nr, l, r, e) => {
            if (l >= nr || r <= nl) return;
            if (l <= nl && nr <= r) {
                seg[node].push(e);
                return;
            }
            const mid = (nl + nr) >> 1;
            const left = node * 2 + 1;
            const right = node * 2 + 2;
            addEdgeToSeg(left, nl, mid, l, r, e);
            addEdgeToSeg(right, mid, nr, l, r, e);
        };

        for (let t = 0; t < Q; t++) {
            const { kind, args } = queries[t];
            const [u, v] = args;
            const a = Math.min(u, v), b = Math.max(u, v);
            const key = `${a}-${b}`;
            if (kind === 'add') {
                if (present.has(key)) Viz.fail(`既にある辺は add できません (時間 ${t})`);
                present.set(key, t);
                if (!uniqueEdges.some(e => e.u === a && e.v === b)) uniqueEdges.push({ u: a, v: b });
            } else if (kind === 'del') {
                if (!present.has(key)) Viz.fail(`ない辺は del できません (時間 ${t})`);
                const l = present.get(key);
                const r = t;
                present.delete(key);
                const edge = { u: a, v: b };
                edgeInfoList.push({ ...edge, l, r });
                addEdgeToSeg(0, 0, size, l, r, edge);
            }
        }
        for (const [key, l] of present.entries()) {
            const [a, b] = key.split('-').map(Number);
            const r = Q;
            const edge = { u: a, v: b };
            edgeInfoList.push({ ...edge, l, r });
            addEdgeToSeg(0, 0, size, l, r, edge);
        }

        const totalNodes = 2 * size - 1;
        const parentTree = Array(totalNodes).fill(-1);
        const larr = Array(totalNodes).fill(0);
        const rarr = Array(totalNodes).fill(0);
        const sub = Array(totalNodes).fill('');
        const hasConn = Array(totalNodes).fill(false);
        const leafOffset = size - 1;
        for (let t = 0; t < Q; t++) {
            if (queries[t].kind === 'conn') hasConn[leafOffset + t] = true;
        }
        for (let i = leafOffset - 1; i >= 0; i--) hasConn[i] = hasConn[2 * i + 1] || hasConn[2 * i + 2];

        const buildTree = (node, l, r) => {
            larr[node] = l;
            rarr[node] = r;
            if (node < size - 1) {
                const mid = (l + r) >> 1;
                const left = node * 2 + 1;
                const right = node * 2 + 2;
                parentTree[left] = node;
                parentTree[right] = node;
                buildTree(left, l, mid);
                buildTree(right, mid, r);
            }
        };
        buildTree(0, 0, size);
        for (let i = 0; i < totalNodes; i++) {
            sub[i] = i < size - 1 ? `${larr[i]}-${rarr[i] - 1}` : `t=${larr[i]}`;
        }

        let curNode = -1;
        const activeNodes = [];
        const answers = [];
        const uf = Array(n).fill(-1);
        const undoStack = [];
        const find = x => {
            while (uf[x] >= 0) x = uf[x];
            return x;
        };
        const unite = (a, b) => {
            a = find(a);
            b = find(b);
            if (a === b) {
                undoStack.push(null);
                return;
            }
            if (uf[a] > uf[b]) [a, b] = [b, a];
            const pa = uf[a];
            const pb = uf[b];
            uf[a] = b;
            uf[b] += pa;
            undoStack.push({ a, b, pa, pb });
        };
        const undo = k => {
            while (undoStack.length > k) {
                const op = undoStack.pop();
                if (!op) continue;
                const { a, b, pa, pb } = op;
                uf[a] = pa;
                uf[b] = pb;
            }
        };

        const left = new Set();       // 出た頂点
        const onPath = new Map();     // いまの道の頂点でつないでいる辺 → 本数
        const results = [];

        function views() {
            const treeNodes = [];
            for (let id = 0; id < totalNodes; id++) {
                let state = left.has(id) ? 'done' : activeNodes.includes(id) ? 'active' : '';
                if (id === curNode) state += ' cur';
                treeNodes.push({
                    parent: parentTree[id],
                    label: seg[id].map(e => `${e.u}-${e.v}`).join(' ') || '·',
                    sub: sub[id],
                    state: state.trim(),
                });
            }
            const graphNodes = Array.from({ length: n }, (_, i) => {
                const r = find(i);
                const sz = -uf[r];
                const state = sz >= 2 ? 'done' : '';
                const group = sz >= 2 ? r % 8 : 0;
                return { label: '' + i, sub: '', state, group };
            });
            const graphEdges = uniqueEdges.map(e => ({
                u: e.u,
                v: e.v,
                state: onPath.get(`${e.u}-${e.v}`) ? 'use' : '',
            }));
            const answerItems = answers.map(a => ({ v: a, state: 'done' }));
            return [
                { type: 'tree', name: '時間のセグメント木', nodes: treeNodes },
                { type: 'graph', name: 'いまのグラフ', directed: false, nodes: graphNodes, edges: graphEdges },
                { type: 'list', name: '答え', items: answerItems },
            ];
        }

        step(
            ['build'],
            `各辺を、ある時刻の区間をちょうど覆う頂点に載せる: ${edgeInfoList
                .map(info => `${info.u}-${info.v} は ${info.l}〜${info.r - 1}`)
                .join('、')}。`,
            views()
        );

        const dfs = node => {
            if (!hasConn[node]) return;
            curNode = node;
            activeNodes.push(node);
            const before = undoStack.length;
            seg[node].forEach(e => {
                unite(e.u, e.v);
                const key = `${e.u}-${e.v}`;
                onPath.set(key, (onPath.get(key) || 0) + 1);
            });
            if (seg[node].length) {
                step(['enter'], `区間 ${larr[node]}〜${rarr[node] - 1} に入る。${seg[node].map(e => `${e.u}-${e.v}`).join(', ')} をつなぐ。`, views());
            }
            if (node >= size - 1) {
                const t = larr[node];
                const q = queries[t];
                if (q.kind === 'conn') {
                    const [u, v] = q.args;
                    const res = find(u) === find(v) ? 'Yes' : 'No';
                    results.push(res);
                    answers.push(`t=${t}: ${res}`);
                    curNode = node;
                    step(['query'], `時刻 ${t}: conn ${u} ${v} は${res === 'Yes' ? 'つながっている' : 'つながっていない'}。`, views());
                }
            } else {
                dfs(node * 2 + 1);
                dfs(node * 2 + 2);
            }
            undo(before);
            seg[node].forEach(e => {
                const key = `${e.u}-${e.v}`;
                onPath.set(key, onPath.get(key) - 1);
            });
            activeNodes.pop();
            left.add(node);
            curNode = node;
            if (seg[node].length) {
                step(['undo'], `区間 ${larr[node]}〜${rarr[node] - 1} から出る。つないだ ${seg[node].length} 本を取り消す。`, views());
            }
        };
        dfs(0);
        curNode = -1;
        step(['end'], `全部の質問に答えた。`, views());
        return results;
    },
});
