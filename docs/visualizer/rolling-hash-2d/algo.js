Viz.define({
    // input format: grid, "---", pattern
    inputHelp: '表（最大 5 行 / 8 列）とパターン（最大 3 行 / 4 列）を「---」で区切って入力してください。文字は a、b、c だけです。',
    // presets for visualizer
    presets: [
        {
            name: '基本の例',
            text:
`abcab
bcabc
abcab
cabca
---
ab
bc`,
        },
        {
            name: '重なる位置',
            text:
`aaaa
aaaa
aaaa
---
aa
aa`,
        },
        {
            name: '見つからない',
            text:
`abc
bca
cab
---
aa`,
        },
    ],
    // generate random valid input
    random() {
        const h = Viz.rand(2, 5);
        const w = Viz.rand(3, 8);
        const grid = Array.from({ length: h }, () =>
            Array.from({ length: w }, () => Viz.shuffle(['a', 'b', 'c'])[0]).join('')
        ).join('\n');
        const r = Viz.rand(1, Math.min(h, 3));
        const c = Viz.rand(1, Math.min(w, 4));
        const pat = [];
        if (Viz.rand(0, 1) === 0) {
            const sr = Viz.rand(0, h - r);
            const sc = Viz.rand(0, w - c);
            for (let i = 0; i < r; i++) {
                pat.push(grid.split('\n')[sr + i].substring(sc, sc + c));
            }
        } else {
            for (let i = 0; i < r; i++) {
                pat.push(Array.from({ length: c }, () => ['a', 'b', 'c'][Viz.rand(0, 2)]).join(''));
            }
        }
        return `${grid}\n---\n${pat.join('\n')}`;
    },
    // parse into { grid: [], pat: [] }
    parse(text) {
        const parts = text.trimEnd().split('\n').filter(Boolean);
        const idx = parts.indexOf('---');
        if (idx === -1) Viz.fail('--- 行がありません。');
        const grid = parts.slice(0, idx).map(s => Viz.parseWords(s, { max: 1, min: 1 })[0]);
        const pat = parts.slice(idx + 1).map(s => Viz.parseWords(s, { max: 1, min: 1 })[0]);
        if (grid.some(row => row.length !== grid[0].length))
            Viz.fail('表の行長はすべて同じでなければなりません。');
        if (pat.some(row => row.length !== pat[0].length))
            Viz.fail('パターンの行長はすべて同じでなければなりません。');
        if (pat[0].length > grid[0].length || pat.length > grid.length)
            Viz.fail('パターンは表より小さくする必要があります。');
        return { grid, pat };
    },

    // core algorithm
    run({ grid, pat }, step) {
        const H = grid.length, W = grid[0].length;
        const R = pat.length, C = pat[0].length;
        // convert letters to values
        const val = c => ({ a: 1, b: 2, c: 3 })[c];

        // helpers to compute hash of a row interval
        function rowHash(str, start, len) {
            let h = 0;
            for (let i = 0; i < len; i++) h = h * 4 + val(str[start + i]);
            return h;
        }

        // store state in this for views
        this.grid = grid;
        this.pat = pat;
        this.rowhashValues = Array.from({ length: H }, () => Array(W - C + 1).fill(null));
        this.colhashValues = null;
        this.patHash = null;
        this.matches = [];
        this.curCol = -1;

        // initial state
        step([], '入力された表とパターンを読み込んだ。', this.views());

        // compute all row hashes
        for (let r = 0; r < H; r++) {
            let h = rowHash(grid[r], 0, C);
            const values = [h];
            for (let c = 1; c <= W - C; c++) {
                h = (h - val(grid[r][c - 1]) * Math.pow(4, C - 1)) * 4 + val(grid[r][c + C - 1]);
                values.push(h);
            }
            this.rowhashValues[r] = values;
            step(['rowhash'], `${r} 行目: 長さ ${C} の区間のハッシュを左から転がす: ${values.join(', ')}。`, this.views());
        }

        // pattern row hashes and overall hash
        const patRowHash = pat.map(sr => rowHash(sr, 0, C));
        const B2 = Math.pow(4, C);
        let patValue = 0;
        for (let i = 0; i < R; i++) patValue = patValue * B2 + patRowHash[i];
        this.patHash = patValue;
        step(['pat'], `パターン: 行ごとのハッシュ ${patRowHash.join(', ')} を縦にまとめて ${patValue}。`, this.views());

        // compute column hashes and find matches
        this.colhashValues = Array.from({ length: H - R + 1 }, () => Array(W - C + 1).fill(null));
        for (let c = 0; c <= W - C; c++) {
            const values = [];
            this.curCol = c;
            for (let r = 0; r <= H - R; r++) {
                let h = 0;
                for (let i = 0; i < R; i++) h = h * B2 + this.rowhashValues[r + i][c];
                this.colhashValues[r][c] = h;
                values.push(h);
                if (h === patValue) this.matches.push([r, c]);
            }
            let msg = `列 ${c}: 縦に ${R} 個まとめたハッシュを上から転がす: ${values.join(', ')}。`;
            const matchRows = this.matches
                .filter(m => m[1] === c)
                .map(m => m[0])
                .join(', ');
            if (matchRows) {
                msg += `${matchRows} 行目から始まる位置がパターンと一致。`;
                step(['colhash', 'match'], msg, this.views());
            } else {
                step(['colhash'], msg, this.views());
            }
        }

        // sort matches into row-major order for final answer
        this.matches.sort((a, b) => a[0] - b[0] || a[1] - b[1]);
        this.curCol = -1;

        // final step
        step(['end'], `パターンが現れる位置は ${this.matches.length} か所。`, this.views());
        return this.matches;
    },

    // views for all steps
    views() {
        const { grid, pat, rowhashValues, colhashValues, patHash, matches, curCol } = this;
        const inCol = c => curCol >= 0 && curCol <= c && c < curCol + pat[0].length;
        const H = grid.length, W = grid[0].length;
        const R = pat.length, C = pat[0].length;
        const views = [
            // 表
            {
                type: 'table',
                name: '表',
                head: [...Array(W).keys()],
                rows: grid.map((row, r) => ({
                    name: `${r}`,
                    cells: row.split('').map((ch, c) => {
                        const done = matches.some(
                            ([mr, mc]) => r >= mr && r < mr + R && c >= mc && c < mc + C
                        );
                        return done ? { v: ch, state: 'done' } : inCol(c) ? { v: ch, state: 'range' } : ch;
                    })
                }))
            },
            // 行ハッシュ
            {
                type: 'table',
                name: '行ハッシュ',
                head: [...Array(W - C + 1).keys()],
                rows: rowhashValues.map((vals, r) => ({
                    name: `${r}`,
                    cells: vals.map((v, c) => (v === null ? null : c === curCol ? { v, state: 'range' } : v))
                }))
            },
            // 長方形のハッシュ
            {
                type: 'table',
                name: '長方形のハッシュ',
                head: [...Array(W - C + 1).keys()],
                rows: (colhashValues || Array.from({ length: H - R + 1 }, () => Array(W - C + 1).fill(null)))
                    .map((rowVals, r) => ({
                        name: `${r}`,
                        cells: rowVals.map(v => (v === null ? null : v === patHash ? { v, state: 'active' } : v))
                    }))
            },
            // パターンのハッシュ
            {
                type: 'list',
                name: 'パターンのハッシュ',
                items: [{ v: patHash === null ? null : patHash, state: '' }]
            },
            // 見つかった位置
            {
                type: 'list',
                name: '見つかった位置',
                vertical: true,
                items: matches.map(([r, c]) => ({ v: `(${r}, ${c})`, state: 'done' }))
            }
        ];
        return views;
    }
});
