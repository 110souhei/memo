Viz.define({
    // 1 行目に「push x」「pop」「min」を 1 行ずつ (0-indexed)
    inputHelp: '操作を 1 行ずつ: 「push x」は末尾に x (0〜99) を追加、「pop」は先頭を取り出す、「min」は全体の最小値。',
    presets: [
        {
            name: '基本の例',
            text: 'push 5\npush 3\npush 8\nmin\npop\nmin\npop\nmin\npush 4\npush 9\nmin\npop\nmin',
        },
        {
            name: '長さ 3 の窓',
            text: 'push 4\npush 2\npush 6\nmin\npush 1\npop\nmin\npush 7\npop\nmin\npush 5\npop\nmin\npush 8\npop\nmin',
        },
        {
            name: '増えていく列',
            text: 'push 1\npush 2\npush 3\npush 4\nmin\npop\nmin\npop\nmin\npop\nmin',
        },
    ],
    random() {
        const ops = [];
        let size = 0;
        while (ops.length < 14) {
            const choices = [];
            if (size < 5) choices.push('push');
            if (size > 0) {
                choices.push('pop', 'min');
            }
            const kind = choices[Viz.rand(0, choices.length - 1)];
            if (kind === 'push') {
                const x = Viz.rand(0, 99);
                ops.push(`push ${x}`);
                size++;
            } else if (kind === 'pop') {
                ops.push('pop');
                size--;
            } else if (kind === 'min') {
                ops.push('min');
            }
        }
        return ops.join('\n');
    },
    parse(text) {
        const { queries } = Viz.parseQueries(text, { forms: ['push x', 'pop', 'min'], maxQ: 24 });
        let size = 0;
        queries.forEach(q => {
            if (q.kind !== 'push' && size === 0) Viz.fail('キューが空のときは pop と min を使えません');
            if (q.kind !== 'min') size += q.kind === 'push' ? 1 : -1;
            if (q.kind === 'push') {
                const x = q.args[0];
                if (x < 0 || 99 < x) Viz.fail('x は 0〜99 にしてください');
            }
        });
        return { queries };
    },
    run({ queries }, step) {
        const front = [], back = [], answers = []; // front の要素は { v, m } (m はそれより後ろの前側全体の最小値)
        let backMin = Infinity, cur = -1, moving = false, size = 0, max = 1;
        for (const q of queries) { size += { push: 1, pop: -1, min: 0 }[q.kind]; max = Math.max(max, size); }
        const fmt = x => (x === Infinity ? '∞' : x), topMin = () => (front.length ? front[front.length - 1].m : Infinity);
        const views = () => {
            const f = front.slice().reverse().map(e => ({ v: e.v, m: e.m, state: 'active' }));
            const b = back.map(v => ({ v, m: null, state: 'range' }));
            const all = moving ? b.concat(f) : f.concat(b); // 移している間は、まだ移していない要素が左に残る
            const pos = Array.from({ length: max }, (_, i) => i);
            return [
                {
                    type: 'table', name: 'キュー (左が先頭)', head: pos,
                    rows: [
                        { name: '値', cells: pos.map(i => (all[i] ? { v: all[i].v, state: all[i].state + (i === cur ? ' cur' : '') } : null)) },
                        { name: '前側の最小値', cells: pos.map(i => (all[i] ? all[i].m : null)) },
                    ],
                },
                { type: 'list', name: '前側 (右が上)', items: front.map(e => ({ v: e.v, state: 'active' })) },
                { type: 'list', name: '後ろ側 (右が上)', items: back.map(v => ({ v, state: 'range' })) },
                { type: 'list', name: 'backMin', items: [fmt(backMin)] },
                { type: 'list', name: '答え', items: answers.map(v => ({ v, state: 'done' })) },
            ];
        };
        step([], 'キューは空。', views());
        for (const { kind, args } of queries) {
            cur = -1;
            if (kind === 'push') {
                back.push(args[0]);
                backMin = Math.min(backMin, args[0]);
                cur = front.length + back.length - 1;
                step(['push'], `後ろ側に ${args[0]} を積む。backMin = ${backMin}。`, views());
            } else if (kind === 'pop') {
                if (!front.length) {
                    moving = true;
                    while (back.length) {
                        const v = back.pop(), m = Math.min(v, topMin());
                        front.push({ v, m });
                        cur = back.length;
                        if (!back.length) backMin = Infinity;
                        step(back.length ? ['move'] : ['move', 'reset'], `前側が空だったので、後ろ側の上の ${v} を前側へ移す。つける最小値は ${m}。`, views());
                    }
                    moving = false;
                }
                cur = -1;
                step(['pop'], `先頭の ${front.pop().v} を取り除く。`, views());
            } else {
                const a = topMin(), m = Math.min(a, backMin);
                answers.push(m);
                step(['min'], `前側の最小値は ${fmt(a)}、後ろ側の最小値は ${fmt(backMin)}。全体の最小値は ${m}。`, views());
            }
        }
        cur = -1;
        step([], '全部の操作が終わった。', views());
        return answers;
    },
});
