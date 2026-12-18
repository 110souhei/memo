Viz.define({
    inputHelp: '操作を 1 行ずつ: 「add l r」は l 以上 r 未満の整数を全部足す、「del l r」は全部取り除く、「mex x」は x 以上で入っていない最小の整数 (0〜20) です。',
    presets: [
        {
            name: '基本の例',
            text: [
                'add 2 5',
                'add 8 11',
                'add 14 17',
                'mex 3',
                'add 4 9',
                'del 6 7',
                'mex 2',
                'add 6 14',
                'mex 2'
            ].join('\n')
        },
        {
            name: 'となり合う区間',
            text: [
                'add 0 3',
                'add 5 7',
                'add 3 5',
                'mex 0',
                'del 2 4',
                'mex 0'
            ].join('\n')
        },
        {
            name: '広く取り除く',
            text: [
                'add 1 4',
                'add 6 9',
                'add 11 14',
                'del 2 13',
                'mex 1',
                'mex 12'
            ].join('\n')
        }
    ],
    random() {
        const ops = [];
        for (let i = 0; i < 7; i++) {
            const kind = Viz.rand(0, 2); // 0 add,1 del,2 mex
            if (kind === 0) {
                const l = Viz.rand(0, 19);
                const r = Viz.rand(l + 1, Math.min(l + 6, 20));
                ops.push(`add ${l} ${r}`);
            } else if (kind === 1) {
                const l = Viz.rand(0, 19);
                const r = Viz.rand(l + 1, Math.min(l + 6, 20));
                ops.push(`del ${l} ${r}`);
            } else {
                const x = Viz.rand(0, 19);
                ops.push(`mex ${x}`);
            }
        }
        return ops.join('\n');
    },
    parse(text) {
        const { queries } = Viz.parseQueries(text, { forms: ['add l r', 'del l r', 'mex x'], maxQ: 12 });
        for (const q of queries) {
            if (q.kind === 'add' || q.kind === 'del') {
                const [l, r] = q.args;
                if (!(0 <= l && l < r && r <= 20)) {
                    Viz.fail('0 ≦ l < r ≦ 20 にしてください');
                }
            } else if (q.kind === 'mex') {
                const [x] = q.args;
                if (!(0 <= x && x < 20)) {
                    Viz.fail('x は 0〜19 にしてください');
                }
            }
        }
        return { queries };
    },
    run({ queries }, step) {
        const intervals = []; // sorted, non-overlapping
        const answers = [];
        let currentRange = null; // [l,r) or null
        let curVal = null;        // for mex highlight

        const toStr = ([a, b]) => `[${a}, ${b})`;

        function viewCells() {
            const head = Array.from({ length: 20 }, (_, i) => i);
            const cells = [];
            for (let i = 0; i < 20; i++) {
                const inSet = intervals.some(([a, b]) => a <= i && i < b);
                let state = '';
                if (currentRange && i >= currentRange[0] && i < currentRange[1]) {
                    state = 'range';
                } else if (inSet) {
                    state = 'active';
                }
                if (curVal === i) {
                    state = (state ? state + ' ' : '') + 'cur';
                }
                const v = inSet ? '●' : '';
                cells.push(state ? { v, state } : v);
            }
            return {
                type: 'table',
                name: '数直線',
                head,
                rows: [{ name: '集合', cells }]
            };
        }

        function viewIntervals() {
            return {
                type: 'list',
                name: '区間',
                items: intervals.map(toStr),
                vertical: true
            };
        }

        function viewAnswers() {
            return {
                type: 'list',
                name: '答え',
                items: answers.map(v => ({ v })),
                vertical: true
            };
        }

        function views() {
            return [viewCells(), viewIntervals(), viewAnswers()];
        }

        // initial state
        step([], '集合は空。', views());

        for (const q of queries) {
            if (q.kind === 'add') {
                const [l, r] = q.args;
                currentRange = [l, r];
                const touching = [];
                for (const [a, b] of intervals) {
                    if (a <= r && l <= b) touching.push([a, b]);
                }
                const msgPrefix = `add ${l} ${r}: `;
                let nl = l, nr = r;
                if (touching.length === 0) {
                    step(['touch'], msgPrefix + '触れる区間はない。', views());
                } else {
                    step(['touch'], msgPrefix + `触れる区間は ${touching.map(toStr).join(' と ')}。取り除いて、全部をまとめた区間にする。`, views());
                    // remove touching
                    for (let i = intervals.length - 1; i >= 0; i--) {
                        const ti = intervals[i];
                        if (touching.some(t => t[0] === ti[0] && t[1] === ti[1])) intervals.splice(i, 1);
                    }
                    // merge
                    for (const [a, b] of touching) {
                        if (a < nl) nl = a;
                        if (b > nr) nr = b;
                    }
                }
                // always insert the merged interval
                intervals.push([nl, nr]);
                intervals.sort((x, y) => x[0] - y[0]);
                currentRange = null;
                step(['insert'], `[${nl}, ${nr}) を入れる。`, views());
            } else if (q.kind === 'del') {
                const [l, r] = q.args;
                const overlapping = [];
                const rest = [];
                for (const [a, b] of intervals) {
                    if (Math.max(l, a) < Math.min(r, b)) {
                        overlapping.push([a, b]);
                        if (a < l) rest.push([a, l]);
                        if (r < b) rest.push([r, b]);
                    }
                }
                const msgPrefix = `del ${l} ${r}: `;
                currentRange = [l, r];
                if (overlapping.length === 0) {
                    step(['hit'], msgPrefix + '重なる区間はない。', views());
                } else {
                    step(['hit'], msgPrefix + `重なる区間は ${overlapping.map(toStr).join(' と ')}。`, views());
                }
                currentRange = null;
                // perform deletion and insertion of rest
                for (let i = intervals.length - 1; i >= 0; i--) {
                    const ti = intervals[i];
                    if (overlapping.some(t => t[0] === ti[0] && t[1] === ti[1])) intervals.splice(i, 1);
                }
                intervals.push(...rest);
                intervals.sort((x, y) => x[0] - y[0]);
                if (rest.length === 0) {
                    step(['rest'], 'はみ出した部分はない。', views());
                } else {
                    step(['rest'], `${rest.map(toStr).join(' と ')} を入れ直す。`, views());
                }
            } else if (q.kind === 'mex') {
                const [x] = q.args;
                curVal = x;
                const contain = intervals.find(([a, b]) => a <= x && x < b);
                if (contain) {
                    const res = contain[1];
                    step(['mex'], `mex ${x}: ${x} を含む区間 ${toStr(contain)} があるので、答えは ${res}。`, views());
                    answers.push(res);
                } else {
                    step(['mex'], `mex ${x}: ${x} は入っていないので、答えは ${x}。`, views());
                    answers.push(x);
                }
                curVal = null;
            }
        }

        step([], '全部の操作が終わった。', views());
        return { answers, intervals: intervals.map(([a, b]) => [a, b]) };
    }
});
