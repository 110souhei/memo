Viz.define({
    inputHelp: '1 行目に頂点 1, 2, ... の親を並べる (根は 0、親は自分より小さい番号、12 頂点まで)。2 行目から「la v k」(v の k 個上の祖先) を 1 行ずつ。',

    presets: [
        {
            name: '基本の例',
            text: '0 0 1 1 3 3 5 6 2 7\nla 10 4\nla 8 3\nla 9 1\nla 4 0',
        },
        {
            name: '一本道',
            text: '0 1 2 3 4 5 6 7\nla 8 5\nla 8 8\nla 5 7',
        },
        {
            name: 'ほうき',
            text: '0 1 2 3 3 3 3\nla 7 3\nla 6 4',
        },
    ],

    random() {
        const N = 11;
        const parents = Array.from({ length: N - 1 }, (_, i) => Viz.rand(Math.max(0, i - 3), i));
        let text = parents.join(' ') + '\n';
        const q = 3;
        for (let i = 0; i < q; i++) {
            const v = Viz.rand(0, N - 1);
            const k = Viz.rand(0, 11);
            text += `la ${v} ${k}\n`;
        }
        return text.trim();
    },

    parse(text) {
        const lines = text.split(/\n/).map((l) => l.trim()).filter((l) => l !== '');
        if (lines.length === 0) Viz.fail('入力がありません');
        const parents = lines[0].split(/\s+/).map(Number);
        const N = parents.length + 1;
        const parent = [-1, ...parents];
        for (let i = 1; i < N; i++) {
            const p = parent[i];
            if (!Number.isInteger(p)) Viz.fail('親の番号は整数で書いてください');
            if (p >= i) Viz.fail(`頂点 ${i} の親は ${i - 1} 以下にしてください`);
            if (p < 0) Viz.fail(`頂点 ${i} の親は 0 以上にしてください`);
        }
        const queries = [];
        for (let i = 1; i < lines.length; i++) {
            const line = lines[i];
            const parts = line.split(/\s+/);
            if (parts.length !== 3 || parts[0] !== 'la') Viz.fail('検索語は「la v k」です');
            const v = Number(parts[1]);
            const k = Number(parts[2]);
            if (v < 0 || v >= N) Viz.fail(`1 ≦ v < ${N} のとおりにしてください`);
            if (k < 0 || k > 11) Viz.fail('k は 0〜11 にしてください');
            queries.push({ kind: 'la', args: [v, k] });
        }
        return { parent, queries };
    },

    run({ parent, queries }, step) {
        const N = parent.length;
        // depth
        const depth = Array(N).fill(0);
        for (let i = 1; i < N; i++) depth[i] = depth[parent[i]] + 1;
        // children
        const children = Array.from({ length: N }, () => []);
        for (let i = 1; i < N; i++) children[parent[i]].push(i);
        // compute longChild
        const longChild = Array(N).fill(-1);
        for (let v = 0; v < N; v++) {
            let best = -1, bestDepth = -1;
            for (const c of children[v]) {
                if (depth[c] > bestDepth || (depth[c] === bestDepth && c < best)) {
                    bestDepth = depth[c];
                    best = c;
                }
            }
            longChild[v] = best;
        }
        // decompose into paths
        const pathIdx = Array(N).fill(-1);
        const posInPath = Array(N).fill(-1);
        const paths = [];
        for (let v = 0; v < N; v++) {
            if (v === 0 || longChild[parent[v]] !== v) {
                const path = [];
                let cur = v;
                while (cur !== -1) {
                    pathIdx[cur] = paths.length;
                    posInPath[cur] = path.length;
                    path.push(cur);
                    cur = longChild[cur];
                }
                paths.push(path);
            }
        }
        // ladder
        const ladder = [];
        const ladderOff = [];
        let showLadder = false;
        const ladderIndex = Array(N);
        for (let pi = 0; pi < paths.length; pi++) {
            const top = paths[pi][0];
            const anc = [];
            let cur = parent[top];
            const L = paths[pi].length;
            while (cur !== -1 && anc.length < L) {
                anc.push(cur);
                cur = parent[cur];
            }
            anc.reverse();
            const arr = anc.concat(paths[pi]);
            ladder.push(arr);
            ladderOff.push(anc.length);
            for (let i = anc.length; i < arr.length; i++) ladderIndex[arr[i]] = { pi, i };
        }
        // doubling up
        const J = Math.floor(Math.log2(N)) + 1;
        const up = Array.from({ length: J }, () => Array(N).fill(-1));
        for (let v = 0; v < N; v++) up[0][v] = parent[v];
        for (let j = 1; j < J; j++) {
            for (let v = 0; v < N; v++) {
                const mid = up[j - 1][v];
                up[j][v] = mid === -1 ? -1 : up[j - 1][mid];
            }
        }

        // helper: views
        let cur = -1, u = -1, ansNode = -1;
        let ladderRangeSet = new Set();
        const answers = [];
        function views() {
            const nodes = Array.from({ length: N }, (_, v) => {
                let state = '';
                if (v === cur) state += ' cur';
                if (v === u || v === ansNode) state = 'active' + state;
                else if (ladderRangeSet.has(v)) state += ' range';
                else state += ' done';
                return {
                    parent: parent[v],
                    label: v.toString(),
                    state: state.trim(),
                    group: pathIdx[v] % 8,
                };
            });
            const tableRows = !showLadder ? [] : ladder.map((arr, pi) => ({
                name: `道 ${pi}`,
                cells: arr.map((x, i) => {
                    if (ladderRangeSet.size && pi === ladderIndex[u].pi) return { v: x, state: x === ansNode ? 'active' : 'range' };
                    return i >= ladderOff[pi] ? { v: x, state: 'done', group: pi % 8 } : { v: x };
                }),
            }));
            return [
                {
                    type: 'tree',
                    name: '木',
                    nodes,
                },
                {
                    type: 'table',
                    name: 'はしご',
                    rows: tableRows,
                },
                {
                    type: 'list',
                    name: '答え',
                    items: answers,
                },
            ];
        }

        // decompose step
        step(['decompose'], `長い道に分ける: ${paths.map(p => p.join('-')).join('、')}。`, views());

        // ladder step
        showLadder = true;
        step(['ladder'], '各道の上端から、道の長さだけ上の祖先まで伸ばしてはしごにする。', views());

        // doubling step
        step(['doubling'], `2^j 個上の祖先の表を作る (j = 0〜${J - 1})。`, views());

        // queries
        for (const { kind, args } of queries) {
            const [v, k] = args;
            cur = v;
            u = -1;
            ansNode = -1;
            ladderRangeSet.clear();

            if (k === 0) {
                ansNode = v;
                answers.push(v);
                step(['query'], `la ${v} 0: ${v} 自身。`, views());
            } else if (k > depth[v]) {
                answers.push(-1);
                step(['query'], `la ${v} ${k}: ${v} の深さは ${depth[v]} なので、${k} 個上の祖先はない。`, views());
            } else {
                const i = Math.floor(Math.log2(k));
                const jump = 1 << i;
                u = up[i][v];
                const idxU = ladderIndex[u].i;
                const idxAns = idxU - (k - jump);
                step(['query', 'jump'], `la ${v} ${k}: 2^${i} = ${jump} ≤ ${k} なので、まず ${jump} 個上の ${u} に飛ぶ。`, views());
                const p = ladderIndex[u].pi;
                ansNode = ladder[p][idxAns];
                for (let ii = idxAns; ii <= idxU; ii++) ladderRangeSet.add(ladder[p][ii]);
                answers.push(ansNode);
                step(['climb'], `${u} の道のはしごで、残り ${k - jump} 個上ると ${ansNode}。`, views());
            }
        }
        cur = u = ansNode = -1;
        ladderRangeSet.clear();

        step([], '全部の質問に答えた。', views());
        return answers;
    },
});
