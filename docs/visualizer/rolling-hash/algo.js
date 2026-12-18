// docs/visualizer/rolling-hash/algo.js
Viz.define({
    inputHelp: '1 行目に本文 s、2 行目に探す文字列 t を書く (英数字、16 文字まで)。',
    presets: [
        {
            name: '基本の例',
            text: 'abracadabra\nabra',
        },
        {
            name: '重なって現れる',
            text: 'aababaabaab\naab',
        },
        {
            name: '現れない',
            text: 'abcabcab\ncc',
        },
    ],
    random() {
        const s = Viz.randomWord(12, 'ab');
        const t = Viz.randomWord(3, 'ab');
        return `${s}\n${t}`;
    },
    parse(text) {
        const words = Viz.parseWords(text, { min: 2, max: 2, maxLen: 16 });
        const [s, t] = words;
        if (t.length > s.length) Viz.fail('2 行目の文字列は 1 行目より長くできません');
        return { s, t };
    },
    run({ s, t }, step) {
        const n = s.length;
        const m = t.length;
        const M = 101;
        const B = 31;
        const mod = x => {
            x %= M;
            if (x < 0) x += M;
            return x;
        };

        // h will be computed later
        let h;

        const H = Array(n + 1).fill(null);
        const POW = Array(n + 1).fill(null);
        const sCodes = Array(n);
        for (let i = 0; i < n; i++) sCodes[i] = s.charCodeAt(i);

        H[0] = 0;
        POW[0] = 1;

        const sState = Array(n).fill('');
        const hState = Array(n + 1).fill('');
        const done = Array(n).fill(false);
        const result = [];

        function views() {
            const hItems = typeof h === 'undefined' ? [] : [{ v: h, state: 'cur' }];
            return [
                {
                    type: 'table',
                    name: 's と H',
                    head: Array.from({ length: n + 1 }, (_, i) => i),
                    rows: [
                        {
                            name: 's',
                            cells: Array.from({ length: n + 1 }, (_, i) => {
                                if (i < n) {
                                    return {
                                        v: sCodes[i],
                                        state: done[i] ? 'done' : sState[i],
                                    };
                                } else {
                                    return null; // last cell is null
                                }
                            }),
                        },
                        {
                            name: 'H',
                            cells: H.map((v, i) => (v === null ? null : { v, state: hState[i] })),
                        },
                    ],
                },
                {
                    type: 'table',
                    name: 't',
                    head: Array.from({ length: m }, (_, i) => i),
                    rows: [
                        {
                            name: 't',
                            cells: Array.from({ length: m }, (_, i) => ({
                                v: t.charCodeAt(i),
                                state: '',
                            })),
                        },
                    ],
                },
                {
                    type: 'list',
                    name: 'h (t のハッシュ値)',
                    items: hItems,
                },
                {
                    type: 'list',
                    name: '見つかった位置',
                    vertical: true,
                    items: result.map(v => ({ v, state: 'done' })),
                },
            ];
        }

        const msgPre0 = `H[0] = 0。文字は文字コード (${s[0]} なら ${sCodes[0]}) で表す。`;
        step(['pre'], msgPre0, views());

        for (let i = 0; i < n; i++) {
            const code = sCodes[i];
            const val = mod(H[i] * B + code);
            H[i + 1] = val;
            POW[i + 1] = mod(POW[i] * B);
            const msg = `H[${i + 1}] = (${H[i]} × ${B} + ${code}) mod ${M} = ${val}。`;
            hState[i + 1] = 'active';
            step(['pre'], msg, views());
            hState[i + 1] = '';
        }

        // compute hash of t
        let ht = 0;
        for (let i = 0; i < m; i++) {
            ht = mod(ht * B + t.charCodeAt(i));
        }
        h = ht;

        const msgGoal = `t = 「${t}」のハッシュ値は ${h}。`;
        step(['goal'], msgGoal, views());

        for (let l = 0; l <= n - m; l++) {
            const r = l + m;
            const pow = POW[m];
            const xVal = mod(H[r] - H[l] * pow);
            const sub = s.substring(l, r);

            sState.fill('');
            for (let i = l; i < r; i++) sState[i] = 'range';
            hState.fill('');
            hState[l] = 'active';
            hState[r] = 'active';

            if (xVal === h) {
                if (sub === t) {
                    result.push(l);
                    for (let i = l; i < r; i++) done[i] = true;
                    const msg = `l = ${l}: 「${sub}」のハッシュ値は ${xVal} で、h と同じ。見つかった。`;
                    step(['loop', 'get', 'eq'], msg, views());
                } else {
                    const msg = `l = ${l}: 「${sub}」のハッシュ値は ${xVal} で h と同じだが、文字を比べると違う (衝突)。`;
                    step(['loop', 'get', 'eq'], msg, views());
                }
            } else {
                const msg = `l = ${l}: 「${sub}」のハッシュ値は ${xVal} で、h と違う。`;
                step(['loop', 'get', 'ne'], msg, views());
            }
        }

        const count = result.length;
        const msgFinish = count === 0 ? `t は現れない。` : `見つかったのは ${count} か所。`;
        step([], msgFinish, views());
        return result;
    },
});
