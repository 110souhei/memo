/*
 * ハッシュマップ (線形探査)
 *
 * Author:  <your name>
 * Date:    <current date>
 *
 * 参考:  docs/visualizer/scc/algo.js
 */

Viz.define({
    // 入力説明
    inputHelp: '「set k v」「get k」「erase k」を 1 行ずつ (キーと値は 0〜99、14 行まで)。',

    // いくつかの固定例
    presets: [
        {
            name: '基本の例',
            text: 'set 1 10\nset 9 20\nset 4 30\nget 9\nerase 1\nget 9\nget 17\nset 9 25\nset 2 40\nset 6 50\nget 6'
        },
        {
            name: '同じ場所に集まる',
            text: 'set 3 1\nset 11 2\nset 19 3\nget 19\nget 27'
        },
        {
            name: '消して入れ直す',
            text: 'set 5 7\nerase 5\nget 5\nset 5 8\nget 5'
        }
    ],

    // 乱数入力
    random() {
        const keys = Viz.shuffle(Array.from({ length: 41 }, (_, i) => i)).slice(0, 6);
        return Array.from({ length: 10 }, (_, i) => {
            const kind = i < 3 ? 'set' : ['set', 'set', 'get', 'erase'][Viz.rand(0, 3)];
            return `${kind} ${keys[Viz.rand(0, 5)]}${kind === 'set' ? ` ${Viz.rand(0, 99)}` : ''}`;
        }).join('\n');
    },
    parse(text) {
        const { queries } = Viz.parseQueries(text, { forms: ['set k v', 'get k', 'erase k'], maxQ: 14 });
        if (queries.some(q => q.args.some(x => x < 0 || x > 99))) Viz.fail('キーと値は 0〜99 にしてください');
        return queries;
    },
    run(queries, step) {
        const answers = [], result = [];
        // flag: 0 は空、1 はあり、2 は削除済み
        let table = Array.from({ length: 8 }, () => ({ flag: 0 })), start = -1, passed = [], hit = [], calc = [];
        const views = () => {
            const rows = [];
            for (let s = 0; s < table.length; s += 8) {
                const slots = table.slice(s, s + 8), name = `${s}〜${s + 7}`;
                rows.push({
                    name: `${name} キー`,
                    cells: slots.map(({ flag, key }, i) => {
                        const at = s + i, mark = [hit.includes(at) ? 'active' : passed.includes(at) ? 'range' : flag === 2 ? 'off' : '', at === start ? 'cur' : ''].join(' ').trim();
                        return flag ? { v: flag === 1 ? key : '×', state: mark } : mark ? { v: null, state: mark } : null;
                    }),
                }, { name: `${name} 値`, cells: slots.map(({ flag, value }) => flag === 1 ? value : null) });
            }
            return [
                { type: 'table', name: '表', head: [0, 1, 2, 3, 4, 5, 6, 7], rows },
                { type: 'list', name: '計算', items: calc },
                { type: 'list', name: '答え', items: answers },
            ];
        };
        const hash = k => (7 * k + 3) % table.length;
        // キー k がある場所か、最初に当たった空の場所
        const find = k => {
            const seen = [];
            let i = hash(k);
            while (table[i].flag && !(table[i].flag === 1 && table[i].key === k)) {
                seen.push(i);
                i = (i + 1) % table.length;
            }
            return { i, seen };
        };
        step([], '長さ 8 の空の表から始める。', views());

        for (const { kind, args: [k, v] } of queries) {
            const { i, seen } = find(k), exists = table[i].flag === 1, head = `${kind} ${k}`;
            start = hash(k);
            passed = seen;
            hit = [i];
            calc = [`7 × ${k} + 3 = ${7 * k + 3}、mod ${table.length} = ${start}`];
            if (kind === 'get') {
                answers.push(exists ? table[i].value : 'なし');
                result.push(exists ? table[i].value : -1);
                step(['hash', 'probe', 'get'], exists ? `${head}: 場所 ${i} で見つかった。値は ${table[i].value}。`
                    : `${head}: ${i === start ? '' : `${start} から探し、`}空の場所 ${i} に当たったので、ない。`, views());
                continue;
            }
            if (kind === 'erase') {
                if (exists) table[i] = { flag: 2 };
                step(['hash', 'probe', 'del'], exists ? `${head}: 場所 ${i} を「削除済み」にする。` : `${head}: 空の場所 ${i} に当たったので、ない。`, views());
                continue;
            }
            table[i] = { flag: 1, key: k, value: v };
            step(['hash', 'probe', 'put'], exists ? `${head} ${v}: 場所 ${i} に ${k} があるので、値を ${v} に書き換える。`
                : i === start ? `${head} ${v}: 場所 ${i} が空いているので、入れる。` : `${head} ${v}: ${start} から探し、空いている ${i} に入れる。`, views());
            const full = table.filter(s => s.flag).length, old = table.filter(s => s.flag === 1);
            if (full * 2 <= table.length) continue;
            table = Array.from({ length: table.length * 2 }, () => ({ flag: 0 }));
            start = -1;
            passed = [];
            calc = [];
            hit = old.map(s => {
                const at = find(s.key).i;
                table[at] = s;
                return at;
            });
            step(['grow'], `キーと「削除済み」が合わせて ${full} 個で、半分を超えた。長さを ${table.length} にして、キー ${old.length} 個を入れ直す。`, views());
        }
        start = -1;
        passed = hit = calc = [];
        step([], `全部の操作が終わった。キーは ${table.filter(s => s.flag === 1).length} 個。`, views());
        return result;
    },
});
