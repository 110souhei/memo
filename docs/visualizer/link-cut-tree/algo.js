Viz.define({
    inputHelp: '1 行目に頂点の値 (2〜9 個、0〜9)、続けて「link u v」「cut u v」「sum u v」を 1 行ずつ (14 行まで)。',
    presets: [
        { name: '基本の例', text: '3 1 4 1 5 9 2\nlink 0 1\nlink 1 2\nlink 1 3\nlink 3 4\nlink 3 5\nlink 5 6\nsum 2 6\ncut 1 3\nlink 2 4\nsum 0 6' },
        { name: '一本道', text: '1 2 3 4 5\nlink 0 1\nlink 1 2\nlink 2 3\nlink 3 4\nsum 0 4\nsum 1 3\ncut 2 3\nsum 3 4' },
        { name: '星形', text: '5 1 2 3 4\nlink 0 1\nlink 0 2\nlink 0 3\nlink 0 4\nsum 1 4\nsum 2 3' },
    ],
    random() {
        const n = 7, ops = [];
        let edges = [];
        // つながっているかは、辺をくり返したどって調べる
        const linked = (u, v) => {
            const seen = new Set([u]);
            for (const x of seen) for (const [p, q] of edges) {
                if (p === x) seen.add(q);
                if (q === x) seen.add(p);
            }
            return seen.has(v);
        };
        const pairs = same => {
            const list = [];
            for (let u = 0; u < n; u++) for (let v = 0; v < n; v++) if (u !== v && linked(u, v) === same) list.push([u, v]);
            return list[Viz.rand(0, list.length - 1)];
        };
        for (let i = 0; i < 12; i++) {
            const type = Viz.rand(0, 9);
            if (edges.length < 2 || (edges.length < n - 1 && (i < 3 || type < 6))) {
                const e = pairs(false);
                edges.push(e);
                ops.push(`link ${e.join(' ')}`);
            } else if (type % 2) {
                const e = edges[Viz.rand(0, edges.length - 1)];
                edges = edges.filter(x => x !== e);
                ops.push(`cut ${e.join(' ')}`);
            } else {
                ops.push(`sum ${pairs(true).join(' ')}`);
            }
        }
        ops.push(`sum ${pairs(true).join(' ')}`);
        return [Viz.randomArray(n, 1, 9), ...ops].join('\n');
    },
    parse(text) {
        const input = Viz.parseQueries(text, { forms: ['link u v', 'cut u v', 'sum u v'], array: { min: 2, max: 9, lo: 0, hi: 9 }, maxQ: 14 });
        const n = input.a.length, adj = input.a.map(() => new Set());
        for (const { kind, args: [u, v] } of input.queries) {
            if (u < 0 || v < 0 || u >= n || v >= n || u === v) Viz.fail(`頂点は 0〜${n - 1} の違う 2 つにしてください`);
            const seen = new Set([u]);
            for (const x of seen) for (const y of adj[x]) seen.add(y);
            if (kind === 'link') {
                if (seen.has(v)) Viz.fail(`link: ${u} と ${v} はもうつながっています`);
                adj[u].add(v);
                adj[v].add(u);
            } else if (kind === 'cut') {
                if (!adj[u].has(v)) Viz.fail(`cut: ${u} と ${v} の間に辺がありません`);
                adj[u].delete(v);
                adj[v].delete(u);
            } else if (!seen.has(v)) {
                Viz.fail(`sum: ${u} と ${v} はつながっていません`);
            }
        }
        return input;
    },
    run({ a, queries }, step) {
        const n = a.length, ids = a.map((_, v) => v);
        const L = Array(n).fill(-1), R = Array(n).fill(-1), P = Array(n).fill(-1), rev = Array(n).fill(false), total = [...a];
        const isRoot = x => P[x] < 0 || (L[P[x]] !== x && R[P[x]] !== x);
        const push = x => {
            if (!rev[x]) return;
            [L[x], R[x]] = [R[x], L[x]];
            for (const y of [L[x], R[x]]) if (y >= 0) rev[y] = !rev[y];
            rev[x] = false;
        };
        const pull = x => { total[x] = a[x] + (L[x] < 0 ? 0 : total[L[x]]) + (R[x] < 0 ? 0 : total[R[x]]); };
        const rotate = x => {
            const p = P[x], g = P[p];
            if (!isRoot(p)) (L[g] === p ? L : R)[g] = x;
            const [A, B] = L[p] === x ? [L, R] : [R, L];
            A[p] = B[x];
            if (B[x] >= 0) P[B[x]] = p;
            B[x] = p;
            P[p] = x;
            P[x] = g;
            pull(p);
            pull(x);
        };
        const splay = x => {
            const up = [x];
            while (!isRoot(up[up.length - 1])) up.push(P[up[up.length - 1]]);
            up.reverse().forEach(push);
            while (!isRoot(x)) {
                const p = P[x];
                if (!isRoot(p)) rotate((L[p] === x) === (L[P[p]] === p) ? p : x);
                rotate(x);
            }
        };
        const expose = v => {
            for (let x = v, last = -1; x >= 0; last = x, x = P[x]) {
                splay(x);
                R[x] = last;
                pull(x);
            }
            splay(v);
        };

        // 表示用: 本当の森と、その根
        const adj = a.map(() => new Set()), top = new Set(ids);
        const parents = () => {
            const parent = Array(n).fill(-1);
            const go = (v, p) => { parent[v] = p; for (const w of adj[v]) if (w !== p) go(w, v); };
            for (const r of top) go(r, -1);
            return parent;
        };
        const evert = v => {
            expose(v);
            rev[v] = !rev[v];
            push(v);
            const seen = new Set([v]);
            for (const x of seen) for (const y of adj[x]) seen.add(y);
            for (const x of seen) top.delete(x);
            top.add(v);
        };
        // splay 木の中間順 (反転の印を考えに入れ、データは変えない)
        const inorder = r => {
            const out = [];
            const go = (x, p, side, f) => {
                if (x < 0) return;
                const g = f !== rev[x];
                go(g ? R[x] : L[x], x, '左', g);
                out.push({ x, p, side });
                go(g ? L[x] : R[x], x, '右', g);
            };
            go(r, -1, undefined, false);
            return out;
        };
        const vertices = v => inorder(v).map(o => o.x);

        const answers = [];
        let pair = [], path = [], mark = 'active';
        const views = () => {
            const trees = ids.filter(isRoot).map(inorder).sort((p, q) => Math.min(...p.map(o => o.x)) - Math.min(...q.map(o => o.x)));
            const order = trees.flat(), at = order.map(o => o.x), tree = Array(n);
            trees.forEach((list, i) => list.forEach(o => { tree[o.x] = i; }));
            const parent = parents();
            const state = v => [path.includes(v) ? mark : '', pair.includes(v) ? 'cur' : ''].join(' ').trim();
            return [
                {
                    type: 'tree', name: '森',
                    nodes: ids.map(v => ({ parent: parent[v], label: `${v}`, sub: `${a[v]}`, state: state(v), edgeState: parent[v] >= 0 && tree[v] === tree[parent[v]] ? 'use' : '' })),
                },
                {
                    type: 'tree', name: 'splay 木',
                    nodes: order.map(({ x, p, side }) => ({ parent: p < 0 ? -1 : at.indexOf(p), label: `${x}`, sub: `${total[x]}`, state: state(x), edgeLabel: side, edgeState: p < 0 ? '' : 'use' })),
                    links: ids.filter(x => isRoot(x) && P[x] >= 0).map(x => ({ u: at.indexOf(x), v: at.indexOf(P[x]), state: 'alt' })),
                },
                { type: 'list', name: '答え', items: [...answers] },
            ];
        };

        step([], `${n} 個の頂点がばらばらにある。`, views());
        for (const { kind, args: [u, v] } of queries) {
            pair = [u, v];
            mark = 'active';
            evert(u);
            path = vertices(u);
            step([kind, 'evert'], `${kind} ${u} ${v}: evert(${u}) で ${u} を木の根にする。`, views());
            if (kind === 'link') {
                P[u] = v;
                adj[u].add(v);
                adj[v].add(u);
                top.delete(u);
                path = [];
                step(['link'], `${u} の道の親を ${v} にする。細い辺 ${u}-${v} ができた。`, views());
                continue;
            }
            expose(v);
            path = vertices(v);
            step([kind, 'expose'], `expose(${v}): ${u} から ${v} までの道は ${path.join(' → ')}。`, views());
            if (kind === 'cut') {
                push(v);
                P[u] = -1;
                L[v] = -1;
                pull(v);
                adj[u].delete(v);
                adj[v].delete(u);
                top.add(v);
                path = [];
                step(['cut'], `${v} の splay 木から ${u} を切り離す。辺 ${u}-${v} がなくなった。`, views());
            } else {
                answers.push(total[v]);
                mark = 'done';
                step(['sum'], `splay 木の根 ${v} の和を見て、答えは ${total[v]}。`, views());
            }
        }
        pair = [];
        path = [];
        step([], '全部の操作が終わった。', views());
        return answers;
    },
});
