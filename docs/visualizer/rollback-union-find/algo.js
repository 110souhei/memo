Viz.define({
    inputHelp: '1 行目に頂点数 N (12 まで)。2 行目から「unite u v」「same u v」「undo」(最後の unite を取り消す) を 1 行ずつ (0 から数える)。',
    presets: [
        {
            name: '基本の例',
            text: `8
unite 0 1
unite 2 3
unite 1 3
same 0 2
undo
same 0 2
unite 4 5
unite 5 3
same 4 2
undo
undo
same 4 5`
        },
        {
            name: '全部戻す',
            text: `5
unite 0 1
unite 1 2
unite 2 3
unite 3 4
undo
undo
undo
undo`
        },
        {
            name: 'まとめなかった回も戻す',
            text: `6
unite 0 1
unite 1 2
unite 2 0
undo
same 0 2
undo
same 0 2`
        }
    ],
    random() {
        const N = Viz.rand(1, 12);
        let ops = [];
        let stack = [];
        const q = Viz.rand(1, 16);
        for (let i = 0; i < q; i++) {
            let choice;
            if (stack.length === 0) {
                choice = Viz.rand(0, 1);
            } else {
                choice = Viz.rand(0, 2);
            }
            if (choice === 0) {
                const u = Viz.rand(0, N - 1);
                const v = Viz.rand(0, N - 1);
                ops.push(`unite ${u} ${v}`);
                if (u !== v) stack.push({ u, v });
            } else if (choice === 1) {
                const u = Viz.rand(0, N - 1);
                const v = Viz.rand(0, N - 1);
                ops.push(`same ${u} ${v}`);
            } else {
                ops.push(`undo`);
                if (stack.length > 0) stack.pop();
            }
        }
        return `${N}\n${ops.join('\n')}`;
    },
    parse(text) {
        const parts = text.split('\n').filter(l => l.trim() !== '');
        const n = parseInt(parts[0], 10);
        if (!Number.isInteger(n) || n < 1 || n > 12) {
            Viz.fail('1 行目に頂点数 N (1〜12) を書いてください');
        }
        const queries = Viz.parseQueries(parts.slice(1).join('\n'), {
            forms: ['unite u v', 'same u v', 'undo'],
            maxQ: 16
        }).queries;
        for (const q of queries) {
            if (q.kind === 'unite' || q.kind === 'same') {
                const [u, v] = q.args;
                if (u < 0 || u >= n || v < 0 || v >= n) {
                    Viz.fail(`頂点の番号は 0 以上 ${n - 1} 以下にしてください`);
                }
            }
        }
        return { n, queries };
    },
    run({ n, queries }, step) {
        const par = Array.from({ length: n }, (_, i) => i);
        const size = Array(n).fill(1);
        const hist = []; // stack of {b, a} or null
        const answers = [];
        let nowChild = -1;
        let pathNodes = []; // nodes on the path walked in this step

        function find(v) {
            const path = [];
            while (par[v] !== v) {
                path.push(v);
                v = par[v];
            }
            return { root: v, path };
        }

        function views() {
            const nodes = Array.from({ length: n }, (_, i) => ({
                parent: par[i] === i ? -1 : par[i],
                label: `${i}`,
                sub: par[i] === i ? `${size[i]}` : null,
                state: par[i] === i ? 'done' : (pathNodes.includes(i) ? 'range' : ''),
                group: par[i] === i ? i % 8 : 0,
                edgeState: i === nowChild ? 'now' : '',
            }));
            const historyItems = hist.map(h => (h === null ? 'なし' : `${h.b}→${h.a}`));
            const answerItems = answers.map(a => (a ? 'はい' : 'いいえ'));
            return [
                {
                    type: 'tree',
                    name: 'グループの木',
                    nodes,
                },
                {
                    type: 'list',
                    name: '履歴 (右が新しい)',
                    items: historyItems,
                },
                {
                    type: 'list',
                    name: '答え',
                    items: answerItems,
                    vertical: true,
                },
            ];
        }

        step(['init'], `${n} 個の頂点が、それぞれ 1 つのグループ。履歴は空。`, views());

        for (const q of queries) {
            if (q.kind === 'unite') {
                const [u, v] = q.args;
                const { root: a, path: pU } = find(u);
                const { root: b, path: pV } = find(v);
                pathNodes = [...pU, ...pV];
                if (a === b) {
                    hist.push(null);
                    step(['find', 'same'],
                        `unite ${u} ${v}: 根はどちらも ${a}。何も変わらないが、履歴に「なし」を積む。`, views());
                } else {
                    let big = a, small = b;
                    if (size[a] < size[b]) [big, small] = [b, a];
                    const oldSize = size[big];
                    par[small] = big;
                    size[big] += size[small];
                    hist.push({ b: small, a: big });
                    nowChild = small;
                    step(['find', 'link'],
                        `unite ${u} ${v}: 根は ${a} と ${b}。大きさが ${oldSize} 以下の ${small} を ${big} の子にし、履歴に積む。`, views());
                }
                nowChild = -1;
                pathNodes = [];
            } else if (q.kind === 'undo') {
                if (hist.length === 0) {
                    Viz.fail('取り消す unite がありません');
                }
                const h = hist.pop();
                if (h === null) {
                    step(['undo'], `履歴から「なし」を取り出す。何も変わらない。`, views());
                } else {
                    const a = par[h.b];
                    size[a] -= size[h.b];
                    par[h.b] = h.b;
                    step(['undo'], `履歴から ${h.b} を取り出し、${a} から切り離して根に戻す。`, views());
                }
                nowChild = -1;
                pathNodes = [];
            } else if (q.kind === 'same') {
                const [u, v] = q.args;
                const { root: ru, path: pu } = find(u);
                const { root: rv, path: pv } = find(v);
                pathNodes = [...pu, ...pv];
                const same = ru === rv;
                answers.push(same);
                step(['query'],
                    `same ${u} ${v}: 根は ${ru} と ${rv} なので、${same ? '同じグループ。' : '別のグループ。'}`, views());
                nowChild = -1;
                pathNodes = [];
            }
        }
        step([], '全部の操作が終わった。', views());
        return answers;
    }
});
