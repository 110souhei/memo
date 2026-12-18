Viz.define({
    inputHelp: 'f の係数を低い次数から順に (1〜12 個、0〜96、最初は 0 以外)。97 で割った余りで計算する。',
    presets: [
        {
            name: '1 − x − x²',
            text: '1 96 96 0 0 0 0 0 0 0 0 0'
        },
        {
            name: '基本の例',
            text: '3 1 4 1 5 9 2 6'
        },
        {
            name: '1 − x',
            text: '1 96 0 0 0 0 0'
        }
    ],
    random() {
        const arrStr = Viz.randomArray(8, 0, 96);
        const arr = arrStr.split(' ').map(v => parseInt(v, 10));
        if (arr[0] === 0) arr[0] = Viz.rand(1, 96);
        return arr.join(' ');
    },
    parse(text) {
        const f = Viz.parseArray(text, { min: 1, max: 12, lo: 0, hi: 96 });
        if (f[0] === 0) Viz.fail('最初の係数は 0 以外にしてください');
        return f;
    },

    run(f, step) {
        const P = 97, N = f.length, idx = f.map((_, i) => i);
        const g = Array(N).fill(null), sizes = [];
        let fg = null, two = null, m = 0, M = 0, phase = '';
        const row = (name, a, state) => ({ name, cells: idx.map(i => !a || a[i] === null || a[i] === undefined ? null : { v: a[i], state: state(i) }) });
        const views = () => [
            { type: 'table', name: '係数 (mod 97)', head: idx.map(i => `x^${i}`), rows: [
                row('f', f, () => ''),
                row('g', g, i => i < m ? 'done' : ''),
                row('f g', fg, i => phase !== 'mul' ? '' : i >= m && fg[i] ? 'range' : 'active'),
                row('2 − f g', two, () => phase === 'two' ? 'active' : ''),
            ] },
            { type: 'list', name: '正しい項の数', items: sizes },
        ];
        const mul = (a, b, k) => {
            const c = Array(k).fill(0);
            for (let i = 0; i < k; i++) for (let j = 0; i + j < k; j++) c[i + j] = (c[i + j] + (a[i] || 0) * (b[j] || 0)) % P;
            return c;
        };
        let inv = 1;
        while (inv * f[0] % P !== 1) inv++;
        g[0] = inv;
        m = 1;
        sizes.push(1);
        step(['init'], `f の定数項 ${f[0]} の逆元は ${inv}。g = ${inv} で、先頭 1 項が正しい。`, views());
        while (m < N) {
            M = Math.min(2 * m, N);
            fg = mul(f, g, M);
            two = null;
            phase = 'mul';
            step(['mul'], `f × g を ${M} 項まで求める。x^${m} 以上に${fg.some((v, i) => i >= m && v) ? '誤差が残っている' : 'は、たまたま誤差がない'}。`, views());
            two = fg.map((v, i) => ((i ? 0 : 2) - v + P) % P);
            phase = 'two';
            step(['two'], '2 − f g を求める。', views());
            mul(g, two, M).forEach((v, i) => { g[i] = v; });
            m = M;
            sizes.push(m);
            fg = two = null;
            phase = '';
            step(['next'], `g に掛けて、先頭 ${M} 項が正しくなった。`, views());
        }
        step(['end'], `先頭 ${N} 項がそろった。`, views());
        return g;
    },
});
