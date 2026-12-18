// docs/visualizer/nimber/algo.js
// Nimber product visualizer

Viz.define({
    inputHelp: '「a b」を 1 行に (どちらも 0〜255)。',
    presets: [
        { name: '基本の例', text: '6 11' },
        { name: 'F どうし', text: '4 4' },
        { name: '8 ビット', text: '25 18' },
        { name: '小さい数', text: '3 2' },
    ],
    random() {
        const a1 = Viz.rand(2, 15);
        const b1 = Viz.rand(2, 15);
        let a = a1, b = b1;
        if (Viz.rand(0, 3) === 0) {
            if (Viz.rand(0, 1) === 0) a = Viz.rand(16, 255);
            else b = Viz.rand(16, 255);
        }
        return `${a} ${b}`;
    },
    parse(text) {
        const t = Viz.intLines(text, '「a b」を 1 行に書いてください (どちらも 0〜255)');
        if (t.length !== 1 || t[0].length !== 2 || t[0].some(v => v < 0 || v > 255)) Viz.fail('「a b」を 1 行に書いてください (どちらも 0〜255)');
        return { a: t[0][0], b: t[0][1] };
    },

    run({ a, b }, step) {
        const nodes = [], stack = [];
        const keys = ['a', 'b', 'F', 'a1', 'a0', 'b1', 'b0', 'x', 'y', 'z', 'w', 'value'];
        const views = () => [
            { type: 'tree', name: 'ニムの積の再帰', nodes: nodes.map(o => ({ parent: o.parent, label: `${o.a}⊗${o.b}`, sub: o.value === undefined ? '' : `=${o.value}`, state: o.value !== undefined ? (stack[stack.length - 1] === o ? 'done cur' : 'done') : stack[stack.length - 1] === o ? 'active' : 'range' })) },
            { type: 'table', name: 'いまの積 (外側から順に)', head: ['a', 'b', 'F', 'a1', 'a0', 'b1', 'b0', 'x', 'y', 'z', 'w', '値'], rows: stack.map((o, d) => ({ name: `深さ ${d}`, cells: keys.map(k => o[k] === undefined ? null : o[k]) })) },
        ];
        const mul = (a, b, parent, role) => {
            const id = nodes.length, o = { a, b, parent };
            nodes.push(o);
            stack.push(o);
            const keysOf = k => role ? [k, role] : [k];
            if (a <= 1 || b <= 1) {
                o.value = a * b;
                step(keysOf('base'), `${a}⊗${b} は普通の積で ${a * b}。`, views());
            } else {
                const F = [16, 4, 2].find(f => f <= Math.max(a, b)), hi = v => Math.floor(v / F), lo = v => v % F;
                Object.assign(o, { F, a1: hi(a), a0: lo(a), b1: hi(b), b0: lo(b) });
                step(keysOf('split'), `${a}⊗${b}: F = ${F} で、${a} = ${o.a1}×${F} ⊕ ${o.a0}、${b} = ${o.b1}×${F} ⊕ ${o.b0}。`, views());
                o.x = mul(o.a0, o.b0, id, 'low');
                o.y = mul(o.a1, o.b1, id, 'high');
                o.z = mul(o.a1 ^ o.a0, o.b1 ^ o.b0, id, 'cross');
                o.w = mul(o.y, F / 2, id, 'half');
                const up = o.z ^ o.x, down = o.x ^ o.w;
                o.value = up * F + down;
                step(['join'], `${a}⊗${b}: 上の半分は ${o.z}⊕${o.x} = ${up}、下の半分は ${o.x}⊕${o.w} = ${down}。値は ${o.value}。`, views());
            }
            if (parent >= 0) stack.pop();
            return o.value;
        };
        return mul(a, b, -1, '');
    },
});
