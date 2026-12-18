Viz.define({
    inputHelp:
        '「insert x」「erase x」「rank x」「kth k」を 1 行ずつ (x は 0〜15、k は 0〜14、最大 14 行) 入力してください。',
    presets: [
        {
            name: '基本の例',
            text:
`insert 3
insert 9
insert 3
insert 12
insert 6
rank 9
kth 2
kth 4
erase 3
kth 1`,
        },
        {
            name: '同じ値ばかり',
            text:
`insert 5
insert 5
insert 5
kth 2
rank 5
rank 6
kth 3`,
        },
        {
            name: 'ない値を消す',
            text:
`insert 8
erase 7
erase 8
kth 0`,
        },
    ],
    random() {
        const kinds = ['insert', 'erase', 'rank', 'kth'];
        return Array.from({ length: 11 }, (_, i) => {
            const kind = i < 6 ? 'insert' : kinds[Viz.rand(0, 3)];
            return `${kind} ${kind === 'kth' ? Viz.rand(0, 5) : Viz.rand(0, 15)}`;
        }).join('\n');
    },
    parse(text) {
        const { queries } = Viz.parseQueries(text, { forms: ['insert x', 'erase x', 'rank x', 'kth k'], maxQ: 14 });
        for (const { kind, args: [x] } of queries) {
            if (kind === 'kth' ? x < 0 || x > 14 : x < 0 || x > 15) Viz.fail(kind === 'kth' ? 'k は 0〜14 にしてください' : 'x は 0〜15 にしてください');
        }
        return queries;
    },
    run(queries, step) {
        const N = 16, cnt = Array(N).fill(0), bit = Array(N + 1).fill(0), answers = [], result = [];
        let size = 0, read = [], range = [0, 0], alive = [0, N], found = -1;
        const views = () => [
            {
                type: 'bars', name: '値ごとの個数',
                values: cnt.map((v, x) => ({
                    v, label: `${x}`, group: 0,
                    state: x === found ? 'done' : range[0] <= x && x < range[1] ? 'active' : x < alive[0] || x >= alive[1] ? 'off' : '',
                })),
            },
            {
                type: 'table', name: 'bit', head: bit.slice(1).map((_, i) => i + 1),
                rows: [{ name: 'bit', cells: bit.slice(1).map((v, i) => ({ v, state: read.includes(i + 1) ? 'active' : '' })) }],
            },
            { type: 'list', name: '答え', items: answers },
        ];
        const reset = () => {
            read = [];
            range = [0, 0];
            alive = [0, N];
            found = -1;
        };
        const cells = () => read.map(i => `bit[${i}]`).join(', ');
        step([], '空の多重集合から始める。', views());

        for (const { kind, args: [x] } of queries) {
            reset();
            if (kind === 'insert' || kind === 'erase') {
                const d = kind === 'insert' ? 1 : -1;
                if (d < 0 && !cnt[x]) {
                    step(['era'], `erase ${x}: ${x} は入っていないので、何もしない。`, views());
                    continue;
                }
                for (let i = x + 1; i <= N; i += i & -i) {
                    bit[i] += d;
                    read.push(i);
                }
                cnt[x] += d;
                size += d;
                found = x;
                step([d > 0 ? 'ins' : 'era'], `${kind} ${x}: ${cells()} ${d > 0 ? 'に 1 を足す' : 'から 1 を引く'}。`, views());
            } else if (kind === 'rank') {
                let r = 0;
                for (let i = x; i; i -= i & -i) {
                    r += bit[i];
                    read.push(i);
                }
                range = [0, x];
                answers.push(r);
                result.push(r);
                step(['rank'], x ? `rank ${x}: ${cells()} を足して、${x} より小さいものは ${r} 個。` : 'rank 0: 0 より小さいものは 0 個。', views());
            } else if (x >= size) {
                answers.push('なし');
                result.push(-1);
                step(['kth'], `kth ${x}: 全部で ${size} 個しかないので、答えはない。`, views());
            } else {
                let pos = 0, k = x;
                for (let w = N / 2; w; w >>= 1) {
                    const c = bit[pos + w], right = c <= k;
                    read = [pos + w];
                    range = [pos, pos + w];
                    step(['kth', 'go'], `kth ${x}: 値 ${w > 1 ? `${pos}〜${pos + w - 1}` : pos} は ${c} 個。残りの k = ${k} ${right ? '以下なので右へ進む' : 'より多いので、この中にある'}。`, views());
                    if (right) {
                        k -= c;
                        pos += w;
                        alive = [pos, alive[1]];
                    } else alive = [pos, pos + w];
                }
                reset();
                found = pos;
                answers.push(pos);
                result.push(pos);
                step(['found'], `kth ${x} の答えは ${pos}。`, views());
            }
        }
        reset();
        step([], '全部の操作が終わった。', views());
        return result;
    },
});
