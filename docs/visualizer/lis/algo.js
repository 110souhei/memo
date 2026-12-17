Viz.define({
    inputHelp: '数列を空白で区切って書く (1〜30 の整数、16 個まで)。',
    presets: [
        { name: '基本の例', text: '5 1 8 3 4 9 2 6 7' },
        { name: 'ずっと減る', text: '9 7 5 3 1' },
        { name: '同じ値を含む', text: '2 2 5 3 3 7 5 7' },
        { name: '大きな置き換え', text: '10 20 30 1 2 3 4' },
    ],
    random() { return Viz.randomArray(10, 1, 20); },
    parse(text) { return Viz.parseArray(text, { min:1, max:16, lo:1, hi:30 }); },
    run(input, step) {
        const A = input, n = A.length;
        let L = [], tailIndex = [], prevIdxArr = Array(n).fill(null);
        let curIndex = -1; // current index being processed

        // Build consistent views for each step
        function views(highIdx = null, doneSet = null) {
            const isFinal = !!doneSet;
            const barVals = A.map((v, idx) => {
                let state = '';
                if (isFinal) {
                    if (doneSet.has(idx)) { state = 'done'; }
                    else { state = 'off'; }
                } else {
                    if (idx < curIndex) {
                        if (tailIndex.includes(idx)) state = 'active';
                        else state = 'off';
                    } else if (idx === curIndex) {
                        state = 'cur';
                    }
                }
                return { v, label: idx, state, group: isFinal && doneSet.has(idx) ? 0 : undefined };
            });

            const headL = Array.from({length:n}, (_,i)=>i);

            const Lrow = Array.from({length:n}, (_,pos)=> {
                if (pos < L.length) {
                    const cell = { v: L[pos] };
                    if (pos === highIdx) cell.state = 'range';
                    return cell;
                } else {
                    return null;
                }
            });

            const tailRow = Array.from({length:n}, (_,pos)=> {
                if (pos < tailIndex.length) return { v: tailIndex[pos] };
                else return null;
            });

            const prevRow = prevIdxArr.map(p => ({ v: p }));

            return [
                { type: 'bars', name: '数列 A', values: barVals },
                { type: 'table', name: 'L', head: headL, rows: [
                    { name: 'L', cells: Lrow },
                    { name: '添字', cells: tailRow }
                ]},
                { type: 'table', name: '1 つ前の要素の添字', head: headL, rows: [
                    { name: 'prev', cells: prevRow }
                ]}
            ];
        }

        step(['init'], 'L は空。', views());

        for (let i = 0; i < n; ++i) {
            const x = A[i];
            curIndex = i;
            let p = 0;
            while (p < L.length && L[p] < x) p++;

            // Find step before any change
            const msgFind = (p < L.length)
                ? `A[${i}] = ${x}。L で ${x} 以上の最初の位置は ${p}。`
                : `A[${i}] = ${x}。L に ${x} 以上の値はない。`;
            step(['read','find'], msgFind, views(p));

            const prevIdx = p > 0 ? tailIndex[p - 1] : null;

            if (p === L.length) {
                L.push(x);
                tailIndex.push(i);
                prevIdxArr[i] = prevIdx ?? '-'; // '-' は「1 つ前はない」
                const msgAppend = `L の末尾に ${x} を加える。長さ ${L.length} の増加部分列ができた。`;
                step(['append','prev'], msgAppend, views());
            } else {
                const oldVal = L[p];
                L[p] = x;
                tailIndex[p] = i;
                prevIdxArr[i] = prevIdx ?? '-'; // '-' は「1 つ前はない」
                const msgReplace = (oldVal === x)
                    ? `L[${p}] はすでに ${x} なので、値は変わらない。`
                    : `L[${p}] を ${oldVal} から ${x} に置き換える。長さ ${p+1} の列を、より小さい値で終われる。`;
                step(['replace','prev'], msgReplace, views());
            }
        }

        // Reconstruct LIS
        const lisIndices = [];
        let idx = tailIndex[L.length - 1];
        while (idx !== null && idx !== '-') {
            lisIndices.push(idx);
            idx = prevIdxArr[idx];
        }
        lisIndices.reverse();
        const lisVals = lisIndices.map(i => A[i]);

        const doneSet = new Set(lisIndices);
        step(['end'], `L の長さは ${L.length}。1 つ前を逆にたどると、LIS は ${lisVals.join(', ')}。`, views(null, doneSet));
        return L.length;
    },
});
