const Module = {};

Viz.define({
    inputHelp: '足す順に、点「x y」を 1 行ずつ (12 個まで、0〜20、重複なし) 。',
    presets: [
        {
            name: '基本の例',
            text: '4 6\n12 4\n8 12\n9 7\n16 10\n5 15\n10 17\n18 3\n2 1',
        },
        {
            name: '変わらない点がある',
            text: '2 2\n18 2\n10 18\n10 2\n10 8\n14 10\n1 19',
        },
        {
            name: '同じ x',
            text: '5 5\n5 12\n5 2\n14 8\n14 15',
        },
    ],
    random() {
        const used = new Set();
        while (used.size < 9) used.add(`${Viz.rand(0, 20)} ${Viz.rand(0, 20)}`);
        return [...used].join('\n');
    },
    parse(text) {
        const p = Viz.parsePoints(text, { min: 1, max: 12, lo: 0, hi: 20 });
        if (new Set(p.map(String)).size < p.length) Viz.fail('同じ点は 1 回だけ書いてください');
        return p;
    },
    run(pts, step) {
        const chain = { 上: [], 下: [] }, result = [];
        let cur = -1;
        const views = () => {
            const { 上: up, 下: down } = chain;
            const line = (c, state) => c.slice(1).map((v, i) => ({ from: pts[c[i]], to: pts[v], state }));
            const items = c => c.map(v => ({ v, state: v === cur ? 'active' : '' }));
            return [
                {
                    type: 'plane', name: '点と凸包',
                    points: pts.map(([x, y], i) => {
                        const on = up.includes(i) || down.includes(i);
                        return {
                            x, y, label: i <= added ? `${i}` : '', group: 0,
                            state: i === cur ? (on ? 'done cur' : 'cur') : on ? 'done' : i <= added ? 'off' : '',
                        };
                    }),
                    lines: [...line(up, 'use'), ...line(down, 'alt')],
                },
                { type: 'list', name: '上の凸包 (x の順)', items: items(up) },
                { type: 'list', name: '下の凸包 (x の順)', items: items(down) },
            ];
        };

        // 凸包 name に点 p を足す。下の凸包は、上下を逆にして上の凸包と同じように扱う
        const insert = (name, p) => {
            const c = chain[name], s = name === '上' ? 1 : -1, removed = [];
            const cross = (o, a, b) => s * ((pts[a][0] - pts[o][0]) * (pts[b][1] - pts[o][1]) - (pts[a][1] - pts[o][1]) * (pts[b][0] - pts[o][0]));
            const take = i => removed.push(...c.splice(i, 1));
            let i = c.filter(q => pts[q][0] < pts[p][0]).length;
            if (i < c.length && pts[c[i]][0] === pts[p][0]) {
                if (s * pts[c[i]][1] >= s * pts[p][1]) return null;
                take(i);
            } else if (i > 0 && i < c.length && cross(c[i - 1], p, c[i]) >= 0) return null;
            c.splice(i, 0, p);
            while (i + 2 < c.length && cross(p, c[i + 1], c[i + 2]) >= 0) take(i + 1);
            while (i >= 2 && cross(c[i - 2], c[i - 1], p) >= 0) take(--i);
            return removed;
        };

        let added = -1;
        for (let p = 0; p < pts.length; p++) {
            cur = added = p;
            for (const name of ['上', '下']) {
                const removed = insert(name, p), head = `点 ${p} (${pts[p].join(', ')}): ${name}の凸包`;
                step(removed ? ['locate', 'insert', 'right', 'left'] : ['locate', 'inside'],
                    !removed ? `${head}より${name === '上' ? '下' : '上'}にあるので、${name}は変わらない。`
                        : removed.length ? `${head}に入れ、へこむ点 ${removed.join(', ')} を取り除く。` : `${head}に入れる。`, views());
            }
            result.push([...new Set([...chain.上, ...chain.下])].sort((a, b) => a - b));
        }
        cur = -1;
        const around = [...new Set([...chain.下, ...[...chain.上].reverse()])];
        step(['end'], `凸包の頂点は ${around.length} 個: ${around.join(', ')}。`, views());
        return result;
    },
});
