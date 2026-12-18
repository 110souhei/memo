Viz.define({
    inputHelp: '「push x」(x を入れる)、「popmin」(最小を取り出す)、「popmax」(最大を取り出す) を 1 行ずつ (x は 0〜99、14 個まで)。',
    presets: [
        {
            name: '基本の例',
            text:
                'push 50\npush 20\npush 80\npush 10\npush 60\npush 90\npush 30\npopmin\npopmax\npopmin\npush 5\npopmax',
        },
        { name: '同じ値', text: 'push 4\npush 4\npush 4\npopmin\npopmax\npush 1\npopmin' },
        { name: '増えていく', text: 'push 1\npush 2\npush 3\npush 4\npush 5\npush 6\npush 7\npopmax\npopmax\npopmin' },
    ],
    random() {
        const q = [];
        let sz = 0;
        while (q.length < 14) {
            if (sz === 0 || (sz < 10 && Math.random() < 0.6)) {
                const val = Viz.rand(0, 99);
                q.push(`push ${val}`);
                sz++;
            } else {
                q.push(Math.random() < 0.5 ? 'popmin' : 'popmax');
                sz--;
            }
        }
        return q.join('\n');
    },
    parse(text) {
        const { queries } = Viz.parseQueries(text, { forms: ['push x', 'popmin', 'popmax'], maxQ: 14 });
        let size = 0;
        for (const { kind, args } of queries) {
            if (kind === 'push') {
                if (args[0] < 0 || args[0] > 99) Viz.fail('x は 0〜99 にしてください');
                if (++size > 10) Viz.fail('同時に入れておけるのは 10 個まで');
            } else if (size-- === 0) Viz.fail('空のときは取り出せません');
        }
        return { queries };
    },
    run({ queries }, step) {
        const a = [];
        const ans = [];
        let cur = -1;
        let activeSet = new Set();

        function getLo(k) {
            return a[2 * k];
        }
        function getHi(k) {
            return a[2 * k + 1] !== undefined ? a[2 * k + 1] : a[2 * k];
        }
        function hiIndex(k) {
            // the hi position of pair k: element at 2k+1 if exists, else 2k
            return a[2 * k + 1] !== undefined ? 2 * k + 1 : 2 * k;
        }

        let shown = [];
        function views() {
            const changed = Array.from({ length: 10 }, (_, i) => i < a.length && a[i] !== shown[i]);
            shown = a.slice();
            const pairs = [];
            const m = Math.ceil(a.length / 2);
            for (let k = 0; k < m; k++) {
                const lo = a[2 * k];
                const hi = a[2 * k + 1] !== undefined ? a[2 * k + 1] : lo;
                const label = lo === hi ? `${lo}` : `${lo}-${hi}`;
                let state = '';
                if (k === cur) state += ' cur';
                if (activeSet.has(k)) state += ' active';
                if (state) state = state.trim();
                pairs.push({
                    parent: k === 0 ? -1 : Math.floor((k - 1) / 2),
                    label,
                    state,
                    group: 0,
                });
            }

            const tableRows = [
                {
                    name: '配列',
                    cells: Array.from({ length: 10 }, (_, i) =>
                        i < a.length ? { v: a[i], state: changed[i] ? 'active' : '' } : null
                    ),
                },
            ];

            return [
                { type: 'tree', name: '区間ヒープ', nodes: pairs },
                { type: 'table', name: '配列', head: Array.from({ length: 10 }, (_, i) => i), rows: tableRows },
                { type: 'list', name: '取り出した値', items: ans, vertical: true },
            ];
        }

        // 初期状態のステップは省略

        for (const q of queries) {
            if (q.kind === 'push') {
                const x = +q.args[0];
                const pos = Math.floor(a.length / 2);
                cur = pos;
                activeSet = new Set([pos]);
                a.push(x);
                step(['push'], `push ${x}: 組 ${pos} に入れる。`, views());

                if (a.length >= 2 * pos + 2 && getLo(pos) > getHi(pos)) {
                    const loOld = getLo(pos);
                    const hiOld = getHi(pos);
                    [a[2 * pos], a[2 * pos + 1]] = [a[2 * pos + 1], a[2 * pos]];
                    step(['push'], `組の中で ${loOld} > ${hiOld} なので入れ替える。`, views());
                }

                let k = pos;
                while (k > 0) {
                    const p = Math.floor((k - 1) / 2);
                    const lo_k = getLo(k),
                        hi_k = getHi(k);
                    const lo_p = getLo(p),
                        hi_p = getHi(p);
                    if (lo_k < lo_p) {
                        const lo_k_old = lo_k,
                            lo_p_old = lo_p;
                        [a[2 * k], a[2 * p]] = [a[2 * p], a[2 * k]];
                        cur = k;
                        activeSet = new Set([k, p]);
                        step(['upmin'], `${lo_k_old} < 親の lo ${lo_p_old} なので交換する。`, views());

                        if (getLo(p) > getHi(p)) {
                            const loP_old = getLo(p),
                                hiP_old = getHi(p);
                            [a[2 * p], a[2 * p + 1]] = [a[2 * p + 1], a[2 * p]];
                            step(['upmin'], `組の中で ${loP_old} > ${hiP_old} なので入れ替える。`, views());
                        }
                        k = p;
                        continue;
                    }
                    if (hi_k > hi_p) {
                        const hi_k_old = hi_k,
                            hi_p_old = hi_p;
                        const hiIdxK = hiIndex(k);
                        const hiIdxP = hiIndex(p);
                        [a[hiIdxK], a[hiIdxP]] = [a[hiIdxP], a[hiIdxK]];
                        cur = k;
                        activeSet = new Set([k, p]);
                        step(['upmax'], `${hi_k_old} > 親の hi ${hi_p_old} なので交換する。`, views());

                        if (getLo(p) > getHi(p)) {
                            const loP_old = getLo(p),
                                hiP_old = getHi(p);
                            [a[2 * p], a[2 * p + 1]] = [a[2 * p + 1], a[2 * p]];
                            step(['upmax'], `組の中で ${loP_old} > ${hiP_old} なので入れ替える。`, views());
                        }
                        k = p;
                        continue;
                    }
                    break;
                }

                cur = -1;
                activeSet.clear();
            } else if (q.kind === 'popmin') {
                if (a.length === 0) throw new Error('空のときは取り出せません');

                const minVal = a[0];
                ans.push(minVal);
                const lastVal = a.pop();
                if (a.length === 0) {
                    step(['popmin'], `popmin: 最小は ${minVal}。最後の値だったので、そのまま取り除く。`, views());
                } else {
                    cur = 0;
                    activeSet = new Set([0]);
                    a[0] = lastVal;
                    step(['popmin'], `popmin: 最小は ${minVal}。最後の値 ${lastVal} を根の lo に置く。`, views());

                    if (getLo(0) > getHi(0)) {
                        const lo0_old = getLo(0),
                            hi0_old = getHi(0);
                        const hiIdx0 = hiIndex(0);
                        [a[0], a[hiIdx0]] = [a[hiIdx0], a[0]];
                        step(['popmin'], `組の中で ${lo0_old} > ${hi0_old} なので入れ替える。`, views());
                    }

                    let k = 0;
                    while (true) {
                        let child = -1;
                        let bestLo = Infinity;
                        const cand = [2 * k + 1, 2 * k + 2];
                        for (const cp of cand) {
                            if (cp < Math.ceil(a.length / 2)) {
                                const lo = getLo(cp);
                                if (lo < bestLo) {
                                    bestLo = lo;
                                    child = cp;
                                }
                            }
                        }
                        if (child === -1) break;
                        if (bestLo < getLo(k)) {
                            const loK_old = getLo(k),
                                loC_old = getLo(child);
                            [a[2 * k], a[2 * child]] = [a[2 * child], a[2 * k]];
                            cur = k;
                            activeSet = new Set([k, child]);
                            step(['downmin'], `子の lo ${loC_old} < ${loK_old} なので交換する。`, views());

                            if (getLo(child) > getHi(child)) {
                                const loC = getLo(child),
                                    hiC = getHi(child);
                                const hiIdxChild = hiIndex(child);
                                [a[2 * child], a[hiIdxChild]] = [a[hiIdxChild], a[2 * child]];
                                step(['downmin'], `組の中で ${loC} > ${hiC} なので入れ替える。`, views());
                            }
                            k = child;
                            continue;
                        }
                        break;
                    }

                    cur = -1;
                    activeSet.clear();
                }
            } else if (q.kind === 'popmax') {
                if (a.length === 0) throw new Error('空のときは取り出せません');

                const maxPos = a.length === 1 ? 0 : 1;
                const maxVal = a[maxPos];
                ans.push(maxVal);
                const lastVal = a.pop();

                if (maxPos === a.length) {
                    step(['popmax'], `popmax: 最大は ${maxVal}。最後の値だったので、そのまま取り除く。`, views());
                } else {
                    cur = 0;
                    activeSet = new Set([0]);
                    const hiIdx0 = hiIndex(0);
                    a[hiIdx0] = lastVal;
                    step(['popmax'], `popmax: 最大は ${maxVal}。最後の値 ${lastVal} を根の hi に置く。`, views());

                    if (getLo(0) > getHi(0)) {
                        const lo0_old = getLo(0),
                            hi0_old = getHi(0);
                        [a[0], a[hiIdx0]] = [a[hiIdx0], a[0]];
                        step(['popmax'], `組の中で ${lo0_old} > ${hi0_old} なので入れ替える。`, views());
                    }

                    let k = 0;
                    while (true) {
                        let child = -1;
                        let bestHi = -Infinity;
                        const cand = [2 * k + 1, 2 * k + 2];
                        for (const cp of cand) {
                            if (cp < Math.ceil(a.length / 2)) {
                                const hi = getHi(cp);
                                if (hi > bestHi) {
                                    bestHi = hi;
                                    child = cp;
                                }
                            }
                        }
                        if (child === -1) break;
                        if (bestHi > getHi(k)) {
                            const hiK_old = getHi(k),
                                hiC_old = getHi(child);
                            const hiIdxK = hiIndex(k);
                            const hiIdxChild = hiIndex(child);
                            [a[hiIdxK], a[hiIdxChild]] = [a[hiIdxChild], a[hiIdxK]];
                            cur = k;
                            activeSet = new Set([k, child]);
                            step(['downmax'], `子の hi ${hiC_old} > ${hiK_old} なので交換する。`, views());

                            if (getLo(child) > getHi(child)) {
                                const loC = getLo(child),
                                    hiC = getHi(child);
                                const hiIdxChild = hiIndex(child);
                                [a[2 * child], a[hiIdxChild]] = [a[hiIdxChild], a[2 * child]];
                                step(['downmax'], `組の中で ${loC} > ${hiC} なので入れ替える。`, views());
                            }
                            k = child;
                            continue;
                        }
                        break;
                    }

                    cur = -1;
                    activeSet.clear();
                }
            }
        }

        step([], '全部の操作が終わった。', views());
        return ans;
    },
});
