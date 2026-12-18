/**
 * 二部グラフの最大マッチング (増加路)
 *
 * 参考: docs/visualizer/scc/algo.js
 *
 *   入力: first line "L R M", then M lines "a b"
 *   L,R: 1〜7, M: 0〜20, a: 0〜L-1, b: 0〜R-1
 *
 *   解析、実行、ステップを可視化する。
 */

Viz.define({
    inputHelp: '1 行目に「左の頂点数 右の頂点数 辺数」、続けて辺「左 右」を 1 行ずつ (どちらも 0 から数える、7 個ずつまで)。',

    presets: [
        {
            name: '基本の例',
            text:
                '4 4 7\n' +
                '0 0\n' +
                '0 1\n' +
                '1 0\n' +
                '1 2\n' +
                '2 1\n' +
                '2 2\n' +
                '3 2',
            pos: [
                [200, 127], [200, 189], [200, 251], [200, 313],
                [520, 127], [520, 189], [520, 251], [520, 313],
            ],
        },
        {
            name: '全部組み替える',
            text:
                '4 4 7\n' +
                '0 0\n' +
                '0 1\n' +
                '1 0\n' +
                '1 2\n' +
                '2 2\n' +
                '2 3\n' +
                '3 0',
            pos: [
                [200, 127], [200, 189], [200, 251], [200, 313],
                [520, 127], [520, 189], [520, 251], [520, 313],
            ],
        },
        {
            name: '組めない頂点がある',
            text:
                '4 3 5\n' +
                '0 0\n' +
                '1 0\n' +
                '2 0\n' +
                '2 1\n' +
                '3 2',
            pos: [
                [200, 127], [200, 189], [200, 251], [200, 313],
                [520, 158], [520, 220], [520, 282],
            ],
        },
    ],

    random() {
        const L = Viz.rand(4, 5);
        const R = Viz.rand(4, 5);
        const maxEdges = L * R;
        const M = Viz.rand(5, Math.min(8, maxEdges));
        const set = new Set();
        while (set.size < M) {
            const a = Viz.rand(0, L - 1);
            const b = Viz.rand(0, R - 1);
            set.add(`${a},${b}`);
        }
        const lines = [];
        lines.push(`${L} ${R} ${M}`);
        for (const s of set) {
            const [a, b] = s.split(',').map(Number);
            lines.push(`${a} ${b}`);
        }
        return lines.join('\n');
    },

    parse(text) {
        const lines = text.trim().split(/\n/).filter((l) => l.trim().length > 0);
        if (lines.length === 0)
            throw Viz.fail('1 行目は「左の頂点数 右の頂点数 辺数」を整数 3 つで書いてください');

        const header = lines[0].trim().split(/\s+/);
        if (header.length !== 3)
            throw Viz.fail('1 行目は「左の頂点数 右の頂点数 辺数」を整数 3 つで書いてください');
        const L = Number(header[0]), R = Number(header[1]), m = Number(header[2]);
        if (!Number.isInteger(L) || !Number.isInteger(R) || !Number.isInteger(m))
            throw Viz.fail('1 行目は「左の頂点数 右の頂点数 辺数」を整数 3 つで書いてください');

        if (L < 1 || L > 7 || R < 1 || R > 7)
            throw Viz.fail('頂点数は左右とも 1〜7 にしてください');
        if (m < 0 || m > 20)
            throw Viz.fail('辺数は 0〜20 にしてください');

        const edges = [];
        const seen = new Set();

        for (let i = 0; i < m; i++) {
            const lineNum = i + 2;
            if (lines.length <= i + 1)
                throw Viz.fail(`${lineNum} 行目は「左 右」を整数 2 つで書いてください`);
            const parts = lines[i + 1].trim().split(/\s+/);
            if (parts.length !== 2)
                throw Viz.fail(`${lineNum} 行目は「左 右」を整数 2 つで書いてください`);
            const a = Number(parts[0]), b = Number(parts[1]);
            if (!Number.isInteger(a) || !Number.isInteger(b))
                throw Viz.fail(`${lineNum} 行目は「左 右」を整数 2 つで書いてください`);
            if (a < 0 || a >= L || b < 0 || b >= R)
                throw Viz.fail(`${lineNum} 行目: 頂点の番号が範囲の外です`);
            const key = `${a},${b}`;
            if (!seen.has(key)) {
                seen.add(key);
                edges.push({ a, b });
            }
        }

        if (edges.length !== m)
            throw Viz.fail(`辺が ${edges.length} 本あります (1 行目の辺数は ${m})`);

        return { L, R, edges };
    },

    run({ L, R, edges }, step) {
        const adj = Array.from({ length: L }, () => []);
        edges.forEach((e, idx) => adj[e.a].push(idx));

        const leftMate = Array(L).fill(-1);
        const rightMate = Array(R).fill(-1);
        let nowEdge = -1;
        let cur = -1;
        let visitedRight = Array(R).fill(false);
        let visitedOrder = [];

        function views() {
            const nodes = [];
            const graphEdges = edges.map((e, i) => {
                const stateParts = [];
                if (leftMate[e.a] === e.b) stateParts.push('done');
                if (i === nowEdge) stateParts.push('now');
                return {
                    u: e.a,
                    v: L + e.b,
                    state: stateParts.join(' ') || '',
                    group: 0,
                };
            });

            // positions
            const pos = [];
            for (let i = 0; i < L; i++) {
                const x = 200;
                const y = 220 + (i - (L - 1) / 2) * 62;
                pos.push([x, y]);
            }
            for (let i = 0; i < R; i++) {
                const x = 520;
                const y = 220 + (i - (R - 1) / 2) * 62;
                pos.push([x, y]);
            }

            for (let i = 0; i < L; i++) {
                const stateParts = [];
                if (leftMate[i] !== -1) stateParts.push('done');
                if (i === cur) stateParts.push('cur');
                nodes.push({
                    label: `${i}`,
                    sub: '',
                    state: stateParts.join(' ') || '',
                    group: 0,
                    pos: pos[i],
                });
            }
            for (let i = 0; i < R; i++) {
                const stateParts = [];
                if (rightMate[i] !== -1) stateParts.push('done');
                nodes.push({
                    label: String.fromCharCode(65 + i),
                    sub: '',
                    state: stateParts.join(' ') || '',
                    group: 0,
                    pos: pos[L + i],
                });
            }

            const table = {
                type: 'table',
                name: '左の相手',
                head: [...Array(L).keys()],
                rows: [
                    {
                        name: '相手',
                        cells: leftMate.map((b) => (b !== -1 ? String.fromCharCode(65 + b) : null)),
                    },
                ],
            };

            const visitedList = {
                type: 'list',
                name: '調べた右の頂点',
                items: visitedOrder.map((b) => String.fromCharCode(65 + b)),
                vertical: false,
            };

            const matchCount = leftMate.reduce((c, v) => c + (v !== -1 ? 1 : 0), 0);
            const matchList = {
                type: 'list',
                name: '組の数',
                items: [matchCount],
                vertical: false,
            };

            return [
                { type: 'graph', name: 'グラフ', directed: false, nodes, edges: graphEdges },
                table,
                visitedList,
                matchList,
            ];
        }

        step([], `左 ${L} 個、右 ${R} 個、辺 ${edges.length} 本。`, views());

        function dfs(v) {
            cur = v;
            for (const eIdx of adj[v]) {
                const e = edges[eIdx];
                const u = e.b;
                nowEdge = eIdx;
                if (!visitedRight[u]) {
                    visitedRight[u] = true;
                    visitedOrder.push(u);
                    if (rightMate[u] === -1) {
                        const uLabel = String.fromCharCode(65 + u);
                        step(['try', 'free'], `辺 ${v} - ${uLabel}: ${uLabel} は空いているので、${v} と ${uLabel} を組にする。`, views());
                        leftMate[v] = u;
                        rightMate[u] = v;
                        nowEdge = -1;
                        return true;
                    } else {
                        const w = rightMate[u];
                        const uLabel = String.fromCharCode(65 + u);
                        const wLabel = w;
                        step(['try', 'move'], `辺 ${v} - ${uLabel}: ${uLabel} は ${wLabel} と組になっている。${wLabel} を別の頂点へ移せるか調べる。`, views());
                        if (dfs(w)) {
                            leftMate[v] = u;
                            rightMate[u] = v;
                            step(['swap'], `${wLabel} が移ったので、${v} と ${uLabel} を組にする。`, views());
                            nowEdge = -1;
                            return true;
                        }
                    }
                }
            }
            step(['fail'], `${v} の相手は見つからなかった。`, views());
            nowEdge = -1;
            return false;
        }

        for (let s = 0; s < L; s++) {
            visitedRight.fill(false);
            visitedOrder = [];
            step(['each'], `左の ${s} から、増加路を探す。`, views());
            dfs(s);
        }

        const matchCount = leftMate.reduce((c, v) => c + (v !== -1 ? 1 : 0), 0);
        step(['end'], `最大マッチングの大きさは ${matchCount}。`, views());
        return matchCount;
    },
});
