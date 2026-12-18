/*
 *  count-spanning-trees アルゴリズムビジュアライザ
 *
 *  ラプラシアン行列を生成し、掃き出し法で行列式を計算する。
 */

// 約分した分数 [分子, 分母] (分母は正)
function frac(p, q) {
    let a = Math.abs(p), b = Math.abs(q);
    while (b) [a, b] = [b, a % b];
    return q < 0 ? [-p / a + 0, -q / a] : [p / a, q / a];
}

const show = ([p, q]) => q === 1 ? `${p}` : `${p}/${q}`;

Viz.define({
    /* 入力形式の説明 */
    inputHelp: '1 行目に「頂点数 辺数」、続けて無向辺「u v」を 1 行ずつ (0-indexed、頂点は 2〜6 個、辺は 10 本まで、多重辺も可)。',

    /* いくつかの例 */
    presets: [
        {
            name: '基本の例',
            text: '4 5\n0 1\n1 2\n2 3\n3 0\n0 2',
            pos: [[180, 100], [180, 330], [480, 330], [480, 100]],
        },
        {
            name: '全部つながる',
            text: '4 6\n0 1\n0 2\n0 3\n1 2\n1 3\n2 3',
            pos: [[360, 70], [180, 360], [540, 360], [360, 250]],
        },
        {
            name: '多重辺',
            text: '3 4\n0 1\n0 1\n1 2\n2 0',
        },
        {
            name: 'つながっていない',
            text: '4 3\n0 1\n1 2\n2 0',
        },
    ],
    random() {
        return Viz.randomGraph({ n: 5, m: 7, connected: true, simple: true });
    },
    parse(text) {
        const g = Viz.parseGraph(text, { maxN: 6, maxM: 10 });
        if (g.n < 2) Viz.fail('頂点は 2 個以上にしてください');
        return g;
    },
    run({ n, edges }, step) {
        // L は分数 [分子, 分母] の行列
        const L = Array.from({ length: n }, () => Array.from({ length: n }, () => [0, 1]));
        const N = n - 1;
        let now = -1, changed = [], pivot = -1, dropped = false, finished = false, diag = [];
        const views = () => [
            {
                type: 'graph', name: 'グラフ', directed: false,
                nodes: Array.from({ length: n }, (_, v) => ({ state: now >= 0 && (edges[now].u === v || edges[now].v === v) ? 'cur' : '' })),
                edges: edges.map((e, i) => ({ u: e.u, v: e.v, state: i === now ? 'now' : '' })),
            },
            {
                type: 'table', name: 'ラプラシアン行列', head: Array.from({ length: n }, (_, j) => j),
                rows: L.map((row, i) => ({
                    name: `${i}`,
                    cells: row.map((x, j) => ({
                        v: show(x),
                        state: dropped && (i === N || j === N) ? 'off'
                            : i === j && (finished || i < pivot) ? 'done'
                            : i === j && i === pivot ? 'cur'
                            : changed.some(c => c[0] === i && c[1] === j) ? 'active' : '',
                    })),
                })),
            },
            { type: 'list', name: '対角の積', items: diag },
        ];
        step([], `${n} 頂点の行列を 0 で始める。`, views());

        edges.forEach(({ u, v }, i) => {
            L[u][u][0]++;
            L[v][v][0]++;
            L[u][v][0]--;
            L[v][u][0]--;
            now = i;
            changed = [[u, u], [v, v], [u, v], [v, u]];
            step(['edge'], `辺 ${u}-${v}: ${u} と ${v} の次数を 1 増やし、${u} 行 ${v} 列と ${v} 行 ${u} 列から 1 を引く。`, views());
        });
        now = -1;
        changed = [];
        dropped = true;
        step(['drop'], `最後の行と列 (頂点 ${N}) を除く。`, views());

        for (let k = 0; k < N; k++) {
            pivot = k;
            changed = [];
            if (!L[k][k][0]) {
                step(['pivot', 'sweep'], `対角 ${k} が 0 なので、行列式は 0。`, views());
                step(['det'], '行列式は 0。グラフがつながっていないので、全域木はない。', views());
                return 0;
            }
            for (let i = k + 1; i < N; i++) {
                if (!L[i][k][0]) continue;
                const f = frac(L[i][k][0] * L[k][k][1], L[i][k][1] * L[k][k][0]);
                for (let j = k; j < N; j++) {
                    const x = L[i][j], y = L[k][j], z = frac(x[0] * f[1] * y[1] - x[1] * f[0] * y[0], x[1] * f[1] * y[1]);
                    if (z[0] !== x[0] || z[1] !== x[1]) changed.push([i, j]);
                    L[i][j] = z;
                }
            }
            step(['pivot', 'sweep'], `対角 ${k} は ${show(L[k][k])}。${changed.length ? `下の行の ${k} 列目を 0 にする。` : '下に消す値はない。'}`, views());
        }

        finished = true;
        changed = [];
        diag = Array.from({ length: N }, (_, k) => show(L[k][k]));
        const count = L.slice(0, N).reduce((p, row, k) => frac(p[0] * row[k][0], p[1] * row[k][1]), [1, 1])[0];
        step(['det'], `対角の積は ${diag.join(' × ')} = ${count}。全域木は ${count} 個。`, views());
        return count;
    },
});
