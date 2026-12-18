Viz.define({
    inputHelp: '1 行目に頂点 1, 2, 3, ... の親を順に書く (根は 0、親は自分より小さい番号、14 頂点まで)。2 行目から「sub v」を 1 行ずつ (v の部分木の頂点の個数)。',
    presets: [
        {
            name: '基本の例',
            text: '0 0 0 1 1 2 3 3 5 7\nsub 1\nsub 3\nsub 0',
        },
        {
            name: '一本道',
            text: '0 1 2 3 4 5\nsub 2\nsub 5',
        },
        {
            name: '星形',
            text: '0 0 0 0 0\nsub 0\nsub 3',
        },
    ],
    random() {
        const n = 9;
        const parents = [];
        for (let i = 1; i <= n; i++) {
            parents.push(Viz.rand(Math.max(0, i - 4), i - 1));
        }
        const q = 2;
        const lines = [parents.join(' ')];
        for (let i = 0; i < q; i++) {
            lines.push(`sub ${Viz.rand(0, n - 1)}`);
        }
        return lines.join('\n');
    },
    parse(text) {
        const lines = text.split(/\r?\n/).map(l => l.trim()).filter(l => l);
        if (lines.length < 1) throw new Error('入力がありません');
        const parentsArr = Viz.parseArray(lines[0], { min: 1, max: 13, lo: 0, hi: 12 });
        const parents = [-1, ...parentsArr];
        const n = parents.length;
        // validate parent
        for (let i = 1; i < n; i++) {
            const p = parents[i];
            if (p > i - 1) {
                Viz.fail(`頂点 ${i} の親は i より小さい番号にしてください`);
            }
            if (p < 0 || p >= n) {
                Viz.fail(`頂点 ${i} の親 ${p} は 0 以上 ${n - 1} 以下にしてください`);
            }
        }
        const queries = Viz.parseQueries(lines.slice(1).join('\n'), {
            forms: ['sub v'],
            maxQ: 5,
        }).queries;
        for (const q of queries) {
            const v = q.args[0];
            if (v < 0 || v >= n) {
                Viz.fail(`頂点の番号は 0 以上 ${n - 1} 以下にしてください`);
            }
        }
        return { parent: parents, queries };
    },
    run({ parent, queries }, step) {
        const n = parent.length;
        const children = Array.from({ length: n }, () => []);
        for (let v = 1; v < n; v++) {
            children[parent[v]].push(v);
        }

        const inTime = Array(n).fill(null);
        const outTime = Array(n).fill(null);
        const order = Array(n).fill(null);
        const subText = Array(n).fill('');
        const stateBase = Array(n).fill('');
        let cur = -1;
        let time = 0;
        const answers = [];

        let doneSet = null;
        function makeViews() {
            const nodes = [];
            for (let v = 0; v < n; v++) {
                let st;
                if (doneSet) st = doneSet.has(v) ? 'done' : '';
                else st = [stateBase[v], v === cur ? 'cur' : ''].filter(Boolean).join(' ');
                nodes.push({ parent: parent[v], label: v, sub: subText[v] || null, state: st });
            }
            const head = Array.from({ length: n }, (_, i) => i);
            return [
                { type: 'tree', name: '木 (根は頂点 0)', nodes, directed: true },
                { type: 'table', name: '番号の順', head, rows: [{ name: 'order', cells: order.map(v => (v !== null && doneSet && doneSet.has(v) ? { v, state: 'done' } : v)) }] },
                { type: 'table', name: '区間', head, rows: [{ name: 'in', cells: inTime }, { name: 'out', cells: outTime }] },
                { type: 'list', name: '答え', items: answers.map(v => ({ v, state: 'done' })) },
            ];
        }

        step(['start'], '根 0 から DFS を始める。', makeViews());

        const dfs = (v) => {
            inTime[v] = time;
            order[time] = v;
            subText[v] = `${time}`;
            stateBase[v] = 'active';
            cur = v;
            time++;
            step(v === 0 ? ['enter'] : ['child', 'enter'], `頂点 ${v} に入る。in[${v}] = ${inTime[v]}。`, makeViews());
            for (const u of children[v]) dfs(u);
            outTime[v] = time;
            subText[v] = `${inTime[v]},${outTime[v]}`;
            stateBase[v] = 'off';
            cur = v;
            step(['leave'], `頂点 ${v} の部分木が終わった。out[${v}] = ${outTime[v]}。`, makeViews());
        };
        dfs(0);
        cur = -1;

        for (const q of queries) {
            const v = q.args[0];
            const sz = outTime[v] - inTime[v];
            answers.push(sz);
            doneSet = new Set();
            for (let t = inTime[v]; t < outTime[v]; t++) doneSet.add(order[t]);
            step(['query'], `${v} の部分木は番号 ${inTime[v]} 以上 ${outTime[v]} 未満の区間。頂点は ${sz} 個。`, makeViews());
        }
        step([], '全部の質問に答えた。', makeViews());
        return answers;
    },
});
