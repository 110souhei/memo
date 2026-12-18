/**
 * docs/visualizer/bitwise-convolution/algo.js
 *
 *  bitwise convolution (OR, AND, XOR) visualizer.
 *
 *  The implementation follows the style of the other visualizers.
 *  Each run step emits the same view (a table of the sequences `f`,
 *  `g` and the currently computed `h`).
 */
Viz.define({
    /** Input description in Japanese */
    inputHelp: '1 行目に演算（and、or、xor）、2 行目に f、3 行目に g を書いてください（長さ 2, 4 か 8、値 0〜9）',
    /** Preset examples */
    presets: [
        {
            name: 'or',
            text: 'or\n1 2 0 3\n2 1 1 0',
        },
        {
            name: 'xor',
            text: 'xor\n1 0 2 1 3 0 1 2\n0 1 1 0 2 0 0 1',
        },
        {
            name: 'and',
            text: 'and\n3 1 4 1\n5 9 2 6',
        },
    ],
    /** Random generator for the visualizer */
    random() {
        const ops = ['and', 'or', 'xor'];
        const op = ops[Viz.rand(0, ops.length - 1)];
        const sizes = [2, 4, 8];
        const len = sizes[Viz.rand(0, sizes.length - 1)];
        const arr = () => Viz.randomArray(len, 0, 5).trim();
        return [op, arr(), arr()].join('\n');
    },

    /** Parsing input text */
    parse(text) {
        const lines = text.trim().split('\n').map(s => s.trim());
        if (lines.length !== 3) Viz.fail('3 行で入力してください。');

        const op = lines[0];
        if (!/^(and|or|xor)$/.test(op)) Viz.fail('1 行目は and、or、xor のどれかにしてください。');

        const f = Viz.parseArray(lines[1], { min: 2, max: 8, lo: 0, hi: 9 });
        const g = Viz.parseArray(lines[2], { min: 2, max: 8, lo: 0, hi: 9 });

        if (f.length !== g.length || ![2, 4, 8].includes(f.length))
            Viz.fail('f と g は同じ長さ (2, 4, 8 のどれか) にしてください');
        return { op, f, g };
    },

    /** Core algorithm that emits steps and returns the result */
    run({ op, f, g }, step) {
        const N = f.length;
        const n = Math.round(Math.log2(N));
        const zero = Array(N).fill(null);
        const h = zero.slice(); // will contain the convolution
        let curF = f.slice();
        let curG = g.slice();

        /** Build the view table for the current state */
        let mark = null; // { b, rows }: the bit of this trans / inv step
        const st = (row, i) => {
            if (!mark || !mark.rows.includes(row)) return '';
            if (op === 'xor') return 'active';
            const set = (i >> mark.b) & 1;
            return (op === 'or' ? set : !set) ? 'active' : 'range';
        };
        function views() {
            const head = [];
            for (let i = 0; i < N; i++)
                head.push(i.toString(2).padStart(n, '0'));
            return [
                {
                    type: 'table',
                    name: '配列 (添字は 2 進数)',
                    head,
                    rows: [
                        { name: 'f', cells: curF.map((v, i) => (v === null ? null : { v, state: st('f', i) })) },
                        { name: 'g', cells: curG.map((v, i) => (v === null ? null : { v, state: st('g', i) })) },
                        { name: 'h', cells: h.map((v, i) => (v === null ? null : { v, state: st('h', i) })) },
                    ],
                },
                { type: 'list', name: '演算', items: [op] },
            ];
        }

        /** Initial state */
        step([], `f と g の ${op} の畳み込みを求める。`, views());

        /* ---------- 1. Forward transforms (bitwise) ---------- */
        for (let b = 0; b < n; b++) {
            const shift = 1 << b;
            let message;
            if (op === 'or') {
                message = `ビット ${b}: ${b} 桁目が 1 の添字に、そこを 0 にした添字の値を足す (f と g の両方)。`;
            } else if (op === 'and') {
                message = `ビット ${b}: ${b} 桁目が 0 の添字に、そこを 1 にした添字の値を足す (f と g の両方)。`;
            } else {
                message = `ビット ${b}: ${b} 桁目だけが違う組 (x, y) を (x + y, x − y) にする (f と g の両方)。`;
            }
            for (let i = 0; i < N; i++) {
                if ((i & shift) === 0) {
                    const j = i | shift;
                    if (op === 'or') {
                        curF[j] = (curF[j] ?? 0) + (curF[i] ?? 0);
                        curG[j] = (curG[j] ?? 0) + (curG[i] ?? 0);
                    } else if (op === 'and') {
                        curF[i] = (curF[i] ?? 0) + (curF[j] ?? 0);
                        curG[i] = (curG[i] ?? 0) + (curG[j] ?? 0);
                    } else {
                        const fI = curF[i] ?? 0;
                        const fJ = curF[j] ?? 0;
                        const gI = curG[i] ?? 0;
                        const gJ = curG[j] ?? 0;
                        curF[i] = fI + fJ;
                        curF[j] = fI - fJ;
                        curG[i] = gI + gJ;
                        curG[j] = gI - gJ;
                    }
                }
            }
            mark = { b, rows: ['f', 'g'] };
            step(['trans'], message, views());
            mark = null;
        }

        /* ---------- 2. Multiply element-wise ---------- */
        for (let i = 0; i < N; i++) {
            h[i] = (curF[i] ?? 0) * (curG[i] ?? 0);
        }
        step(['mul'], `各添字で掛ける: h = ${h.join(' ')}。`, views());

        /* ---------- 3. Inverse transforms ---------- */
        for (let b = 0; b < n; b++) {
            const shift = 1 << b;
            let message;
            if (op === 'or') {
                message = `逆変換 ビット ${b}: ${b} 桁目が 1 の添字から、そこを 0 にした添字の値を引く。`;
            } else if (op === 'and') {
                message = `逆変換 ビット ${b}: ${b} 桁目が 0 の添字から、そこを 1 にした添字の値を引く。`;
            } else {
                message = `逆変換 ビット ${b}: 組 (x, y) を (x + y, x − y) にする。`;
            }
            for (let i = 0; i < N; i++) {
                if ((i & shift) === 0) {
                    const j = i | shift;
                    if (op === 'or') {
                        h[j] = (h[j] ?? 0) - (h[i] ?? 0);
                    } else if (op === 'and') {
                        h[i] = (h[i] ?? 0) - (h[j] ?? 0);
                    } else {
                        const hI = h[i] ?? 0;
                        const hJ = h[j] ?? 0;
                        h[i] = hI + hJ;
                        h[j] = hI - hJ;
                    }
                }
            }
            mark = { b, rows: ['h'] };
            step(['inv'], message, views());
            mark = null;
        }

        /* ---------- 4. Final division for XOR ---------- */
        if (op === 'xor') {
            const div = 2 ** n;
            for (let i = 0; i < N; i++) {
                h[i] = h[i] / div;
            }
            step(['inv'], `${div} で割る。`, views());
        }

        /* ---------- 5. Final state ---------- */
        step(['end'], `h = ${h.join(' ')} が ${op} の畳み込み。`, views());

        return h;
    },
});
