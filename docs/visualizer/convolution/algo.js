// docs/visualizer/convolution/algo.js
// 畳み込み (数論変換) のステップバイステップビジュアライザー
// p = 97, L = 8, root = 64, invLen = 85
Viz.define({
    inputHelp: '1 行目に数列 a、2 行目に数列 b (0〜4 の整数を 1〜5 個、長さの合計は 9 以下)。',
    presets: [
        {
            name: '基本の例',
            text: '1 2 3\n4 0 1 2',
        },
        {
            name: '1 だけの列',
            text: '1 1 1 1\n1 1 1 1',
        },
        {
            name: '長さ 1 の例',
            text: '3\n1 4 2 0 1',
        },
    ],
    random() {
        const aLen = Viz.rand(1, 4);
        let bLen = Viz.rand(1, 5);
        while (aLen + bLen > 9) bLen = Viz.rand(1, 5);
        const a = Array.from({ length: aLen }, () => Viz.rand(0, 4));
        const b = Array.from({ length: bLen }, () => Viz.rand(0, 4));
        return `${a.join(' ')}\n${b.join(' ')}`;
    },
    parse(text) {
        const lines = text.split('\n').map(l => l.trim()).filter(l => l);
        if (lines.length !== 2) Viz.fail('数列を 2 行に書いてください');
        const [a, b] = lines.map(l => l.split(/\s+/));
        if ([a, b].some(x => x.length > 5 || x.some(s => !/^[0-4]$/.test(s)))) Viz.fail('1 行に 0〜4 の整数を 1〜5 個書いてください');
        if (a.length + b.length > 9) Viz.fail('長さの合計は 9 以下にしてください');
        return { a: a.map(Number), b: b.map(Number) };
    },
    run({ a, b }, step) {
        const P = 97, L = 8, ROOT = 64, REV = [0, 4, 2, 6, 1, 5, 3, 7], len = a.length + b.length - 1;
        const pow = (x, e) => e ? x * pow(x, e - 1) % P : 1;
        const names = ['a', 'a 並べ替え', 'a 2 個組', 'a 4 個組', 'a 8 個組 = A', 'b', 'b 並べ替え', 'b 2 個組', 'b 4 個組', 'b 8 個組 = B',
            'C = A × B', 'C 並べ替え', 'C 2 個組', 'C 4 個組', 'C 8 個組', 'c = C / 8'];
        const t = names.map(() => Array(L).fill(null));
        let wrote = [], read = [], ws = [], answer = [];     // wrote, read: [行, 左端, 右端 (含まない)] の列
        const hit = (list, r, j) => list.some(([row, l, e]) => row === r && l <= j && j < e);
        const views = () => [
            {
                type: 'table', name: '計算の表 (mod 97)', head: [0, 1, 2, 3, 4, 5, 6, 7],
                rows: names.map((name, r) => ({
                    name,
                    cells: t[r].map((v, j) => v === null ? null : {
                        v, state: answer.length && r === 15 && j < len ? 'done' : hit(wrote, r, j) ? 'active' : hit(read, r, j) ? 'range' : '',
                    }),
                })),
            },
            { type: 'list', name: 'いまの w', items: ws },
            { type: 'list', name: '答え c', items: answer },
        ];
        const mark = (w, r) => { wrote = w; read = r; };

        // 行 r の値を size 個組にまとめて、行 r + 1 の [s, s + size) に書く。w のべき乗の列を返す
        const fly = (r, size, s, inverse) => {
            const w = pow(ROOT, inverse ? L - L / size : L / size), powers = [];
            for (let k = 0; k < size / 2; k++) {
                powers.push(pow(w, k));
                const u = t[r][s + k], v = t[r][s + k + size / 2] * powers[k] % P;
                t[r + 1][s + k] = (u + v) % P;
                t[r + 1][s + k + size / 2] = (u - v + P) % P;
            }
            return powers;
        };
        const reorder = r => {
            t[r + 1] = REV.map(i => t[r][i]);
            ws = [];
            mark([[r + 1, 0, L]], [[r, 0, L]]);
        };
        // 行 r から、size 個組を全部まとめる
        const all = (r, size, inverse) => {
            for (let s = 0; s < L; s += size) ws = fly(r, size, s, inverse);
            mark([[r + 1, 0, L]], [[r, 0, L]]);
        };

        t[0] = REV.map((_, i) => a[i] ?? 0);
        t[5] = REV.map((_, i) => b[i] ?? 0);
        mark([[0, 0, L], [5, 0, L]], []);
        step(['pad'], `長さを 8 にそろえる。c の長さは ${len}。`, views());
        reorder(0);
        step(['rev'], 'a を、添字の 2 進表記を逆にした順に並べ替える。', views());
        [2, 4, 8].forEach((size, i) => {
            for (let s = 0; s < L; s += size) {
                ws = fly(1 + i, size, s, false);
                mark([[2 + i, s, s + size]], [[1 + i, s, s + size]]);
                step(['fly'], `a の ${size} 個組: ${s}〜${s + size - 1} 番目をまとめる。w は ${ws.join(', ')}。`, views());
            }
        });
        reorder(5);
        step(['rev'], 'b も同じように並べ替える。', views());
        [2, 4, 8].forEach((size, i) => {
            all(6 + i, size, false);
            step(['fly'], `b の ${size} 個組を全部まとめる。`, views());
        });
        t[10] = t[4].map((x, i) => x * t[9][i] % P);
        ws = [];
        mark([[10, 0, L]], [[4, 0, L], [9, 0, L]]);
        step(['mul'], `同じ場所の値を掛ける。C[0] = ${t[4][0]} × ${t[9][0]} = ${t[10][0]} (mod 97)。`, views());
        reorder(10);
        step(['inv', 'rev'], 'C を並べ替える。ここからは w の代わりに逆数を使う。', views());
        [2, 4, 8].forEach((size, i) => {
            all(11 + i, size, true);
            step(['inv', 'fly'], `C の ${size} 個組を全部まとめる。`, views());
        });
        t[15] = t[14].map(x => x * 85 % P);
        ws = [];
        mark([[15, 0, L]], [[14, 0, L]]);
        answer = t[15].slice(0, len);
        step(['inv'], `8 で割る (8 の逆数 85 を掛ける)。c = ${answer.join(', ')}。`, views());
        return answer;
    },
});
