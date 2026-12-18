// 素因数分解: [素数 p, p^q] の列
function primePowers(m) {
    const res = [];
    for (let p = 2; m > 1; p++) {
        let pq = 1;
        while (m % p === 0) { m /= p; pq *= p; }
        if (pq > 1) res.push([p, pq]);
    }
    return res;
}

Viz.define({
    inputHelp: '「n k m」を 1 行に (n は 60 まで、m は 1000 まで。m の素数のべきはどれも 25 以下)。',
    presets: [
        { name: '基本の例', text: '20 8 72' },
        { name: 'm = 100', text: '50 13 100' },
        { name: '素数のべき', text: '30 11 25' },
        { name: '0 になる', text: '16 5 12' },
    ],
    random() {
        const n = Viz.rand(15, 60);
        const k = Viz.rand(1, n - 1);
        const ms = [12, 18, 24, 36, 45, 60, 72, 75, 90, 100];
        const m = ms[Viz.rand(0, ms.length - 1)];
        return `${n} ${k} ${m}`;
    },
    parse(text) {
        const a = Viz.intLines(text, '「n k m」を 1 行に書いてください');
        if (a.length !== 1 || a[0].length !== 3) Viz.fail('「n k m」を 1 行に書いてください');
        const [n, k, m] = a[0];
        if (k < 0 || k > n || n > 60) Viz.fail('0 ≦ k ≦ n ≦ 60 にしてください');
        const big = m >= 2 && m <= 1000 && primePowers(m).some(([, pq]) => pq > 25);
        if (m < 2 || m > 1000 || big) Viz.fail('m は 2〜1000 で、素因数分解したときの p^q がどれも 25 以下の数にしてください');
        return { n, k, m };
    },

    run({ n, k, m }, step) {
        const pp = primePowers(m), head = Array.from({ length: Math.max(...pp.map(x => x[1])) }, (_, i) => i);
        const f = pp.map(() => null), rest = [];
        let mark = {}, levels = [], active = -1;
        const views = () => [
            { type: 'table', name: 'f (p の倍数を飛ばした積)', head, rows: pp.map(([, pq], t) => ({ name: `mod ${pq}`, cells: head.map(i => f[t] && i < pq ? { v: f[t][i], state: mark[t + ',' + i] || '' } : null) })) },
            { type: 'table', name: '段', head: ['n', 'k', 'n − k', '残りの比', 'e'], rows: levels.map((r, i) => ({ name: `${i + 1} 回目`, cells: r.map(v => ({ v, state: i === active ? 'active' : '' })) })) },
            { type: 'list', name: '余り', vertical: true, items: rest.map((v, t) => `mod ${pp[t][1]}: ${v}`) },
        ];
        step(['factor'], pp.length > 1 ? `${m} = ${pp.map(x => x[1]).join(' × ')} に分ける。` : `${m} は素数のべきなので、分けなくてよい。`, views());
        pp.forEach(([p, pq], t) => {
            const g = f[t] = [1];
            for (let i = 1; i < pq; i++) g.push(i % p ? g[i - 1] * i % pq : g[i - 1]);
            mark = {};
            g.forEach((_, i) => { mark[t + ',' + i] = 'active'; });
            levels = [];
            active = -1;
            step(['table'], `mod ${pq}: ${p} の倍数を飛ばした積を表にする。`, views());
            const pow = (b, e) => { let r = 1 % pq; while (e-- > 0) r = r * b % pq; return r; };
            const part = x => pow(g[pq - 1], Math.floor(x / pq)) * g[x % pq] % pq;
            const inverse = x => { let y = 1; while (x * y % pq !== 1) y++; return y; };
            let [a, b, c] = [n, k, n - k], ratio = 1, e = 0;
            while (a > 0) {
                ratio = ratio * part(a) % pq * inverse(part(b)) % pq * inverse(part(c)) % pq;
                mark = { [t + ',' + b % pq]: 'range', [t + ',' + c % pq]: 'range', [t + ',' + a % pq]: 'done' };
                const d = [a, b, c];
                [a, b, c] = d.map(x => Math.floor(x / p));
                e += a - b - c;
                levels.push([...d, ratio, e]);
                active = levels.length - 1;
                step(['level'], `${d[0]}、${d[1]}、${d[2]} について f の値を使い、比は ${ratio}。${p} は合計 ${e} 個。`, views());
            }
            rest.push(pow(p, e) * ratio % pq);
            mark = {};
            active = -1;
            step(['value'], `mod ${pq} では ${p}^${e} × ${ratio} = ${rest[t]}。`, views());
        });
        let ans = 0;
        while (pp.some(([, pq], t) => ans % pq !== rest[t])) ans++;
        step(['crt'], `${pp.length > 1 ? '余りを合わせて、' : ''}C(${n}, ${k}) mod ${m} = ${ans}。`, views());
        return ans;
    },
});
