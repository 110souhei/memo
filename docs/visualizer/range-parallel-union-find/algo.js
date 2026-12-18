Viz.define({
    inputHelp: '1 行目に頂点数 (2〜12)、続けて「unite a b k」(a+i と b+i を i = 0〜k-1 で併合) を 1 行ずつ (6 行まで)。',
    presets: [
        { name: '基本の例', text: '10\nunite 0 5 4\nunite 1 6 3\nunite 2 3 2' },
        { name: '重なる区間', text: '9\nunite 0 2 6\nunite 1 3 5' },
        { name: '全部つながる', text: '8\nunite 0 1 7\nunite 0 4 4' },
    ],
    random() {
        const lines = ['10'];
        for (let i = 0; i < 3; i++) {
            const k = Viz.rand(2, 5), [a, b] = Viz.shuffle(Array.from({ length: 11 - k }, (_, x) => x));
            lines.push(`unite ${a} ${b} ${k}`);
        }
        return lines.join('\n');
    },
    parse(text) {
        const lines = text.split('\n').map(l => l.trim()).filter(l => l);
        const n = /^\d+$/.test(lines[0] || '') ? +lines[0] : 0;
        if (n < 2 || n > 12) Viz.fail('1 行目に頂点数を書いてください (2〜12)');
        if (lines.length < 2 || lines.length > 7) Viz.fail('操作は 1〜6 個にしてください');
        const queries = lines.slice(1).map(line => {
            const m = /^unite\s+(\d+)\s+(\d+)\s+(\d+)$/.exec(line);
            if (!m) Viz.fail('操作は「unite a b k」の形にしてください');
            const [a, b, k] = m.slice(1).map(Number);
            if (a === b) Viz.fail('a と b は違う数にしてください');
            if (k < 1 || a + k > n || b + k > n) Viz.fail(`a + k と b + k は ${n} 以下、k は 1 以上にしてください`);
            return [a, b, k];
        });
        return { n, queries };
    },
    run({ n, queries }, step) {
        const ids = Array.from({ length: n }, (_, x) => x), J = Math.floor(Math.log2(n));
        const rep = [];     // rep[j][x]: 段 j で x と同じ集合の、一番小さい要素
        for (let j = 0; j <= J; j++) rep.push(ids.slice(0, n - 2 ** j + 1));
        const stack = [];
        let merges = 0, pair = null, cur = null, united = -1;      // pair: 見せる 2 区間 [a, b, 長さ]、cur: [段, a, b]
        const state = (j, x) => {
            if (!cur || cur[0] !== j) return '';
            return [united >= 0 && rep[j][x] === united ? 'active' : '', x === cur[1] || x === cur[2] ? 'cur' : ''].join(' ').trim();
        };
        const side = k => ids.map(x => pair && pair[k] <= x && x < pair[k] + pair[2] ? { v: x - pair[k], state: 'done', group: x - pair[k] } : null);
        const views = () => [
            {
                type: 'table', name: '段ごとの代表', head: ids.map(x => `${x}`),
                rows: rep.map((row, j) => ({ name: `段 ${j} (長さ ${2 ** j})`, cells: ids.map(x => x < row.length ? { v: row[x], state: state(j, x) } : null) })).reverse(),
            },
            { type: 'table', name: '併合する 2 つの区間 (同じ番号どうし)', head: ids.map(x => `${x}`), rows: [{ name: 'a 側', cells: side(0) }, { name: 'b 側', cells: side(1) }] },
            { type: 'list', name: '残りの組', vertical: true, items: stack.map(([j, a, b], i) => ({ v: `段 ${j}: (${a}, ${b})`, state: i ? '' : 'range' })) },
            { type: 'list', name: '起きた併合', items: [merges] },
        ];

        step([], `${n} 個の頂点がばらばらにある。`, views());
        for (const [a, b, k] of queries) {
            const j = Math.floor(Math.log2(k)), rest = k - 2 ** j;
            stack.push([j, a, b]);
            if (rest) stack.push([j, a + rest, b + rest]);
            pair = [a, b, k];
            cur = null;
            step(['cover'], `unite ${a} ${b} ${k}: 長さ ${2 ** j} の組 (${a}, ${b}) ${rest ? `と (${a + rest}, ${b + rest}) で覆う。` : 'を'}段 ${j} で併合する。`, views());
            while (stack.length) {
                const [i, x, y] = cur = stack.shift(), h = 2 ** i / 2;
                pair = [x, y, 2 ** i];
                const p = rep[i][x], q = rep[i][y];
                united = -1;
                if (p === q) {
                    step(['skip'], `段 ${i}: ${x} と ${y} はもう同じ集合。何もしない。`, views());
                    continue;
                }
                united = Math.min(p, q);
                rep[i] = rep[i].map(v => v === p || v === q ? united : v);
                merges++;
                if (i) {
                    stack.unshift([i - 1, x, y], [i - 1, x + h, y + h]);
                    step(['join', 'half'], `段 ${i}: ${x} と ${y} を併合し、半分ずつの (${x}, ${y}) と (${x + h}, ${y + h}) を段 ${i - 1} へ。`, views());
                } else {
                    step(['join'], `段 0: 頂点 ${x} と ${y} を併合する。`, views());
                }
            }
        }
        pair = cur = null;
        const groups = [...new Set(rep[0])].sort((x, y) => x - y).map(r => `{${ids.filter(x => rep[0][x] === r).join(', ')}}`);
        step(['end'], `集合は ${groups.length} 個: ${groups.join(' ')}。`, views());
        return rep[0];
    },
});
