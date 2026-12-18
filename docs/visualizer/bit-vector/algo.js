Viz.define({
    inputHelp: '1 行目に 0 と 1 の列 (24 文字まで)、続けて「rank r」(先頭 r 個の 1 の個数)「select k」(k 番目の 1 の位置、0 から数える) を 1 行ずつ (6 行まで)。',
    presets: [
        {
            name: '基本の例',
            text: '10110100111010010110\nrank 7\nrank 12\nselect 0\nselect 6\nrank 20',
        },
        {
            name: '0 が多い',
            text: '000010000001000100000001\nselect 2\nrank 16\nselect 3',
        },
        {
            name: '全部 1',
            text: '11111111\nrank 5\nselect 5',
        },
    ],
    random() {
        const n = Viz.rand(20, 24);
        let s;
        while (true) {
            s = Array.from({ length: n }, () => Viz.rand(0, 1)).join('');
            const ones = [...s].filter((c) => c === '1').length;
            if (ones >= 6) break;
        }
        const queries = [];
        for (let i = 0; i < 4; i++) {
            if (Viz.rand(0, 1) === 0) {
                const r = Viz.rand(0, n);
                queries.push(`rank ${r}`);
            } else {
                const ones = [...s].filter((c) => c === '1').length;
                const k = Viz.rand(0, ones - 1);
                queries.push(`select ${k}`);
            }
        }
        return [s, '\n'].concat(queries).join('\n');
    },
    parse(text) {
        const lines = text.split('\n').map(l => l.trim()).filter(l => l), s = lines[0] || '';
        if (!/^[01]{1,24}$/.test(s)) Viz.fail('1 行目に 0 と 1 の列を書いてください (1〜24 文字)');
        const q = lines.slice(1).map(l => l.match(/^(rank|select)\s+(\d+)$/));
        if (q.length < 1 || q.length > 6 || q.some(x => !x)) Viz.fail('質問は「rank r」か「select k」の形で 1〜6 行書いてください');
        const ones = [...s].filter(c => c === '1').length;
        const queries = q.map(x => ({ kind: x[1], x: +x[2] }));
        for (const { kind, x } of queries) {
            if (kind === 'rank' && x > s.length) Viz.fail(`rank の r は 0〜${s.length} にしてください`);
            if (kind === 'select' && x >= ones) Viz.fail(`select の k は 0 以上、1 の個数 ${ones} 未満にしてください`);
        }
        return { s, queries };
    },

    run({ s, queries }, step) {
        const W = 4, n = s.length, blocks = Math.ceil(n / W), cnt = Array(blocks + 1).fill(null), out = [];
        let block = -1, used = -1, ones = [], found = -1;
        const bit = (c, i) => ({ v: c, state: i === found ? 'done' : ones.includes(i) ? 'active' : Math.floor(i / W) === block ? 'range' : '' });
        const views = () => [
            { type: 'table', name: 'ビット列', head: [...s].map((_, i) => i), rows: [
                { name: 'bit', cells: [...s].map(bit) },
                { name: 'ブロック', cells: [...s].map((_, i) => Math.floor(i / W)) },
            ] },
            { type: 'table', name: 'cnt (ブロックの手前までの 1)', head: cnt.map((_, b) => b), rows: [{ name: 'cnt', cells: cnt.map((v, b) => v === null ? null : { v, state: b === used ? 'active' : '' }) }] },
            { type: 'list', name: '答え', vertical: true, items: out.map((v, i) => `${queries[i].kind}(${queries[i].x}) = ${v}`) },
        ];
        cnt[0] = 0;
        used = 0;
        step(['build'], '長さ 4 のブロックに分ける。最初のブロックの手前に 1 はないので cnt は 0。', views());
        for (let b = 1; b <= blocks; b++) {
            ones = [...s].map((_, i) => i).filter(i => Math.floor(i / W) === b - 1 && s[i] === '1');
            cnt[b] = cnt[b - 1] + ones.length;
            block = b - 1;
            used = b;
            step(['build'], `ブロック ${b - 1} に 1 が ${ones.length} 個。次の cnt は ${cnt[b]}。`, views());
        }
        for (const { kind, x } of queries) {
            ones = [];
            found = -1;
            if (kind === 'rank') {
                block = used = Math.floor(x / W);
                step(['rank'], `rank(${x}): ブロック ${block} の手前までに 1 は ${cnt[block]} 個。`, views());
                for (let i = block * W; i < x; i++) if (s[i] === '1') ones.push(i);
                out.push(cnt[block] + ones.length);
                step(['rest'], `ブロックの中の、${x} より手前に ${ones.length} 個。答えは ${cnt[block] + ones.length}。`, views());
            } else {
                let b = 0;
                while (b + 1 < blocks && cnt[b + 1] <= x) b++;
                block = used = b;
                step(['select'], `select(${x}): cnt が ${x} 以下の最後のブロックは ${b} (cnt は ${cnt[b]})。`, views());
                const rest = x - cnt[b];
                for (let i = b * W; ; i++) if (s[i] === '1') {
                    if (ones.length === rest) { found = i; break; }
                    ones.push(i);
                }
                out.push(found);
                step(['inside'], `ブロックの中の ${rest} 番目の 1 (0 から数える) は、位置 ${found} にある。`, views());
            }
        }
        return out;
    },
});
