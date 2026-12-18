Viz.define({
    inputHelp: '「push x」(x を入れる、0〜63) か「pop」(最小を取り出す) を 1 行ずつ。入れる値は、最後に取り出した値以上にする。',
    presets: [
        {
            name: '基本の例',
            text: 'push 5\npush 12\npush 7\npush 30\npop\npush 9\npop\npop\npush 40\npop\npop'
        },
        {
            name: '同じ値',
            text: 'push 3\npush 3\npush 8\npop\npop\npush 3\npop\npop'
        },
        {
            name: '大きな値',
            text: 'push 63\npush 32\npush 33\npop\npush 47\npop\npop\npop'
        },
    ],
    random() {
        const queries = [];
        const pending = []; // sorted ascending
        let last = 0;
        const total = 12;
        for (let i = 0; i < total; i++) {
            if (pending.length === 0 || Viz.rand(0, 1) < 0.6) {
                const x = Viz.rand(last, 63);
                pending.push(x);
                pending.sort((a, b) => a - b);
                queries.push(`push ${x}`);
            } else {
                const popped = pending.shift();
                last = popped;
                queries.push(`pop`);
            }
        }
        return queries.join('\n');
    },
    parse(text) {
        const { queries } = Viz.parseQueries(text, { forms: ['push x', 'pop'], maxQ: 14 });
        return queries; // Return the array directly
    },
    run(input, step) {
        const queries = Array.isArray(input) ? input : input.queries;
        const BUCKETS = 7;
        const buckets = Array.from({ length: BUCKETS }, () => []); // each element {v,state}
        const popped = [];
        let last = 0;

        const bitcount = (n) => {
            let c = 0;
            while (n) {
                c++;
                n >>= 1;
            }
            return c;
        };

        const activeClear = () => {
            for (const b of buckets) for (const obj of b) if (obj.state === 'active') obj.state = '';
        };

        const views = () => {
            const table = {
                type: 'table',
                name: 'バケット (last との xor の桁数)',
                rows: []
            };
            let maxLen = 1;
            for (const b of buckets) if (b.length > maxLen) maxLen = b.length;
            for (let i = 0; i < BUCKETS; i++) {
                const cells = [];
                for (const obj of buckets[i]) {
                    cells.push({ v: obj.v, state: obj.state });
                }
                while (cells.length < maxLen) cells.push(null);
                table.rows.push({ name: `${i}`, cells });
            }
            const lastList = {
                type: 'list',
                name: 'last',
                items: [{ v: last }]
            };
            const poppedList = {
                type: 'list',
                name: '取り出した値',
                items: popped.map(v => ({ v, state: 'done' }))
            };
            return [table, lastList, poppedList];
        };

        step([], 'last = 0 で、バケット 0〜6 はどれも空。', views());
        for (const q of queries) {
            if (q.kind === 'push') {
                const x = q.args[0];
                const d = x ^ last;
                const b = bitcount(d);
                buckets[b].push({ v: x, state: 'active' });
                step(['push'],
                    `push ${x}: ${x} xor ${last} = ${d} の桁数は ${b} なので、バケット ${b} に入れる。`,
                    views());
                activeClear();
            } else if (q.kind === 'pop') {
                if (buckets[0].length === 0) {
                    let bIdx = -1;
                    for (let i = 1; i < BUCKETS; i++) {
                        if (buckets[i].length > 0) {
                            bIdx = i;
                            break;
                        }
                    }
                    if (bIdx === -1) Viz.fail('pop できません');
                    const oldVals = buckets[bIdx].map(o => o.v);
                    const m = Math.min(...oldVals);
                    last = m;
                    buckets[bIdx] = [];
                    for (const val of oldVals) {
                        const d = val ^ last;
                        const nb = bitcount(d);
                        buckets[nb].push({ v: val, state: 'active' });
                    }
                    step(['move'],
                        `バケット 0 が空。空でない最小のバケット ${bIdx} の最小値 ${m} を last にして、${oldVals.join(', ')} を配り直す。`,
                        views());
                    activeClear();
                }
                const poppedObj = buckets[0].shift();
                const val = poppedObj.v;
                popped.push(val);
                last = val;
                step(['pop'],
                    `pop: バケット 0 の ${val} を取り出す。`,
                    views());
            }
        }
        step([], '全部の操作が終わった。', views());
        return popped;
    }
});
