Viz.define({
    inputHelp: '1 行目に探される文字列 T (24 文字まで)、2 行目にパターン S (10 文字まで) を書く。',
    presets: [
        {
            name: '基本の例',
            text: 'ababcabababcab\nababcab',
        },
        {
            name: '重なって現れる',
            text: 'aaaabaaa\naaa',
        },
        {
            name: '見つからない',
            text: 'abcabcabd\nabce',
        },
    ],
    random() {
        const tlen = Viz.rand(10, 14);
        const slen = Viz.rand(3, 4);
        const t = Viz.randomWord(tlen, 'ab');
        const s = Viz.randomWord(slen, 'ab');
        return `${t}\n${s}`;
    },
    parse(text) {
        const [t, s] = Viz.parseWords(text, { min: 2, max: 2, maxLen: 24 });
        if (s.length > 10) Viz.fail('パターンは 10 文字以内にしてください');
        return { t, s };
    },
    run({ t, s }, step) {
        const n = t.length;
        const m = s.length;
        const fail = Array(m + 1).fill(null); // まだ決まっていない所は空欄にする
        fail[0] = -1;
        const positions = [];
        let top = s;       // 上の行に出す文字列 (fail を作る間は S、検索中は T)
        let i = -1;        // 上の行で見ている位置
        let j = -1;        // S で比べている位置 = いま一致している文字数
        let used = -1;     // たどった fail の位置

        function views() {
            const shift = i - j;
            const inWindow = c => i >= 0 && j >= 0 && c >= shift && c < i;
            const onCur = c => i >= 0 && c === i;
            const hit = c => top === t && positions.some(p => p <= c && c < p + m);
            const state = c => (onCur(c) ? 'cur' : inWindow(c) ? 'range' : '');
            const cols = [...t].map((_, c) => c);
            const main = {
                type: 'table',
                name: '照合',
                head: cols,
                rows: [
                    { name: top === s ? 'S' : 'T', cells: cols.map(c => c < top.length ? { v: top[c], state: (hit(c) ? 'done' : '') + (onCur(c) ? ' cur' : hit(c) ? '' : ' ' + state(c)) } : null) },
                    { name: 'S をずらす', cells: cols.map(c => i >= 0 && c - shift >= 0 && c - shift < m && c < top.length ? { v: s[c - shift], state: state(c) } : null) },
                ],
            };

            const func = {
                type: 'table',
                name: '失敗関数',
                head: Array.from({ length: m + 1 }, (_, k) => k),
                rows: [
                    { name: 'S', cells: [...s, null] },
                    { name: 'fail', cells: fail.map((v, k) => ({ v, state: k === used ? 'cur' : '' })) },
                ],
            };

            const list = {
                type: 'list',
                name: '見つかった位置',
                items: positions.map(v => ({ v, state: 'done' })),
            };

            return [main, func, list];
        }

        // 失敗関数を作る
        step(['init'], 'パターンどうしを比べて fail を作る。fail[0] = -1。', views());
        for (i = 0; i < m; i++) {
            while (j >= 0 && s[i] !== s[j]) {
                used = j;
                step(['fback'], `S[${i}] = ${s[i]} と S[${j}] = ${s[j]} が違うので、j を fail[${j}] = ${fail[j]} に戻す。`, views());
                j = fail[j];
                used = -1;
            }
            fail[i + 1] = j + 1;
            step(['fset'], `S の先頭 ${i + 1} 文字は、先頭と末尾の ${j + 1} 文字が一致する。fail[${i + 1}] = ${j + 1}。`, views());
            j++;
        }

        // 検索する
        top = t;
        i = -1;
        j = 0;
        step(['start'], 'fail ができた。T を先頭から読む。', views());
        for (i = 0; i < n; i++) {
            while (j >= 0 && t[i] !== s[j]) {
                used = j;
                step(['back'], fail[j] < 0
                    ? `T[${i}] = ${t[i]} は S の先頭とも違うので、次の文字へ進む。`
                    : `T[${i}] = ${t[i]} と S[${j}] = ${s[j] ?? '(末尾)'} が違うので、j を fail[${j}] = ${fail[j]} に戻す。T は読み直さない。`, views());
                j = fail[j];
                used = -1;
            }
            if (j >= 0) step(['match'], `T[${i}] = ${t[i]} が一致。${j + 1} 文字まで一致した。`, views());
            j++;
            if (j === m) {
                positions.push(i - m + 1);
                used = m;
                j--;
                step(['found'], `S 全体が一致。位置 ${i - m + 1} で見つかった。j を fail[${m}] = ${fail[m]} に戻して続ける。`, views());
                used = -1;
                j = fail[m];
            }
        }
        i = -1;

        // 結果
        if (positions.length === 0) {
            step([], `T を読み終えた。S は見つからなかった。`, views());
        } else {
            step([], `T を読み終えた。見つかった位置は ${positions.length} 個: ${positions.join(', ')}。`, views());
        }
        return positions;
    },
});
