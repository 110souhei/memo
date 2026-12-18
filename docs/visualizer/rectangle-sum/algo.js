Viz.define({
    inputHelp: '1 行目に「点の数 質問の数」、続けて点「x y 重み」(0〜11、重みは 1〜9)、そのあと質問「l d r u」(l ≦ x < r、d ≦ y < u) を 1 行ずつ。',
    presets: [
        { name: '基本の例', text: '9 2\n1 2 3\n2 8 5\n4 5 2\n5 1 4\n6 7 6\n7 3 1\n8 9 2\n9 5 7\n10 2 3\n2 1 8 8\n4 4 11 10' },
        { name: '端の点', text: '4 2\n3 3 1\n7 3 2\n3 7 4\n7 7 8\n3 3 7 7\n3 3 8 8' },
        { name: '同じ場所の点', text: '3 1\n5 5 2\n5 5 3\n6 5 4\n5 5 6 6' },
    ],
    random() {
        const lines = ['10 2'];
        for (let i = 0; i < 10; i++) lines.push(`${Viz.rand(0, 11)} ${Viz.rand(0, 11)} ${Viz.rand(1, 9)}`);
        for (let i = 0; i < 2; i++) {
            const l = Viz.rand(0, 9), d = Viz.rand(0, 9);
            lines.push(`${l} ${d} ${Viz.rand(l + 3, 12)} ${Viz.rand(d + 3, 12)}`);
        }
        return lines.join('\n');
    },
    parse(text) {
        const lines = text.split('\n').map(l => l.trim()).filter(l => l).map(l => l.split(/\s+/).map(x => /^\d+$/.test(x) ? +x : NaN));
        const [N, Q] = lines[0] || [];
        if (!lines[0] || lines[0].length !== 2 || !(N >= 1 && N <= 12 && Q >= 1 && Q <= 4)) Viz.fail('1 行目に「N Q」を書いてください (N は 1〜12、Q は 1〜4)');
        const points = lines.slice(1, N + 1), queries = lines.slice(N + 1);
        if (points.length !== N || !points.every(p => p.length === 3 && p[0] <= 11 && p[1] <= 11 && p[2] >= 1 && p[2] <= 9)) {
            Viz.fail(`点は「x y w」の形で ${N} 行書いてください (x, y は 0〜11、w は 1〜9)`);
        }
        if (queries.length !== Q || queries.some(q => q.length !== 4)) Viz.fail(`質問は「l d r u」の形で ${Q} 行書いてください`);
        if (!queries.every(([l, d, r, u]) => l < r && r <= 12 && d < u && u <= 12)) Viz.fail('0 ≦ l < r ≦ 12、0 ≦ d < u ≦ 12 にしてください');
        return { points, queries };
    },
    run({ points, queries }, step) {
        const sorted = points.map((p, i) => [...p, i]).sort((p, q) => p[0] - q[0] || p[3] - q[3]);
        const events = queries.flatMap(([l, , r], q) => [{ x: l, sign: -1, q }, { x: r, sign: 1, q }]).sort((s, t) => s.x - t.x || s.q - t.q || s.sign - t.sign);
        const sums = Array(12).fill(0), answers = Array(queries.length).fill(null);
        let X = 0, added = 0, fresh = 0, now = null, rest = [...events];      // added: 足した点の数、fresh: そのうち今足した数
        const box = (l, d, r, u, state) => ({ points: [[l, d], [r, d], [r, u], [l, u]], state });
        const views = () => {
            const q = now && queries[now.q];
            const hot = y => q ? q[1] <= y && y < q[3] : sorted.slice(added - fresh, added).some(p => p[1] === y);
            return [
                {
                    type: 'plane', name: '平面',
                    points: sorted.map(([x, y, w], i) => ({ x: x + 0.5, y: y + 0.5, label: `${w}`, state: i >= added ? '' : i >= added - fresh ? 'done cur' : 'done' })),
                    polygons: [...queries.map((r, i) => box(...r, now && i === now.q ? 'active' : '')), ...(q && X ? [box(0, q[1], X, q[3], 'range')] : [])],
                    lines: [{ from: [X, -1], to: [X, 13], state: 'now' }],
                },
                { type: 'bars', name: 'y ごとの和', values: sums.map((v, y) => ({ v, label: `${y}`, state: hot(y) ? 'active' : '' })) },
                { type: 'table', name: '答え', head: answers.map((_, i) => `${i}`), rows: [{ name: '答え', cells: answers.map((v, i) => v === null ? null : { v, state: now && i === now.q ? 'active' : '' }) }] },
                { type: 'list', name: '残りの予定', vertical: true, items: rest.map(e => `x=${e.x} ${e.sign < 0 ? '引く' : '足す'} ${e.q}`) },
            ];
        };

        step(['event'], `質問 ${queries.length} 個から、予定を ${events.length} 個作って x の順に並べる。`, views());
        for (const e of events) {
            X = e.x;
            now = null;
            fresh = 0;
            while (added < sorted.length && sorted[added][0] < X) {
                sums[sorted[added][1]] += sorted[added][2];
                added++;
                fresh++;
            }
            if (fresh) step(['point'], `線を x = ${X} まで動かす。点 ${sorted.slice(added - fresh, added).map(p => `(${p[0]}, ${p[1]})`).join(', ')} の重みを足す。`, views());
            fresh = 0;
            now = e;
            rest = rest.slice(1);
            const [, d, , u] = queries[e.q], s = sums.slice(d, u).reduce((x, y) => x + y, 0);
            answers[e.q] += e.sign * s;
            const head = `x = ${X}、質問 ${e.q}: y が ${d} 以上 ${u} 未満の和 ${s} を`;
            if (e.sign < 0) step(['sub'], `${head}引く。いまの値は ${answers[e.q]}。`, views());
            else step(['add'], `${head}足す。答えは ${answers[e.q]}。`, views());
        }
        now = null;
        step(['end'], `全部の予定が終わった。答えは ${answers.join(', ')}。`, views());
        return answers;
    },
});
