Viz.define({
    inputHelp: '頂点 1, 2, 3, ... の親を順に 1 行に書く (根は 0、親は自分より小さい番号、15 頂点まで)。',
    presets: [
        {
            name: '基本の例',
            text: '0 0 0 1 1 2 3 3 6 6',
        },
        {
            name: '左右対称',
            text: '0 0 1 1 2 2',
        },
        {
            name: '一本道と枝',
            text: '0 1 2 0 4 4',
        },
    ],
    random() {
        const n = 10;
        return Array.from({ length: n }, (_, j) => Viz.rand(Math.max(0, j - 3), j)).join(' ');
    },
    parse(text) {
        const arr = Viz.parseArray(text, { min: 1, max: 14, lo: 0, hi: 13 });
        const parent = [-1, ...arr];
        for (let i = 1; i < parent.length; i++) {
            if (parent[i] >= i) {
                Viz.fail(`頂点 ${i} の親は ${i} より小さい番号にしてください`);
            }
        }
        return { parent };
    },
    run({ parent }, step) {
        const n = parent.length;
        const children = Array.from({ length: n }, () => []);
        for (let i = 1; i < n; i++) {
            children[parent[i]].push(i);
        }

        // shapeId[v] : shape id (0,1,2,...) assigned during traversal
        const shapeId = Array(n).fill(undefined);
        const map = new Map(); // key string -> shape id
        let nextId = 0;
        const entries = []; // { key: string, id: number }
        let cur = -1;
        let curKeyString = '';

        function views() {
            const nodes = Array.from({ length: n }, (_, v) => {
                const s = shapeId[v];
                const st = (s !== undefined ? 'done' : '') + (v === cur ? ' cur' : '');
                return {
                    parent: parent[v],
                    label: v,
                    sub: s !== undefined ? s : '',
                    state: st,
                    group: s !== undefined ? s % 8 : 0,
                };
            });
            return [
                {
                    type: 'tree',
                    name: '木 (下の数字は形の番号)',
                    nodes,
                },
                {
                    type: 'list',
                    name: '表',
                    items: entries.map(({ key, id }) => ({
                        v: `${key} → ${id}`,
                        state: curKeyString === key ? 'active' : '',
                        group: id % 8,
                    })),
                },
                {
                    type: 'list',
                    name: '子の番号の並び',
                    items: [curKeyString],
                },
            ];
        }

        step(['init'], '表は空。番号の大きい頂点から見る。', views());

        for (let v = n - 1; v >= 0; v--) {
            const childIds = children[v].map(c => shapeId[c]);
            childIds.sort((a, b) => a - b);
            const keyStr = '[' + childIds.join(', ') + ']';
            curKeyString = keyStr;
            let id;
            if (map.has(keyStr)) {
                id = map.get(keyStr);
                shapeId[v] = id;
                cur = v;
                step(['order', 'key', 'get'],
                    `頂点 ${v}: 子の番号を並べると [${childIds.join(', ')}]。表にあるので、番号は ${id}。`,
                    views());
            } else {
                id = nextId++;
                map.set(keyStr, id);
                entries.push({ key: keyStr, id });
                shapeId[v] = id;
                cur = v;
                step(['order', 'key', 'new'],
                    `頂点 ${v}: 子の番号を並べると [${childIds.join(', ')}]。表にないので、新しい番号 ${id} をつける。`,
                    views());
            }
        }

        // Convert shape ids to minimal vertex indices
        const minIndex = Array(nextId).fill(Infinity);
        for (let v = 0; v < n; v++) {
            const id = shapeId[v];
            if (v < minIndex[id]) minIndex[id] = v;
        }
        const finalShape = shapeId.map(id => minIndex[id]);

        cur = -1;
        step(['end'], `部分木の形は ${map.size} 種類。`, views());
        return finalShape;
    },
});
