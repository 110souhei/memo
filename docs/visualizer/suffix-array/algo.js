Viz.define({
    inputHelp: 'ひとつの文字列（英数字、14文字まで）を入力してください。',
    presets: [
        { name: '基本の例', text: 'banana' },
        { name: 'くり返しが多い', text: 'abababab' },
        { name: '全部違う文字', text: 'cadbe' },
        { name: '長い例', text: 'mississippi' },
    ],
    random() {
        return Viz.randomWord(9, 'abc');
    },
    parse(text) {
        return Viz.parseWords(text, { min: 1, max: 1, maxLen: 14 })[0];
    },
    run(text, step) {
        const s = text;
        const n = s.length;
        // 初期順位: 1文字目だけで並べて順位をつける
        const rank = Array(n);
        const idx = Array.from({ length: n }, (_, i) => i);
        idx.sort((a, b) => s.charCodeAt(a) - s.charCodeAt(b));
        let curRank = 0;
        for (let i = 0; i < n; i++) {
            if (i > 0 && s.charCodeAt(idx[i]) !== s.charCodeAt(idx[i - 1])) curRank++;
            rank[idx[i]] = curRank;
        }
        let rankCount = curRank + 1;
        let ord = idx; // 現在の順序
        let k = 1;
        let stage = 'init';
        let pairRight = null; // rank[i + k]
        let finished = false;

        function views() {
            const freq = Array(rankCount).fill(0);
            for (let i = 0; i < n; i++) freq[rank[i]]++;
            const rows = ord.map((i, pos) => {
                const start = i;
                const suffix = s.slice(i);
                const rVal = rank[i];
                const rState = freq[rVal] === 1 ? 'done' : 'range';
                const nextVal = pairRight !== null && typeof pairRight[i] !== 'undefined' ? pairRight[i] : null;
                const nextState = ['key', 'sort'].includes(stage) && nextVal !== null ? 'active' : null;
                const newVal = stage === 'rank' ? rank[i] : null;
                return {
                    name: String(pos),
                    cells: [
                        start,
                        suffix,
                        { v: rVal, state: rState, group: 0 },
                        nextVal === null ? null : { v: nextVal, state: nextState, group: 0 },
                        newVal === null ? null : { v: newVal, state: '', group: 0 },
                    ],
                };
            });
            return [
                {
                    type: 'table',
                    name: '接尾辞 (上から小さい順)',
                    head: ['開始位置', '接尾辞', '順位', '次の順位', '新しい順位'],
                    rows: rows,
                },
                {
                    type: 'list',
                    name: '比べる文字数',
                    items: [{ v: k, state: 'done' }],
                },
                {
                    type: 'list',
                    name: 'Suffix Array',
                    items: finished
                        ? ord.map(v => ({ v, state: 'done', group: 0 }))
                        : [],
                    vertical: true,
                },
            ];
        }

        // 初期ステップ
        step(['init'], `1 文字目だけで並べて順位をつける。違う順位は ${rankCount} 種類。`, views());

        // すでに順位が全部違っていれば終了
        if (rankCount === n) {
            finished = true;
            stage = '';
            step(['end'], `全部の順位が違うので、Suffix Array は ${ord.join(', ')}。`, views());
            return ord;
        }

        while (true) {
            // k を使って組を作る
            stage = 'key';
            pairRight = Array(n);
            for (let i = 0; i < n; i++) pairRight[i] = i + k < n ? rank[i + k] : -1;
            step(['loop', 'key'], `k = ${k}: 順位と、${k} 文字先の順位を組にする。`, views());

            // 組でソート
            stage = 'sort';
            const sorted = Array.from({ length: n }, (_, i) => i);
            sorted.sort((a, b) => {
                if (rank[a] !== rank[b]) return rank[a] - rank[b];
                if (pairRight[a] !== pairRight[b]) return pairRight[a] - pairRight[b];
                return a - b;
            });
            ord = sorted;
            step(['sort'], `組の小さい順に並べ替える。先頭の ${2 * k} 文字で比べたことになる。`, views());

            // 歴新順位を付与
            stage = 'rank';
            const newRank = Array(n);
            for (let idx = 0; idx < n; idx++) {
                const i = ord[idx];
                if (idx === 0) newRank[i] = 0;
                else {
                    const prev = ord[idx - 1];
                    newRank[i] =
                        newRank[prev] +
                        (rank[i] !== rank[prev] || pairRight[i] !== pairRight[prev] ? 1 : 0);
                }
            }
            rank.splice(0, n, ...newRank); // 更新
            rankCount = rank[ord[n - 1]] + 1;
            step(['rank'], `順位をつけ直す。違う順位は ${rankCount} 種類。`, views());

            if (rankCount === n) {
                finished = true;
                break;
            }
            k *= 2;
        }

        stage = '';
        step(['end'], `全部の順位が違うので、Suffix Array は ${ord.join(', ')}。`, views());
        return ord;
    },
});
