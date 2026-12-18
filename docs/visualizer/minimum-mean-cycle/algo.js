Viz.define({
    inputHelp: '1 行目に「頂点数 辺数」、続けて有向辺「u v 重み」を 1 行ずつ (0-indexed、重みは -9〜9、u = v の辺は長さ 1 の閉路)。',
    presets: [
        {
            name: '基本の例',
            text: '4 6\n0 1 2\n1 2 3\n2 0 1\n1 3 -1\n3 1 4\n2 3 5',
        },
        {
            name: '負の閉路',
            text: '3 4\n0 1 -2\n1 2 1\n2 0 -2\n1 0 3',
        },
        {
            name: '自己ループだけ',
            text: '3 3\n0 1 1\n1 1 4\n1 2 0',
        },
        {
            name: '閉路がない',
            text: '3 2\n0 1 1\n1 2 2',
        },
    ],
    random() {
        return Viz.randomGraph({ n: 4, m: 6, weighted: true, minW: -5, maxW: 9 });
    },
    parse(text) {
        return Viz.parseGraph(text, {
            maxN: 6,
            maxM: 12,
            weighted: true,
            minW: -9,
            maxW: 9,
            loops: true,
        });
    },
    run({ n, edges }, step) {
        const revAdj = Array.from({ length: n }, () => []);
        edges.forEach(e => revAdj[e.v].push({ u: e.u, w: e.w }));

        const INF = Number.POSITIVE_INFINITY;
        const dp = Array.from({ length: n + 1 }, () => Array(n).fill(INF));
        dp[0].fill(0);

        // variables for view rendering
        let activeRow = 0;          // current k value that has just been computed
        let ratioActiveK = null;    // k that maximises ratio in current ratio step
        let ratioV = null;          // vertex being processed in ratio step
        let curNode = -1;           // node highlighted as current
        const items = Array(n).fill(null); // list view items

        // Helper: reduce fraction p/q to string
        function gcd(a, b) {
            a = Math.abs(a);
            while (b) [a, b] = [b, a % b];
            return a;
        }
        function reduceFraction(p, q) {
            const g = gcd(p, q);
            const num = p / g;
            const den = q / g;
            return den === 1 ? `${num}` : `${num}/${den}`;
        }

        // Build views from current state
        function views() {
            // graph view
            const nodes = [];
            for (let v = 0; v < n; v++) {
                const val = dp[activeRow][v];
                const subVal = val === INF ? '∞' : `${val}`;
                nodes.push({
                    label: v,
                    sub: subVal,
                    state: curNode === v ? 'cur' : '',
                    group: 0,
                });
            }
            const edgesView = edges.map(e => ({ u: e.u, v: e.v, label: e.w, state: '' }));

            // table view
            const rows = [];
            for (let kk = 0; kk <= n; kk++) {
                const cells = [];
                for (let vtx = 0; vtx < n; vtx++) {
                    if (kk > activeRow) {
                        cells.push(null);
                        continue;
                    }
                    const val = dp[kk][vtx];
                    const cellVal = val === INF ? '∞' : `${val}`;
                    let state = null;
                    if (ratioV !== null && vtx === ratioV) {
                        state = (kk === ratioActiveK) ? 'active' : 'range';
                    } else if (ratioV === null && kk === activeRow) {
                        state = 'active';
                    }
                    if (state) {
                        cells.push({ v: cellVal, state });
                    } else {
                        cells.push(cellVal);
                    }
                }
                rows.push({ name: `k=${kk}`, cells });
            }

            // list view
            const listView = {
                type: 'list',
                name: '各頂点の値',
                items,
                vertical: true,
            };

            return [
                { type: 'graph', name: 'グラフ', directed: true, nodes, edges: edgesView },
                { type: 'table', name: 'd_k(v): ちょうど k 本で v に着く最小の重み', head: [...Array(n).keys()], rows },
                listView,
            ];
        }

        // initial step
        step(['init'], 'k = 0: どの頂点も d_0 = 0 (どこから始めてもよい)。', views());

        // DP for k = 1..n
        for (let k = 1; k <= n; k++) {
            for (let v = 0; v < n; v++) {
                let best = INF;
                revAdj[v].forEach(pred => {
                    const cand = dp[k - 1][pred.u] + pred.w;
                    if (cand < best) best = cand;
                });
                dp[k][v] = best;
            }
            activeRow = k;
            curNode = -1;
            step(['step'], `k = ${k}: 辺を 1 本延ばして、d_${k}(v) = min(d_${k - 1}(u) + w)。`, views());
        }

        // ratio steps per vertex
        let answerNum = null;
        let answerDen = null;
        for (let v = 0; v < n; v++) {
            const dN = dp[n][v];
            ratioV = v;
            curNode = v;
            if (dN === INF) {
                ratioActiveK = null;
                items[v] = `${v}: なし`;
                step(['ratio'], `頂点 ${v}: d_${n}(${v}) が ∞ なので除く。`, views());
                continue;
            }
            let bestK = null;
            let bestNum = null;
            let bestDen = null;
            for (let k = 0; k < n; k++) {
                const dK = dp[k][v];
                if (dK === INF) continue;
                const num = dN - dK;
                const den = n - k;
                if (bestNum === null || num * bestDen > bestNum * den ||
                    (num * bestDen === bestNum * den && k < bestK)) {
                    bestK = k;
                    bestNum = num;
                    bestDen = den;
                }
            }
            ratioActiveK = bestK;
            const frac = reduceFraction(bestNum, bestDen);
            items[v] = `${v}: ${frac}`;
            step(['ratio'], `頂点 ${v}: (${dN} − d_${bestK}(${v})) / (${n} − ${bestK}) の最大は k = ${bestK} のときの ${frac}。`, views());

            // update answer
            if (answerNum === null || bestNum * answerDen < answerNum * bestDen) {
                answerNum = bestNum;
                answerDen = bestDen;
            }
        }

        // end step
        if (answerNum === null) {
            step(['end'], '閉路がない。', views());
            return null;
        } else {
            const ansStr = reduceFraction(answerNum, answerDen);
            step(['end'], `閉路の平均の最小値は ${ansStr}。`, views());
            return ansStr;
        }
    },
});
