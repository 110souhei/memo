Viz.define({
    inputHelp: '円を「x y 半径」の形で 2 行書いてください / 中心は -10〜10、半径は 1〜8 にしてください / 同じ円だと接線が無数にあるので、違う円にしてください',
    presets: [
        {
            name: '離れている',
            text: '-5 -1 3\n6 2 2',
        },
        {
            name: '交わっている',
            text: '-2 0 4\n4 1 3',
        },
        {
            name: '外で接している',
            text: '-3 0 3\n2 0 2',
        },
        {
            name: '中に含む',
            text: '0 0 6\n1 1 2',
        },
    ],
    random() {
        while (true) {
            const x1 = Viz.rand(-8, 8);
            const y1 = Viz.rand(-8, 8);
            const r1 = Viz.rand(1, 5);
            const x2 = Viz.rand(-8, 8);
            const y2 = Viz.rand(-8, 8);
            const r2 = Viz.rand(1, 5);
            if (!(x1 === x2 && y1 === y2 && r1 === r2)) {
                return `${x1} ${y1} ${r1}\n${x2} ${y2} ${r2}`;
            }
        }
    },
    parse(text) {
        const lines = text.trim().split(/\r?\n/).filter(l => l.trim().length > 0);
        const errMsg = '円を「x y 半径」の形で 2 行書いてください / 中心は -10〜10、半径は 1〜8 にしてください / 同じ円だと接線が無数にあるので、違う円にしてください';
        if (lines.length !== 2) throw Viz.fail(errMsg);
        const circles = [];
        for (const ln of lines) {
            const parts = ln.trim().split(/\s+/);
            if (parts.length !== 3) throw Viz.fail(errMsg);
            const [x, y, r] = parts.map(Number);
            if (!Number.isInteger(x) || !Number.isInteger(y) || !Number.isInteger(r)) throw Viz.fail(errMsg);
            if (x < -10 || x > 10 || y < -10 || y > 10) throw Viz.fail('中心は -10〜10、半径は 1〜8 にしてください');
            if (r < 1 || r > 8) throw Viz.fail('中心は -10〜10、半径は 1〜8 にしてください');
            circles.push({ x, y, r });
        }
        const c1 = circles[0];
        const c2 = circles[1];
        if (c1.x === c2.x && c1.y === c2.y && c1.r === c2.r) throw Viz.fail('同じ円だと接線が無数にあるので、違う円にしてください');
        return { circles };
    },
    run({ circles }, step) {
        const [c1, c2] = circles;
        const { x: x1, y: y1, r: r1 } = c1;
        const { x: x2, y: y2, r: r2 } = c2;
        const dx = x2 - x1;
        const dy = y2 - y1;
        const D = dx * dx + dy * dy;

        const lines = []; // {p1x,p1y,p2x,p2y,group}
        let outerCnt = 0, innerCnt = 0;
        const rowVals = [
            [null, null, null, null], // outer
            [null, null, null, null], // inner
        ];
        let currentLineIdx = -1, finished = false;
        let activeKindIdx = null; // 0 for outer, 1 for inner

        // format number to 2 decimals, no trailing zeros, no -0
        function fmt(v) {
            let f = Math.round(v * 100) / 100;
            if (Object.is(f, -0)) f = 0;
            let s = f.toString();
            if (s.includes('.')) s = s.replace(/0+$/,'').replace(/\.$/,'');
            return s;
        }

        function views() {
            const circlesVis = [
                { x: x1, y: y1, r: r1, state: '', group: 0 },
                { x: x2, y: y2, r: r2, state: '', group: 0 },
            ];
            const points = [];
            // center points
            points.push({ x: x1, y: y1, state: 'cur', label: 'c1' });
            points.push({ x: x2, y: y2, state: 'cur', label: 'c2' });
            const linesVis = [];
            for (let i = 0; i < lines.length; i++) {
                const l = lines[i];
                const isNow = (!finished && i === currentLineIdx);
                const stateLine = isNow ? 'now' : 'done';
                const statePoint = isNow ? 'active' : 'done';
                linesVis.push({
                    from: l.from,
                    to: l.to,
                    state: stateLine,
                    group: l.group,
                });
                points.push(
                    {
                        x: l.p1x,
                        y: l.p1y,
                        state: statePoint,
                        group: l.group,
                        label: '',
                    },
                    {
                        x: l.p2x,
                        y: l.p2y,
                        state: statePoint,
                        group: l.group,
                        label: '',
                    }
                );
            }
            function cell(v, idx) {
                if (v === null) return null;
                if (activeKindIdx === idx) return { v, state: 'active' };
                return v;
            }
            return [
                {
                    type: 'plane',
                    name: '2 円と接線',
                    fitLines: true,
                    circles: circlesVis,
                    points,
                    lines: linesVis,
                },
                {
                    type: 'table',
                    name: '接線の本数',
                    head: ['h = r1 − s r2', 'h^2', 'D', '本数'],
                    rows: [
                        { name: '外接線 (s = +1)', cells: rowVals[0].map((v, i) => cell(v, 0)) },
                        { name: '内接線 (s = −1)', cells: rowVals[1].map((v, i) => cell(v, 1)) },
                    ],
                },
            ];
        }

        // init step
        step(['init'], `中心の差は d = (${dx}, ${dy})、D = ${D}。`, views());

        const kinds = [1, -1]; // 1 outer, -1 inner
        for (const s of kinds) {
            const h = r1 - s * r2;
            const h2 = h * h;
            const idx = s === 1 ? 0 : 1;
            activeKindIdx = idx;
            currentLineIdx = -1;
            let relation;
            let numLines;
            if (D === 0 || h2 > D) {
                relation = 'より大きいので 0 本';
                numLines = 0;
            } else if (h2 === D) {
                relation = 'と等しいので 1 本';
                numLines = 1;
            } else {
                relation = 'より小さいので 2 本';
                numLines = 2;
            }
            rowVals[idx] = [h, h2, D, numLines];
            step(['kind'], `${s === 1 ? '外接線' : '内接線'}: h = ${h}、h^2 = ${h2}。D = ${D} ${relation}。`, views());

            if (D === 0 || h2 > D) continue;
            const k = Math.sqrt(D - h2);
            const signs = (h2 === D) ? [1] : [1, -1];
            for (const sign of signs) {
                const nx = (dx * h - sign * dy * k) / D;
                const ny = (dy * h + sign * dx * k) / D;
                const p1x = x1 + r1 * nx;
                const p1y = y1 + r1 * ny;
                const p2x = x2 + s * r2 * nx;
                const p2y = y2 + s * r2 * ny;
                const group = s === 1 ? 0 : 1;
                if (s === 1) outerCnt++; else innerCnt++;
                // 接点の外側まで 3 ずつ延ばして描く
                const along = (nx * p1y - ny * p1x) <= (nx * p2y - ny * p2x) ? 3 : -3;
                const from = [p1x + ny * along, p1y - nx * along], to = [p2x - ny * along, p2y + nx * along];
                lines.push({ p1x, p1y, p2x, p2y, group, from, to });
                currentLineIdx = lines.length - 1;
                finished = false;
                if (h2 === D) {
                    step(['line'], `n = (${fmt(nx)}, ${fmt(ny)})。接点は 2 円が接する点 (${fmt(p1x)}, ${fmt(p1y)})。`, views());
                } else {
                    step(['line'], `n = (${fmt(nx)}, ${fmt(ny)})。接点は (${fmt(p1x)}, ${fmt(p1y)}) と (${fmt(p2x)}, ${fmt(p2y)})。`, views());
                }
            }
        }

        finished = true;
        activeKindIdx = null;
        currentLineIdx = -1;
        step(['end'], `共通接線は ${outerCnt + innerCnt} 本 (外接線 ${outerCnt} 本、内接線 ${innerCnt} 本)。`, views());

        return {
            outer: outerCnt,
            inner: innerCnt,
            lines: lines.map(l => [l.p1x, l.p1y, l.p2x, l.p2y]),
        };
    },
});
