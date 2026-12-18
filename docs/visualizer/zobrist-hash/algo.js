Viz.define({
    inputHelp: '1 行目に a、2 行目に b (どちらも 12 個まで、値は 1〜8)、続けて質問「x y」(a の先頭 x 個と b の先頭 y 個の集合が等しいか) を 1 行ずつ (4 行まで)。',
    presets: [
        {
            name: '基本の例',
            text: '1 2 3 4 5\n1 2 2 4 3\n2 2\n2 3\n4 5\n5 5',
        },
        {
            name: 'くり返しが多い',
            text: '3 3 1 1 2\n1 3 1 3 2 2\n2 1\n4 4\n5 6',
        },
        {
            name: 'ずっと違う',
            text: '1 2 3\n4 5 6\n1 1\n3 3',
        },
    ],
    random() {
        const n = Viz.rand(6, 10);
        const m = Viz.rand(6, 10);
        const a = Array.from({ length: n }, () => Viz.rand(1, 5));
        const b = Array.from({ length: m }, () => Viz.rand(1, 5));
        const queries = Array.from({ length: 3 }, () => [
            Viz.rand(1, n),
            Viz.rand(1, m),
        ]);
        const lines = [a.join(' '), b.join(' ')];
        queries.forEach(([x, y]) => lines.push(`${x} ${y}`));
        return lines.join('\n');
    },
    parse(text) {
        const t = Viz.intLines(text, '整数を空白で区切って書いてください'), [a = [], b = []] = t, queries = t.slice(2);
        if ([a, b].some(r => r.length < 1 || r.length > 12 || r.some(v => v < 1 || v > 8))) Viz.fail('1 行目に a、2 行目に b を書いてください (1〜12 個、値は 1〜8)');
        if (queries.length < 1 || queries.length > 4 || queries.some(q => q.length !== 2)) Viz.fail('質問は「x y」の形で 1〜4 行書いてください');
        if (queries.some(([x, y]) => x < 1 || x > a.length || y < 1 || y > b.length)) Viz.fail(`x は 1〜${a.length}、y は 1〜${b.length} にしてください`);
        return { a, b, queries };
    },

    run({ a, b, queries }, step) {
        // 1 次独立な 8 個の数なので、違う集合が同じハッシュになることはない
        const R = [0, 0x9d, 0x53, 0xe8, 0x2b, 0xc6, 0x74, 0x1f, 0xb1], bin = v => v.toString(2).padStart(8, '0');
        const L = Math.max(a.length, b.length), head = Array.from({ length: L }, (_, i) => i + 1), hash = { a: [], b: [] }, old = { a: new Set(), b: new Set() }, out = [];
        let active = '', use = 0, pick = [];
        const rows = (name, t) => [
            { name: `${name} の値`, cells: head.map((_, i) => i < t.length ? { v: t[i], state: old[name].has(i) ? 'off' : '' } : null) },
            { name: `${name} のハッシュ`, cells: head.map((_, i) => i < hash[name].length ? { v: bin(hash[name][i]), state: pick.includes(name + i) ? 'done' : active === name + i ? 'active' : '' } : null) },
        ];
        const views = () => [
            { type: 'table', name: '先頭からのハッシュ', head, rows: [...rows('a', a), ...rows('b', b)] },
            { type: 'table', name: '値の乱数', head: ['乱数'], rows: R.slice(1).map((v, i) => ({ name: `値 ${i + 1}`, cells: [{ v: bin(v), state: i + 1 === use ? 'range' : '' }] })) },
            { type: 'list', name: '答え', vertical: true, items: out.map((v, i) => `(${queries[i].join(', ')}): ${v ? '等しい' : '違う'}`) },
        ];
        step(['random'], '値ごとに、8 ビットの乱数を割り当てる。ここでは、違う集合のハッシュが重ならない数を選んである。', views());
        for (const [name, t] of [['a', a], ['b', b]]) {
            const seen = new Set();
            let h = 0;
            t.forEach((v, i) => {
                const first = !seen.has(v);
                if (first) { h ^= R[v]; seen.add(v); }
                else old[name].add(i);
                hash[name].push(h);
                active = name + i;
                use = first ? v : 0;
                if (first) step(['first'], `${name} の ${i + 1} 個目の ${v} は初めて現れた。乱数を XOR して ${bin(h)}。`, views());
                else step(['again'], `${name} の ${i + 1} 個目の ${v} はもう現れている。ハッシュは変わらない。`, views());
            });
        }
        active = '';
        use = 0;
        for (const [x, y] of queries) {
            const same = hash.a[x - 1] === hash.b[y - 1];
            out.push(same);
            pick = [`a${x - 1}`, `b${y - 1}`];
            step(['query'], `a の先頭 ${x} 個と b の先頭 ${y} 個のハッシュは${same ? '同じ。集合は等しい。' : '違う。集合は違う。'}`, views());
        }
        return out;
    },
});
