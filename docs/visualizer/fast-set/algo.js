Viz.define({
    inputHelp: '「insert x」「erase x」「next x」「prev x」を 1 行ずつ (x は 0〜47、14 行まで)。',
    presets: [
        {
            name: '基本の例',
            text: 'insert 5\ninsert 6\ninsert 30\ninsert 41\nnext 7\nprev 29\nerase 30\nnext 7\nprev 4',
        },
        {
            name: '近くにある',
            text: 'insert 12\ninsert 14\ninsert 15\nnext 13\nprev 13\nerase 12\nprev 13',
        },
        {
            name: '空になる',
            text: 'insert 20\nerase 20\nnext 0\nprev 47\ninsert 47\nnext 0',
        },
    ],
    random() {
        const kinds = ['insert', 'erase', 'next', 'prev'];
        return Array.from({ length: 10 }, (_, i) => `${i < 5 ? 'insert' : kinds[Viz.rand(0, 3)]} ${Viz.rand(0, 47)}`).join('\n');
    },
    parse(text) {
        const { queries } = Viz.parseQueries(text, { forms: ['insert x', 'erase x', 'next x', 'prev x'], maxQ: 14 });
        if (queries.some(q => q.args[0] < 0 || q.args[0] > 47)) Viz.fail('x は 0〜47 にしてください');
        return queries;
    },
    run(queries, step) {
        // bits[h][q]: 下から h + 1 段目の、語 q のビットの列 (左がビット 0)
        const bits = [12, 3, 1].map((n, h) => Array.from({ length: n }, () => Array(h === 2 ? 3 : 4).fill(0)));
        const id = (h, q) => [4, 1, 0][h] + q;
        const answers = [], result = [];
        let seen = [], now = -1, hit = -1;
        const views = () => [
            {
                type: 'tree', name: '語の木',
                nodes: [2, 1, 0].flatMap(h => bits[h].map((w, q) => ({
                    parent: h === 2 ? -1 : id(h + 1, h === 1 ? 0 : q >> 2),
                    label: w.join(''), sub: h ? null : `${4 * q}-${4 * q + 3}`,
                    state: id(h, q) === now ? 'active' : [w.includes(1) ? 'done' : '', seen.includes(id(h, q)) ? 'cur' : ''].join(' ').trim(),
                }))),
            },
            {
                type: 'list', name: '集合',
                items: bits[0].flatMap((w, q) => w.map((b, i) => b ? 4 * q + i : -1)).filter(x => x >= 0).map(x => ({ v: x, state: x === hit ? 'active' : '' })),
            },
            { type: 'list', name: '答え', items: answers },
        ];
        const look = node => {
            if (now >= 0) seen.push(now);
            now = node;
        };
        step([], '空の集合から始める。', views());

        for (const { kind, args: [x] } of queries) {
            seen = [];
            now = hit = -1;
            const head = `${kind} ${x}`;
            if (kind === 'insert') {
                for (let h = 0, i = x; h < 3; h++, i >>= 2) {
                    const q = i >> 2, p = i & 3, old = bits[h][q][p];
                    bits[h][q][p] = 1;
                    hit = x;
                    look(id(h, q));
                    step(['ins'], `${head}: ${h + 1} 段目の語 ${q} のビット ${p} ${old ? 'はもう 1。上の段も変わらない。' : 'を 1 にする。'}`, views());
                    if (old) break;
                }
                continue;
            }
            if (kind === 'erase') {
                if (!bits[0][x >> 2][x & 3]) {
                    look(id(0, x >> 2));
                    step(['era'], `${head}: 集合にない。`, views());
                    continue;
                }
                for (let h = 0, i = x; h < 3; h++, i >>= 2) {
                    const q = i >> 2, p = i & 3;
                    bits[h][q][p] = 0;
                    look(id(h, q));
                    const up = h < 2 && !bits[h][q].includes(1);
                    step(['era'], `${head}: ${h + 1} 段目の語 ${q} のビット ${p} を 0 にする。${up ? '語が空になったので、上の段へ。' : ''}`, views());
                    if (!up) break;
                }
                continue;
            }
            const next = kind === 'next', side = next ? '右' : '左', edge = next ? '左' : '右';
            let i = x, ans = -1;
            for (let h = 0; h < 3 && ans < 0; h++) {
                const q = i >> 2, p = i & 3, w = i < 0 ? null : bits[h][q];
                if (!w) {
                    if (now >= 0) seen.push(now);
                    now = -1;
                    step(['up'], `${head}: ${h + 1} 段目にはもう語がない。`, views());
                    break;
                }
                look(id(h, q));
                const b = next ? w.findIndex((v, j) => v && j >= p) : w.findLastIndex((v, j) => v && j <= p);
                if (b < 0) {
                    step(['up'], `${head}: ${h + 1} 段目の語 ${q} の、ビット ${p} から${side}に 1 はない。`, views());
                    i = next ? q + 1 : q - 1;
                    continue;
                }
                step(['up'], `${head}: ${h + 1} 段目の語 ${q} に 1 がある。ビット ${b} を選ぶ。`, views());
                i = 4 * q + b;
                for (let g = h - 1; g >= 0; g--) {
                    const c = next ? bits[g][i].indexOf(1) : bits[g][i].lastIndexOf(1);
                    look(id(g, i));
                    step(['down'], `${g + 1} 段目の語 ${i} で、一番${edge}の 1 はビット ${c}。`, views());
                    i = 4 * i + c;
                }
                ans = i;
            }
            hit = ans;
            answers.push(ans < 0 ? 'なし' : ans);
            result.push(ans);
            step(ans < 0 ? ['none'] : ['down'], ans < 0 ? `一番上の段まで見ても 1 がない。${head} の答えはない。` : `${head} の答えは ${ans}。`, views());
        }
        seen = [];
        now = hit = -1;
        step([], '全部の操作が終わった。', views());
        return result;
    },
});
