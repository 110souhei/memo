Viz.define({
    inputHelp: '1 行目に「頂点数 辺数 s t」、続けて有向辺「u v 下限 上限」を 1 行ずつ (0-indexed、5 頂点、7 辺まで、上限は 4 以下)。',
    presets: [
        {
            name: '基本の例',
            text: '4 5 0 3\n0 1 1 4\n0 2 0 3\n1 2 2 3\n1 3 0 2\n2 3 1 4',
            pos: [[80,220],[240,110],[370,330],[640,220],[640,45],[80,395]],
        },
        {
            name: '流れがない',
            text: '3 2 0 2\n0 1 0 1\n1 2 2 3',
            pos: [[100,220],[340,220],[600,220],[480,50],[200,390]],
        },
        {
            name: '下限が邪魔',
            text: '4 5 0 3\n0 1 0 2\n1 2 2 2\n2 3 0 2\n0 2 0 1\n1 3 0 1',
            pos: [[80,220],[240,110],[370,330],[640,220],[640,45],[80,395]],
        },
    ],
    random() {
        const lines = ['4 6 0 3'];
        while (lines.length < 7) {
            const u = Viz.rand(0, 3), v = Viz.rand(0, 3), hi = Viz.rand(1, 4);
            if (u !== v) lines.push(`${u} ${v} ${Viz.rand(0, 1) ? Viz.rand(0, Math.min(hi, 2)) : 0} ${hi}`);
        }
        return lines.join('\n');
    },
    parse(text) {
        const lines = text.split('\n').map(l => l.trim()).filter(l => l).map(l => l.split(/\s+/).map(s => /^\d+$/.test(s) ? +s : NaN));
        const ok = l => l && l.length === 4 && l.every(x => x >= 0);
        const [n, m, s, t] = lines[0] || [];
        if (!ok(lines[0]) || n < 2 || n > 5 || m < 1 || m > 7) Viz.fail('1 行目に「N M s t」を書いてください (N は 2〜5、M は 1〜7)');
        if (s >= n || t >= n || s === t) Viz.fail(`s と t は 0〜${n - 1} の違う頂点にしてください`);
        const edges = lines.slice(1);
        if (edges.length !== m || !edges.every(ok)) Viz.fail(`辺は「u v 下限 上限」の形で ${m} 行書いてください`);
        if (edges.some(([u, v, lo, hi]) => u >= n || v >= n || u === v || lo > hi || hi > 4)) {
            Viz.fail(`頂点は 0〜${n - 1}、自己ループはなし、0 ≦ 下限 ≦ 上限 ≦ 4 にしてください`);
        }
        return { n, s, t, edges: edges.map(([u, v, lo, hi]) => ({ u, v, lo, hi })) };
    },
    run({ n, s, t, edges }, step) {
        const S = n, T = n + 1, M = edges.length, INF = 99;
        const name = v => v === S ? 'S' : v === T ? 'T' : `${v}`;
        const arcs = edges.map(({ u, v, lo, hi }) => ({ u, v, cap: hi - lo, y: 0 })), ex = Array(n).fill(0);
        let ready = 0, path = [], phase2 = false, changed = [], value = null;     // ready: 下限を流し終えた辺の本数
        const views = () => [
            {
                type: 'graph', name: 'グラフ', directed: true,
                nodes: Array.from({ length: n + 2 }, (_, v) => ({
                    label: v === s ? `s=${v}` : v === t ? `t=${v}` : name(v),
                    state: path.some(i => arcs[i].u === v || arcs[i].v === v) ? 'active' : '',
                })),
                edges: arcs.map((a, i) => {
                    const e = edges[i], now = path.includes(i) ? ' now' : '';
                    if (!e) return { u: a.u, v: a.v, label: `${a.y}/${a.cap === INF ? '∞' : a.cap}`, state: (phase2 ? 'skip' : 'alt') + now };
                    const range = `[${e.lo},${e.hi}]`, on = i < ready;
                    return { u: a.u, v: a.v, label: on ? `${e.lo + a.y} ${range}` : range, state: ((on && e.lo + a.y ? 'use' : '') + now).trim() };
                }),
            },
            {
                type: 'table', name: '頂点の過不足', head: ex.map((_, v) => v),
                rows: [{ name: '過不足', cells: ex.map((x, v) => ({ v: x, state: changed.includes(v) ? 'active' : '' })) }],
            },
            { type: 'list', name: '流量', items: value === null ? [] : [value] },
        ];
        const total = () => edges.reduce((sum, e, i) => sum + (e.lo + arcs[i].y) * ((e.u === s) - (e.v === s)), 0);

        // 辺 0〜limit-1 の残余グラフで from から to への道を 1 本見つけて流す。なければ null
        const augment = (from, to, limit) => {
            const prev = Array(n + 2).fill(null), queue = [from];
            for (const v of queue) {
                for (const back of [false, true]) for (let i = 0; i < limit; i++) {
                    const a = arcs[i], w = back ? a.u : a.v;
                    if ((back ? a.v : a.u) !== v || w === from || prev[w] || (back ? a.y : a.cap - a.y) <= 0) continue;
                    prev[w] = { i, v, back };
                    queue.push(w);
                }
            }
            if (!prev[to]) return null;
            const route = [];
            for (let v = to; v !== from; v = prev[v].v) route.unshift(prev[v]);
            const f = Math.min(...route.map(({ i, back }) => back ? arcs[i].y : arcs[i].cap - arcs[i].y));
            for (const { i, back } of route) arcs[i].y += back ? -f : f;
            path = route.map(r => r.i);
            return { f, text: [...route.map(r => r.v), to].map(name).join(' → ') };
        };

        step([], `s = ${s}、t = ${t}。どの辺にも下限と上限がある。`, views());
        edges.forEach(({ u, v, lo, hi }, i) => {
            ready = i + 1;
            ex[v] += lo;
            ex[u] -= lo;
            changed = lo ? [u, v] : [];
            step(['lower'], `辺 ${u} → ${v}: 必ず ${lo} 流れる。残りの容量は ${hi - lo}。${lo ? `${v} に ${lo} 余り、${u} に ${lo} 足りない。` : ''}`, views());
        });
        changed = [];
        ex.forEach((x, v) => {
            if (x) arcs.push(x > 0 ? { u: S, v, cap: x, y: 0 } : { u: v, v: T, cap: -x, y: 0 });
        });
        arcs.push({ u: t, v: s, cap: INF, y: 0 }, { u: s, v: t, cap: INF, y: 0 });
        step(['super'], `S から余りのある頂点へ、足りない頂点から T へ辺を張る。${s} と ${t} の間にも、両向きに容量 ∞ の辺を張る。`, views());

        for (let p; (p = augment(S, T, arcs.length));) step(['feas'], `道 ${p.text} に ${p.f} 流す。`, views());
        path = [];
        if (arcs.some(a => a.u === S && a.y < a.cap)) {
            step(['judge'], 'S から出る辺にすき間が残った。条件を満たす流れはない。', views());
            return 'なし';
        }
        value = total();
        step(['judge'], `S から出る辺が全部いっぱいになった。条件を満たす流れがあり、流量は ${value}。`, views());
        phase2 = true;
        for (let p; (p = augment(s, t, M));) {
            value = total();
            step(['more'], `補助の辺を使わずに、道 ${p.text} に ${p.f} 流す。流量は ${value}。`, views());
        }
        path = [];
        step(['more', 'end'], `${s} から ${t} への道はもうない。最大の流量は ${value}。`, views());
        return value;
    },
});
