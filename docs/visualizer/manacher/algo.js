Viz.define({
    inputHelp: '文字列を 1 つ書く (英数字、12 文字まで)。',
    presets: [
        { name: '基本の例', text: 'abacabad' },
        { name: '偶数の長さ', text: 'abbaabba' },
        { name: '全部同じ文字', text: 'aaaaa' },
        { name: '回文がない', text: 'abcdef' },
    ],
    random() {
        return Viz.randomWord(9, 'ab');
    },
    parse(text) {
        return Viz.parseWords(text, { min: 1, max: 1, maxLen: 12 })[0];
    },
    run(s, step) {
        const n = s.length;
        // t = #a#b#...#
        const tArr = ['#'];
        for (const c of s) { tArr.push(c); tArr.push('#'); }
        const t = tArr.join('');
        const tLen = t.length;
        const rad = Array(tLen).fill(null);

        let C = 0, R = 0;
        let bestRad = 0, bestCenter = 0;
        let Lmax = 0, Rmax = 0;

        // flags for view states
        let ended = false;
        let includeActive = false;
        let includeMirrorRange = false;
        let curI = -1;

        // build views from current state
        function views() {
            const tChars = t.split('');
            const sChars = s.split('');
            const statesT = [];
            const statesRad = [];

            const mirrorIdx = 2 * C - curI;

            for (let j = 0; j < tLen; j++) {
                const st = [];
                if (ended) {
                    statesT[j] = j >= Lmax && j <= Rmax ? 'done' : '';
                    continue;
                }
                if (R > 0 && j >= C - rad[C] && j <= C + rad[C]) st.push('range');
                if (includeActive && rad[curI] !== null && j >= curI - rad[curI] && j <= curI + rad[curI]) st.push('active');
                if (j === curI) st.push('cur');
                statesT[j] = st.join(' ');
            }

            for (let j = 0; j < tLen; j++) {
                const st = [];
                if (j === curI) st.push('cur');
                if (includeMirrorRange && j === mirrorIdx) st.push('range');
                statesRad[j] = st.join(' ');
            }

            return [
                {
                    type: 'table',
                    name: 't と rad',
                    head: Array.from({ length: tLen }, (_, i) => i),
                    rows: [
                        { name: 't', cells: tChars.map((ch, idx) => {
                            const st = statesT[idx];
                            return st ? { v: ch, state: st } : ch;
                        }) },
                        { name: 'rad', cells: rad.map((v, idx) => {
                            const st = statesRad[idx];
                            if (v !== null) {
                                return st ? { v, state: st } : v;
                            } else {
                                return null;
                            }
                        }) },
                    ],
                },
                { type: 'list', name: 'C, R', items: [C, R] },
                {
                    type: 'list',
                    name: 's',
                    items: sChars.map((ch, idx) => {
                        const start = 2 * idx + 1;
                        const done = ended && start >= Lmax && start <= Rmax;
                        return { v: ch, state: done ? 'done' : '' };
                    }),
                },
            ];
        }

        // initial make & init step
        step(['make', 'init'], '文字の間に # を入れる。C = R = 0。', views());

        for (let i = 0; i < tLen; i++) {
            curI = i;
            // mirror step
            let mirrorVal = 0;
            let message;
            if (i < R) {
                const mir = 2 * C - i;
                mirrorVal = Math.min(rad[mir], R - i);
                message = `i = ${i} は R = ${R} より左。反対側の rad[${mir}] = ${rad[mir]} と R - ${i} = ${R - i} の小さい方 ${mirrorVal} から始める。`;
            } else {
                mirrorVal = 0;
                message = `i = ${i} は R = ${R} 以上なので、0 から始める。`;
            }
            rad[i] = mirrorVal;

            includeActive = false;
            includeMirrorRange = i < R;
            step(i < R ? ['loop', 'mirror'] : ['loop'], message, views());

            // extend step
            const oldRad = rad[i];
            while (i - rad[i] - 1 >= 0 && i + rad[i] + 1 < tLen &&
                t[i - rad[i] - 1] === t[i + rad[i] + 1]) {
                rad[i]++;
            }
            const newRad = rad[i];
            const right = i + newRad;
            const updMsg = right > R
                ? `右端が ${R} から ${right} に進むので、C = ${i}, R = ${right} にする。`
                : '';

            if (right > R) {
                C = i;
                R = right;
            }

            if (newRad > bestRad) {
                bestRad = newRad;
                bestCenter = i;
            }

            const extendMsg = newRad > oldRad
                ? `左右に ${newRad - oldRad} 文字伸びて rad[${i}] = ${newRad}。`
                : `これ以上伸びない。rad[${i}] = ${newRad}。`;
            const stepMsg = extendMsg + updMsg;

            includeActive = true;
            includeMirrorRange = false;
            step(updMsg ? ['extend', 'upd'] : ['extend'], stepMsg, views());
        }

        ended = true;
        curI = -1;
        Lmax = bestCenter - bestRad;
        Rmax = bestCenter + bestRad;
        const longestStr = (() => {
            const chars = [];
            for (let p = Lmax; p <= Rmax; p++) if (t[p] !== '#') chars.push(t[p]);
            return chars.join('');
        })();

        step(['end'], `rad の最大は ${bestRad}。最長の回文は「${longestStr}」。`, views());

        return longestStr;
    },
});
