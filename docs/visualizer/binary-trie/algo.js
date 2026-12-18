Viz.define({
    inputHelp: '操作を 1 行ずつ: 「add x」は追加、「del x」は削除、「min x」は x との XOR が最小の要素を答える (x は 0〜15、同じ数は 1 つまで)。',
    presets: [
        {
            name: '基本の例',
            text:
                'add 5\n' +
                'add 12\n' +
                'add 3\n' +
                'add 14\n' +
                'min 6\n' +
                'min 9\n' +
                'del 5\n' +
                'min 6',
        },
        {
            name: '近い数',
            text:
                'add 8\n' +
                'add 9\n' +
                'add 10\n' +
                'min 11\n' +
                'min 0\n' +
                'del 10\n' +
                'min 11',
        },
        {
            name: '遠い数しかない',
            text:
                'add 0\n' +
                'add 1\n' +
                'min 15\n' +
                'add 15\n' +
                'min 14',
        },
    ],
    random() {
        const set = new Set();
        const ops = [];
        for (let i = 0; i < 3; ++i) {
            let x = Viz.rand(0, 15);
            while (set.has(x)) x = Viz.rand(0, 15);
            ops.push(`add ${x}`);
            set.add(x);
        }
        for (let i = 3; i < 9; ++i) {
            let kind;
            if (set.size === 0) {
                kind = 'add';
            } else if (set.size < 5) {
                const r = Viz.rand(0, 2);
                if (r === 0) kind = 'add';
                else if (r === 1) kind = 'del';
                else kind = 'min';
            } else {
                const r = Viz.rand(0, 1);
                if (r === 0) kind = 'del';
                else kind = 'min';
            }
            let x;
            if (kind === 'add') {
                do { x = Viz.rand(0, 15); } while (set.has(x));
                set.add(x);
            } else if (kind === 'del') {
                const arr = Array.from(set);
                x = arr[Viz.rand(0, arr.length - 1)];
                set.delete(x);
            } else {
                const arr = Array.from(set);
                x = arr[Viz.rand(0, arr.length - 1)];
            }
            ops.push(`${kind} ${x}`);
        }
        return ops.join('\n');
    },
    parse(text) {
        const { queries } = Viz.parseQueries(text, {
            forms: ['add x', 'del x', 'min x'],
            array: false,
            maxQ: 12,
        });
        for (const q of queries) {
            const x = q.args[0];
            if (x < 0 || x > 15) Viz.fail(`x は 0〜15 にしてください`);
        }
        return { queries };
    },
    run({ queries }, step) {
        const N = 16;
        const TOTAL_NODES = 31;
        const leafStart = 15;

        const counts = Array(TOTAL_NODES).fill(0);
        const present = Array(N).fill(false);
        const foundLeaves = [];
        let curNode = -1;
        let currentPath = [];

        const bitsStr = x => x.toString(2).padStart(4, '0');

        function leafNum(node) {
            return node - leafStart;
        }

        function views() {
            const nodes = Array(TOTAL_NODES).fill(null).map((_, i) => {
                const stateParts = [];
                if (counts[i] === 0) {
                    stateParts.push('off');
                } else {
                    if (foundLeaves.includes(i)) {
                        stateParts.push('done');
                    } else if (i === curNode) {
                        stateParts.push('cur', 'active');
                    } else {
                        stateParts.push('active');
                    }
                }
                const edgeState = currentPath.includes(i) && i > 0 ? 'now' : '';
                const edgeLabel = i > 0 ? (i % 2 === 1 ? '0' : '1') : undefined;
                let label;
                if (counts[i] === 0) {
                    label = '';
                } else if (i >= leafStart) {
                    label = leafNum(i).toString();
                } else {
                    label = counts[i].toString();
                }
                return {
                    parent: i === 0 ? -1 : Math.floor((i - 1) / 2),
                    label,
                    sub: null,
                    state: stateParts.join(' '),
                    group: undefined,
                    edgeLabel,
                    edgeState,
                };
            });
            const tree = { type: 'tree', name: 'Binary Trie (4 桁)', nodes, links: [] };

            const setItems = Array.from({ length: N }, (_, i) => (present[i] ? i : null))
                .filter(v => v !== null)
                .sort((a, b) => a - b);
            const setList = {
                type: 'list',
                name: '集合',
                items: setItems,
                vertical: true,
            };

            const answerItems = foundLeaves.map(idx => {
                const y = leafNum(idx);
                return { v: `${y}`, state: 'done', group: 0 };
            });
            const answerList = {
                type: 'list',
                name: '答え',
                items: answerItems,
                vertical: true,
            };

            return [tree, setList, answerList];
        }

        step([], '集合は空。', views());

        const results = [];

        for (const q of queries) {
            const kind = q.kind;
            const x = q.args[0];
            const bits = bitsStr(x);

            if (kind === 'add') {
                if (present[x]) Viz.fail(`${x} はもう入っています`);
                present[x] = true;
                let node = 0;
                const path = [node];
                for (let i = 0; i < 4; ++i) {
                    const d = (x >> (3 - i)) & 1;
                    node = node * 2 + 1 + d;
                    path.push(node);
                }
                for (const n of path) counts[n] += 1;
                curNode = path[path.length - 1];
                currentPath = path;
                step(
                    ['walk', 'count'],
                    `${x} = ${bits} を追加する。通った頂点の個数を 1 増やす。`,
                    views()
                );
            } else if (kind === 'del') {
                if (!present[x]) Viz.fail(`${x} は入っていません`);
                present[x] = false;
                let node = 0;
                const path = [node];
                for (let i = 0; i < 4; ++i) {
                    const d = (x >> (3 - i)) & 1;
                    node = node * 2 + 1 + d;
                    path.push(node);
                }
                for (const n of path) counts[n] -= 1;
                curNode = path[path.length - 1];
                currentPath = path;
                step(
                    ['walk', 'count'],
                    `${x} = ${bits} を削除する。通った頂点の個数を 1 減らす。`,
                    views()
                );
            } else if (kind === 'min') {
                if (!present.some(Boolean)) Viz.fail('集合が空のときは min を使えません');
                let node = 0;
                currentPath = [node];
                for (let i = 0; i < 4; ++i) {
                    const d = (x >> (3 - i)) & 1;
                    const same = node * 2 + 1 + d;
                    const alt = node * 2 + 1 + (1 - d);
                    if (counts[same] > 0) {
                        step(
                            ['good'],
                            `${x} = ${bits} の上から ${i + 1} 桁目は ${d}。同じ ${d} の子に数があるので進む。`,
                            views()
                        );
                        node = same;
                    } else {
                        step(
                            ['other'],
                            `${x} = ${bits} の上から ${i + 1} 桁目は ${d}。${d} の子には数がないので、${1 - d} の子へ進む。`,
                            views()
                        );
                        node = alt;
                    }
                    currentPath.push(node);
                    curNode = node;
                }
                const y = leafNum(node);
                foundLeaves.push(node);
                const xorVal = x ^ y;
                results.push(xorVal);
                step(
                    ['ret'],
                    `着いた数は ${y}。${x} XOR ${y} = ${xorVal} が最小。`,
                    views()
                );
            }
        }

        step([], '全部の操作が終わった。', views());
        return results;
    },
});
