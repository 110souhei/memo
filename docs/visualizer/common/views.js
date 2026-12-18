// ビューの描画。Viz.render(box, view, prev, ctx) が box の中身を view で描き直す
(function () {
    'use strict';

    function el(tag, cls, text) {
        const e = document.createElement(tag);
        if (cls) e.className = cls;
        if (text !== undefined) e.textContent = text;
        return e;
    }

    // SVG 要素を作って parent に加える
    function svg(parent, tag, attrs, text) {
        const e = document.createElementNS('http://www.w3.org/2000/svg', tag);
        for (const [k, v] of Object.entries(attrs || {})) e.setAttribute(k, v);
        if (text !== undefined) e.textContent = text;
        if (parent) parent.appendChild(e);
        return e;
    }

    const words = state => String(state || '').split(/\s+/).filter(Boolean);
    const has = (item, w) => words(item.state).includes(w);

    // 状態をクラス (s-active など) と色 (--c) にする
    function paint(e, item) {
        if (item === null || typeof item !== 'object') return e;
        // 塗りが重なったら、濃いものを優先する (active > done > range)
        const ws = words(item.state), top = ['active', 'done', 'range'].find(w => ws.includes(w));
        for (const w of ws) if (w === top || !['active', 'done', 'range'].includes(w)) e.classList.add('s-' + w);
        const g = item.group || 0;
        e.style.setProperty('--c', g < 8 ? `var(--c${g})` : 'var(--c-none)');
        return e;
    }

    const isBlank = x => x === null || x === undefined || x === '';

    // u から v への曲線。r は頂点の半径、bend は曲がり具合。矢印があれば手前で止める
    function curve(a, b, r, bend, arrow) {
        const len = Math.hypot(b[0] - a[0], b[1] - a[1]) || 1;
        const n = [-(b[1] - a[1]) / len, (b[0] - a[0]) / len];
        const c = [(a[0] + b[0]) / 2 + n[0] * bend, (a[1] + b[1]) / 2 + n[1] * bend];
        const toward = (p, d) => {
            const l = Math.hypot(c[0] - p[0], c[1] - p[1]) || 1;
            return [p[0] + (c[0] - p[0]) / l * d, p[1] + (c[1] - p[1]) / l * d];
        };
        const s = toward(a, r + 2), t = toward(b, r + (arrow ? 12 : 2)), tip = toward(b, r + 2), base = toward(b, r + 13);
        const h = [(base[0] - tip[0]) / 11, (base[1] - tip[1]) / 11];
        return {
            shaft: `M${s} Q${c} ${t}`,
            head: `M${tip} L${base[0] - h[1] * 5.5},${base[1] + h[0] * 5.5} L${base[0] + h[1] * 5.5},${base[1] - h[0] * 5.5} Z`,
            mid: [(s[0] + 2 * c[0] + t[0]) / 4 + n[0] * 12, (s[1] + 2 * c[1] + t[1]) / 4 + n[1] * 12],
        };
    }

    function drawNode(parent, item, p, r, name) {
        const g = paint(svg(parent, 'g', { class: r < 28 ? 'node small' : 'node', transform: `translate(${p})` }), item);
        const sub = !isBlank(item.sub);
        svg(g, 'circle', { class: 'ring', r: r + 5 });
        svg(g, 'circle', { class: 'body', r });
        svg(g, 'text', { class: 'name', y: sub ? 1 : 6 }, isBlank(item.label) ? name : item.label);
        if (sub) svg(g, 'text', { class: 'sub', y: r < 28 ? 13 : 16 }, item.sub);
        return g;
    }

    function circleLayout(n) {
        const r = n > 12 ? 163 : 150;
        return Array.from({ length: n }, (_, i) => {
            const a = 2 * Math.PI * i / n - Math.PI / 2;
            return [360 + r * Math.cos(a), 220 + r * Math.sin(a)];
        });
    }

    function drawGraph(box, view, prev, ctx) {
        const root = svg(box, 'svg', { class: 'viz draggable', viewBox: '0 0 720 440' });
        const layer = svg(root, 'g'), n = view.nodes.length, r = n > 12 ? 21 : 28;
        if (!ctx.pos || ctx.pos.length !== n) ctx.pos = view.nodes.every(v => v.pos) ? view.nodes.map(v => v.pos) : circleLayout(n);
        // 同じ 2 頂点を結ぶ辺は、重ならないようにずらす
        const count = {}, key = (u, v) => view.directed || u < v ? u + ',' + v : v + ',' + u;
        const edges = view.edges.map(e => {
            const order = count[key(e.u, e.v)] = (count[key(e.u, e.v)] || 0) + 1;
            return { e, order: order - 1 };
        });
        edges.sort((a, b) => has(a.e, 'now') - has(b.e, 'now'));
        for (const d of edges) {
            d.g = paint(svg(layer, 'g', { class: 'edge' }), d.e);
            d.bend = (view.directed && count[key(d.e.v, d.e.u)] ? 26 : 0) + 24 * d.order;
            if (!view.directed && d.e.u > d.e.v) d.bend = -d.bend;
            d.shaft = svg(d.g, 'path', { class: 'shaft' });
            if (view.directed) d.head = svg(d.g, 'path', { class: 'head' });
            if (!isBlank(d.e.label)) d.label = svg(d.g, 'text', { class: 'elabel' }, d.e.label);
        }
        // 辺が別の頂点の裏を通るとき、その頂点をよけるのに要る曲がり具合 (左右のうち小さい方)
        const detour = (a, b, u, v) => {
            const dx = b[0] - a[0], dy = b[1] - a[1], len = Math.hypot(dx, dy) || 1, need = [0, 0];
            ctx.pos.forEach((p, i) => {
                const t = ((p[0] - a[0]) * dx + (p[1] - a[1]) * dy) / len / len, h = ((p[1] - a[1]) * dx - (p[0] - a[0]) * dy) / len;
                if (i === u || i === v || t <= 0 || t >= 1 || Math.abs(h) >= r) return;
                const w = Math.max(2 * t * (1 - t), 0.3);
                need[0] = Math.max(need[0], (r + 10 + h) / w);
                need[1] = Math.max(need[1], (r + 10 - h) / w);
            });
            return need[0] <= need[1] ? need[0] : -need[1];
        };
        const place = () => edges.forEach(({ e, g, bend, shaft, head, label }) => {
            const a = ctx.pos[e.u], b = ctx.pos[e.v];
            if (e.u === e.v) {
                // 自己ループは、画面の中心と反対の側に出す
                g.setAttribute('transform', `translate(${a}) rotate(${Math.atan2(a[0] - 360, 220 - a[1]) * 180 / Math.PI})`);
                shaft.setAttribute('d', `M-10,${-r} C-38,${-r - 46} 38,${-r - 46} 13,${-r - 10}`);
                if (head) head.setAttribute('d', `M9,${-r} L8,${-r - 12} L18,${-r - 8} Z`);
                if (label) label.setAttribute('y', -r - 40);
                return;
            }
            const c = curve(a, b, r, bend + detour(a, b, e.u, e.v), view.directed);
            shaft.setAttribute('d', c.shaft);
            if (head) head.setAttribute('d', c.head);
            if (label) { label.setAttribute('x', c.mid[0]); label.setAttribute('y', c.mid[1] + 5); }
        });
        place();
        const nodes = view.nodes.map((v, i) => drawNode(root, v, ctx.pos[i], r, i));
        const local = ev => new DOMPoint(ev.clientX, ev.clientY).matrixTransform(root.getScreenCTM().inverse());
        nodes.forEach((g, i) => g.addEventListener('pointerdown', ev => {
            const p = local(ev), off = [p.x - ctx.pos[i][0], p.y - ctx.pos[i][1]];
            root.setPointerCapture(ev.pointerId);
            root.onpointermove = m => {
                const q = local(m);
                ctx.pos[i] = [Math.max(34, Math.min(686, q.x - off[0])), Math.max(34, Math.min(406, q.y - off[1]))];
                g.setAttribute('transform', `translate(${ctx.pos[i]})`);
                place();
            };
            root.onpointerup = root.onpointercancel = () => { root.onpointermove = null; };
        }));
    }

    function drawTree(box, view) {
        const children = view.nodes.map(() => []), roots = [], at = [];
        view.nodes.forEach((v, i) => (v.parent >= 0 ? children[v.parent] : roots).push(i));
        let columns = 0, rows = 0;
        (function walk(list, depth) {
            for (const i of list) {
                rows = Math.max(rows, depth + 1);
                walk(children[i], depth + 1);
                const c = children[i];
                at[i] = [c.length ? (at[c[0]][0] + at[c[c.length - 1]][0]) / 2 : columns++, depth];
            }
        })(roots, 0);
        const r = 21, w = Math.max(360, columns * 62 + 40), h = rows * 84 + 20, left = (w - columns * 62) / 2 + 31;
        const pos = at.map(([x, y]) => [left + x * 62, 47 + y * 84]);
        const root = svg(box, 'svg', { class: 'viz', viewBox: `0 0 ${w} ${h}` });
        root.style.maxWidth = w * 1.4 + 'px';
        view.nodes.forEach((v, i) => {
            if (v.parent < 0) return;
            const g = paint(svg(root, 'g', { class: 'edge' }), { state: v.edgeState, group: v.group }), c = curve(pos[v.parent], pos[i], r, 0, false);
            svg(g, 'path', { class: 'shaft', d: c.shaft });
            if (!isBlank(v.edgeLabel)) svg(g, 'text', { class: 'elabel', x: (pos[v.parent][0] + pos[i][0]) / 2 + 10, y: (pos[v.parent][1] + pos[i][1]) / 2 + 5 }, v.edgeLabel);
        });
        for (const l of view.links || []) {
            const g = paint(svg(root, 'g', { class: 'edge link' }), l), c = curve(pos[l.u], pos[l.v], r, 30, true);
            svg(g, 'path', { class: 'shaft', d: c.shaft });
            svg(g, 'path', { class: 'head', d: c.head });
        }
        view.nodes.forEach((v, i) => drawNode(root, v, pos[i], r, i));
    }

    function drawPlane(box, view) {
        const all = view.points.map(p => [p.x, p.y]);
        for (const g of view.polygons || []) all.push(...g.points);
        for (const c of view.circles || []) all.push([c.x - c.r, c.y - c.r], [c.x + c.r, c.y + c.r]);
        if (view.fitLines || !all.length) for (const l of view.lines || []) all.push(l.from, l.to); // fitLines か点がないときは、線の端も範囲に入れる
        if (!all.length) all.push([0, 0]);
        const xs = all.map(p => p[0]), ys = all.map(p => p[1]);
        const x0 = Math.min(...xs), x1 = Math.max(...xs), y0 = Math.min(...ys), y1 = Math.max(...ys);
        const k = Math.min(640 / (x1 - x0 || 1), 360 / (y1 - y0 || 1));
        const to = ([x, y]) => [360 + (x - (x0 + x1) / 2) * k, 220 - (y - (y0 + y1) / 2) * k];
        const root = svg(box, 'svg', { class: 'viz', viewBox: '0 0 720 440' });
        for (const g of view.polygons || []) paint(svg(root, 'polygon', { class: 'area', points: g.points.map(to).join(' ') }), g);
        for (const c of view.circles || []) { const [cx, cy] = to([c.x, c.y]); paint(svg(root, 'circle', { class: 'disc', cx, cy, r: c.r * k }), c); }
        for (const l of view.lines || []) svg(paint(svg(root, 'g', { class: 'edge' }), l), 'path', { class: 'shaft', d: `M${to(l.from)} L${to(l.to)}` });
        for (const p of view.points) {
            const g = paint(svg(root, 'g', { class: 'point', transform: `translate(${to([p.x, p.y])})` }), p);
            svg(g, 'circle', { class: 'ring', r: 11 });
            svg(g, 'circle', { class: 'body', r: 6 });
            if (!isBlank(p.label)) svg(g, 'text', { class: 'plabel', x: 10, y: -9 }, p.label);
        }
    }

    function drawBars(box, view) {
        const n = view.values.length, w = Math.min(64, 680 / n - 4), step = w + 4, left = 360 - (n * step - 4) / 2, base = 320;
        const k = 270 / Math.max(1, ...view.values.map(b => b.v));
        const root = svg(box, 'svg', { class: 'viz', viewBox: '0 0 720 360' });
        view.values.forEach((b, i) => {
            const g = paint(svg(root, 'g', { class: 'bar' }), b), x = left + i * step;
            svg(g, 'rect', { class: 'body', x, y: base - b.v * k, width: w, height: b.v * k });
            svg(g, 'text', { class: 'bvalue', x: x + w / 2, y: base - b.v * k - 7 }, b.v);
            svg(g, 'text', { class: 'blabel', x: x + w / 2, y: base + 22 }, isBlank(b.label) ? i : b.label);
        });
        svg(root, 'path', { class: 'baseline', d: `M${left - 8},${base} H${left + n * step + 4}` });
        for (const b of view.boxes || []) {
            const x = left + b.from * step, width = (b.to - b.from + 1) * step - 4, g = paint(svg(root, 'g', { class: 'box' }), b);
            svg(g, 'rect', { x, y: base - b.height * k, width, height: b.height * k });
            if (!isBlank(b.label)) svg(g, 'text', { class: 'boxlabel', x: x + width / 2, y: base - b.height * k / 2 + 5 }, b.label);
        }
    }

    const shown = cell => cell !== null && typeof cell === 'object' ? cell.v : cell;

    function drawTable(box, view, prev) {
        const table = box.appendChild(el('div', 'scroll')).appendChild(el('table', 'grid'));
        if (view.head) {
            const tr = table.appendChild(el('tr'));
            for (const h of [''].concat(view.head)) paint(tr.appendChild(el('th', '', isBlank(shown(h)) ? '' : shown(h))), h);
        }
        view.rows.forEach((row, i) => {
            const tr = table.appendChild(el('tr'));
            tr.appendChild(el('th', '', row.name));
            row.cells.forEach((cell, j) => {
                const v = shown(cell), td = paint(tr.appendChild(el('td', '', isBlank(v) ? '' : v)), cell);
                const old = prev && prev.rows[i] ? shown(prev.rows[i].cells[j]) : undefined;
                if (prev && !isBlank(v) && v !== old) td.classList.add('changed');
            });
        });
    }

    function drawList(box, view) {
        const list = box.appendChild(el('div', view.vertical ? 'chips vertical' : 'chips'));
        if (!view.items.length) list.appendChild(el('span', 'empty', '空'));
        for (const item of view.items) paint(list.appendChild(el('span', 'chip', shown(item))), item);
    }

    const draw = { graph: drawGraph, tree: drawTree, plane: drawPlane, bars: drawBars, table: drawTable, list: drawList };

    Viz.render = function (box, view, prev, ctx) {
        // 表の横スクロールの位置は、描き直しても保つ
        const old = box.querySelector('.scroll'), left = old ? old.scrollLeft : 0;
        box.textContent = '';
        draw[view.type](box, view, prev, ctx);
        const now = box.querySelector('.scroll');
        if (!now) return;
        now.scrollLeft = left;
        const cur = now.querySelector('td.s-cur');
        if (cur && (cur.offsetLeft < now.scrollLeft + 60 || cur.offsetLeft + cur.offsetWidth > now.scrollLeft + now.clientWidth)) now.scrollLeft = cur.offsetLeft - now.clientWidth / 2;
    };
})();
