Viz.define({
    inputHelp: '凸多角形の頂点「x y」を反時計回りに 1 行ずつ (3〜10 個、0〜20)。',
    presets: [
        {
            name: '基本の例',
            text: '2 3\n13 1\n19 8\n16 16\n6 18\n1 11',
        },
        {
            name: '三角形',
            text: '1 1\n19 1\n1 14',
        },
        {
            name: '細長い',
            text: '0 8\n18 5\n20 8\n2 11',
        },
    ],

    random() {
        // generate 9 random distinct points in [0,20]
        const set = new Set();
        while (set.size < 9) set.add(JSON.stringify([Viz.rand(0, 20), Viz.rand(0, 20)]));
        const pts = [...set].map(JSON.parse);
        // convex hull CCW
        pts.sort((a, b) => a[0] - b[0] || a[1] - b[1]);
        const cross = (o, a, b) => (a[0] - o[0]) * (b[1] - o[1]) - (a[1] - o[1]) * (b[0] - o[0]);
        const lower = [];
        for (const p of pts) {
            while (lower.length >= 2 && cross(lower[lower.length - 2], lower[lower.length - 1], p) <= 0) lower.pop();
            lower.push(p);
        }
        const upper = [];
        for (let i = pts.length - 1; i >= 0; i--) {
            const p = pts[i];
            while (upper.length >= 2 && cross(upper[upper.length - 2], upper[upper.length - 1], p) <= 0) upper.pop();
            upper.push(p);
        }
        const hull = lower.slice(0, -1).concat(upper.slice(0, -1));
        if (hull.length < 4) return this.random(); // retry if not enough
        return hull.map(p => `${p[0]} ${p[1]}`).join('\n');
    },

    parse(text) {
        const pts = Viz.parsePoints(text, { min: 3, max: 10, lo: 0, hi: 20 });
        const cross = (a, b, c) => (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]);
        for (let i = 0; i < pts.length; i++) {
            const a = pts[i];
            const b = pts[(i + 1) % pts.length];
            const c = pts[(i + 2) % pts.length];
            if (cross(a, b, c) <= 0)
                Viz.fail('頂点は、反時計回りの狭義の凸多角形になる順に書いてください');
        }
        return pts;
    },

    run(points, step) {
        const N = points.length;
        const origPoly = points.map(p => ({ x: p[0], y: p[1] }));
        const fmt = x => x.toFixed(3).replace(/\.?0+$/, '');

        // precompute edges and unit inward normals
        const edges = [];
        for (let i = 0; i < N; i++) {
            const a = origPoly[i];
            const b = origPoly[(i + 1) % N];
            const dx = b.x - a.x;
            const dy = b.y - a.y;
            const len = Math.hypot(dx, dy);
            const nx = -dy / len;
            const ny = dx / len;
            edges.push({ a, b, nx, ny });
        }

        const clipHalfplane = (poly, a, nx, ny, r) => {
            if (!poly.length) return [];
            const out = [];
            for (let i = 0; i < poly.length; i++) {
                const p1 = poly[i];
                const p2 = poly[(i + 1) % poly.length];
                const f1 = (p1.x - a.x) * nx + (p1.y - a.y) * ny - r;
                const f2 = (p2.x - a.x) * nx + (p2.y - a.y) * ny - r;
                const inside1 = f1 >= 0;
                const inside2 = f2 >= 0;
                if (inside1 && inside2) {
                    out.push(p2);
                } else if (inside1 && !inside2) {
                    const t = f1 / (f1 - f2);
                    out.push({
                        x: p1.x + t * (p2.x - p1.x),
                        y: p1.y + t * (p2.y - p1.y),
                    });
                } else if (!inside1 && inside2) {
                    const t = f1 / (f1 - f2);
                    out.push({
                        x: p1.x + t * (p2.x - p1.x),
                        y: p1.y + t * (p2.y - p1.y),
                    });
                    out.push(p2);
                }
            }
            return out;
        };

        const shrink = (r) => {
            let poly = origPoly.slice();
            for (const { a, nx, ny } of edges) {
                poly = clipHalfplane(poly, a, nx, ny, r);
                if (!poly.length) break;
            }
            if (!poly.length) return { poly: [], center: null };
            const cx = poly.reduce((s, p) => s + p.x, 0) / poly.length;
            const cy = poly.reduce((s, p) => s + p.y, 0) / poly.length;
            return { poly, center: [cx, cy] };
        };

        const rows = [];
        const listItems = [];
        let lo = 0, hi = 10.5;
        let curR = 0, curPoly = [], circle = null;      // circle: 描く円 [x, y, r]

        const views = () => {
            const plane = {
                type: 'plane',
                name: '多角形と円',
                points: [],
                lines: [],
                polygons: [],
                circles: [],
                fitLines: true,
            };
            // original polygon
            plane.polygons.push({
                points: origPoly.map(p => [p.x, p.y]),
                state: '',
            });
            if (curPoly.length) {
                plane.polygons.push({
                    points: curPoly.map(p => [p.x, p.y]),
                    state: 'active',
                    group: 0,
                });
            }
            if (curR > 0) for (const { a, b, nx, ny } of edges) {
                const ax = a.x + curR * nx;
                const ay = a.y + curR * ny;
                const bx = b.x + curR * nx;
                const by = b.y + curR * ny;
                plane.lines.push({ from: [ax, ay], to: [bx, by], state: 'alt' });
            }
            if (circle) {
                const [x, y, r] = circle;
                plane.circles.push({ x, y, r });
                plane.points.push({ x, y, state: 'cur' });
            }
            const table = {
                type: 'table',
                name: '二分探索',
                head: ['lo', 'hi', 'r', '入るか'],
                rows: rows.filter(r => r).map((r, i) => {
                    const cells = r.cells.map(v => ({
                        v,
                        state: i === rows.length - 1 ? 'active' : undefined,
                    }));
                    return { name: r.name, cells };
                }),
            };
            const list = {
                type: 'list',
                name: '最大の半径',
                items: listItems,
                vertical: false,
            };
            return [plane, table, list];
        };

        const initMsg = '半径 0 なら必ず入る。10.5 は入らない。この間を二分探索する。';
        step(['init'], initMsg, views());

        const shownRounds = 12;
        for (let k = 0; k < shownRounds; k++) {
            const mid = (lo + hi) / 2;
            const beforeLo = lo;
            const beforeHi = hi;
            const { poly: resPoly, center: resCenter } = shrink(mid);
            const ok = resPoly.length > 0;
            curR = mid;
            curPoly = resPoly;
            if (ok) {
                lo = mid;
                circle = [...resCenter, mid];
            } else {
                hi = mid;
            }

            const msg = ok
                ? `r = ${fmt(mid)}: 辺を動かしても領域が残る。半径 ${fmt(mid)} の円は入るので lo = ${fmt(mid)}。`
                : `r = ${fmt(mid)}: 領域がなくなる。入らないので hi = ${fmt(mid)}。`;
            rows.push({
                name: `${k + 1} 回目`,
                cells: [fmt(beforeLo), fmt(beforeHi), fmt(mid), ok ? '入る' : '入らない'],
            });
            step(['mid', ok ? 'ok' : 'ng'], msg, views());
        }

        // 60 extra iterations
        for (let k = 0; k < 60; k++) {
            const mid = (lo + hi) / 2;
            if (shrink(mid).poly.length) lo = mid; else hi = mid;
        }

        const curCenter = shrink(lo).center;
        curR = 0;
        curPoly = [];
        circle = [...curCenter, lo];
        rows.push(null);
        const finalMsg = `あと 60 回くり返すと、最大の半径は ${fmt(lo)}、中心は (${fmt(curCenter[0])}, ${fmt(curCenter[1])})。`;
        listItems.push(fmt(lo));
        step(['end'], finalMsg, views());

        return lo;
    },
});
