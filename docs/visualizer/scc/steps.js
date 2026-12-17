// 非再帰の Tarjan 法 (Graph/scc.hpp の build() と同じ手順) を 1 ステップずつ記録する

function parseGraph(text) {
    const lines = text.split(/\r?\n/);
    const clean = lines.map((l, i) => ({ l, n: i + 1 })).filter(o => o.l.trim() !== '');
    if (!clean[0]) throw new Error('1 行目は「頂点数 辺数」を整数 2 つで書いてください');
    const first = clean[0].l.trim().split(/\s+/).map(Number);
    if (first.length !== 2 || !Number.isInteger(first[0]) || !Number.isInteger(first[1]))
        throw new Error('1 行目は「頂点数 辺数」を整数 2 つで書いてください');
    let [n, m] = first;
    if (n < 1 || n > 20) throw new Error('頂点数は 1〜20 にしてください');
    if (m < 0 || m > 60) throw new Error('辺数は 0〜60 にしてください');

    const edgeLines = clean.slice(1);
    if (edgeLines.length !== m)
        throw new Error(`辺が ${edgeLines.length} 本あります (1 行目の辺数は ${m})`);
    const edges = [];
    for (let i = 0; i < m; i++) {
        const { l, n: lineNo } = edgeLines[i];
        const parts = l.trim().split(/\s+/).map(Number);
        if (parts.length !== 2 || !Number.isInteger(parts[0]) || !Number.isInteger(parts[1]))
            throw new Error(`${lineNo} 行目は「u v」を整数 2 つで書いてください`);
        const [u, v] = parts;
        if (u < 0 || u >= n || v < 0 || v >= n)
            throw new Error(`${lineNo} 行目: 頂点は 0〜${n - 1} で指定してください`);
        edges.push([u, v]);
    }
    return { n, edges };
}

function buildSteps(n, edges) {
    // 辺の番号つきの隣接リスト
    const adj = Array.from({ length: n }, () => []);
    edges.forEach(([u, v], idx) => adj[u].push({ to: v, idx }));

    const edgeState = Array(edges.length).fill('none');
    const groups = []; // 見つかった成分
    const ord = Array(n).fill(-1);
    const low = Array(n).fill(-1);
    const it = Array(n).fill(0);
    const st = [];
    const cs = [];
    const comp = Array(n).fill(-1);
    let now = 0, k = 0;
    const color = Array(n).fill(-1); // 確定した順の成分番号 (番号を逆にしたあとも変えない)
    const steps = [];

    const initMsg = '全頂点が未訪問。頂点 0 から順に、未訪問なら DFS を始める。';
    steps.push({
        kind: 'init',
        code: ['int now = 0, k = 0;'],
        msg: initMsg,
        cur: -1,
        edge: -1,
        ord: ord.slice(),
        low: low.slice(),
        comp: comp.slice(),
        color: color.slice(),
        st: st.slice(),
        cs: cs.slice(),
        edgeState: edgeState.slice(),
        groups: groups.map(a => a.slice()),
    });

    function snap(kind, cur, edge, code, msg) {
        steps.push({
            kind,
            code: code.slice(),
            msg,
            cur,
            edge,
            ord: ord.slice(),
            low: low.slice(),
            comp: comp.slice(),
            color: color.slice(),
            st: st.slice(),
            cs: cs.slice(),
            edgeState: edgeState.slice(),
            groups: groups.map(a => a.slice()),
        });
    }

    for (let s = 0; s < n; s++) {
        if (ord[s] !== -1) continue;
        // root
        ord[s] = low[s] = now++;
        st.push(s);
        cs.push(s);
        snap('root', s, -1,
            ['ord[s] = low[s] = now++;', 'st.push_back(s);', 'cs.push_back(s);'],
            `未訪問の頂点 ${s} から DFS を始める。ord = low = ${ord[s]} とし、st と cs に積む。`);

        while (cs.length > 0) {
            const v = cs[cs.length - 1];
            if (it[v] < adj[v].length) {
                const { to: to, idx: eidx } = adj[v][it[v]++];
                if (ord[to] === -1) {
                    // tree
                    ord[to] = low[to] = now++;
                    st.push(to);
                    cs.push(to);
                    edgeState[eidx] = 'tree';
                    snap('tree', to, eidx,
                        ['ord[to] = low[to] = now++;', 'st.push_back(to);', 'cs.push_back(to);'],
                        `辺 ${v} → ${to}: ${to} は未訪問なので進む。ord = low = ${ord[to]} とし、st と cs に積む。`);
                } else if (comp[to] === -1) {
                    // low
                    const oldLowV = low[v];
                    low[v] = Math.min(low[v], ord[to]);
                    edgeState[eidx] = 'low';
                    snap('low', v, eidx,
                        ['low[v] = min(low[v], ord[to]);'],
                        `辺 ${v} → ${to}: ${to} は st に残っている。low[${v}] = min(${oldLowV}, ord[${to}]) = min(${oldLowV}, ${ord[to]}) = ${low[v]}`);
                } else {
                    // skip
                    edgeState[eidx] = 'skip';
                    snap('skip', v, eidx,
                        ['}else if(comp[to] == -1){'],
                        `辺 ${v} → ${to}: ${to} の成分は確定済みなので、何もしない。`);
                }
                continue;
            }

            // leave
            const v2 = cs.pop();
            let leaveMsg = `頂点 ${v2} の辺を全部見たので cs から外す。`;
            let oldLowP = null;
            if (cs.length > 0) {
                const p = cs[cs.length - 1];
                oldLowP = low[p];
                low[p] = Math.min(low[p], low[v2]);
                leaveMsg += `親の low[${p}] = min(${oldLowP}, low[${v2}]) = min(${oldLowP}, ${low[v2]}) = ${low[p]}。`;
            }
            if (low[v2] !== ord[v2]) {
                leaveMsg += `low[${v2}] = ${low[v2]} < ord[${v2}] = ${ord[v2]} なので、${v2} は st に残る。`;
            }
            snap('leave', v2, -1,
                cs.length > 0 ? ['cs.pop_back();', 'if(!cs.empty()) low[cs.back()]'] : ['cs.pop_back();'],
                leaveMsg);

            // pop
            if (low[v2] === ord[v2]) {
                const popVertices = [];
                while (true) {
                    const u = st.pop();
                    comp[u] = color[u] = k;
                    popVertices.push(u);
                    if (u === v2) break;
                }
                popVertices.sort((a, b) => a - b);
                groups.push(popVertices);
                snap('pop', v2, -1,
                    ['if(low[v] == ord[v]){', 'comp[u] = k;'],
                    `low[${v2}] = ord[${v2}] = ${ord[v2]} なので、${v2} は成分の根。st を ${v2} まで取り出した {${popVertices.join(', ')}} が 1 つの成分になる。`);
                k++;
            }
        }
    }

    // finish
    for (let v = 0; v < n; v++) {
        comp[v] = k - 1 - comp[v];
    }
    groups.reverse();
    snap('finish', -1, -1,
        ['comp[v] = k - 1 - comp[v];', 'groups[comp[v]].push_back(v);'],
        `成分は行き先の側から確定するので、番号を逆にしてトポロジカル順にする。成分は ${k} 個。`);

    return steps;
}

if (typeof module !== 'undefined')
    module.exports = { parseGraph, buildSteps };
