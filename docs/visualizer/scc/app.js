// 画面の描画と操作

(function () {
    'use strict';

    // 要素を作る
    function el(tag, cls, text) {
        const e = document.createElement(tag);
        if (cls !== undefined) e.setAttribute('class', cls);
        if (text !== undefined) e.textContent = text;
        return e;
    }
    function svg(tag, attrs) {
        const e = document.createElementNS('http://www.w3.org/2000/svg', tag);
        if (attrs) {
            for (const [k, v] of Object.entries(attrs)) {
                if (k === 'textContent') e.textContent = v;
                else e.setAttribute(k, v);
            }
        }
        return e;
    }

    // 画面の要素
    const preset = document.getElementById('preset');
    const svgGraph = document.getElementById('graph');
    const stateTable = document.getElementById('state');
    const stStack = document.getElementById('st-stack');
    const csStack = document.getElementById('cs-stack');
    const groupsList = document.getElementById('groups');
    const codeBox = document.getElementById('code');
    const messageBox = document.getElementById('message');
    const seek = document.getElementById('seek');
    const stepCount = document.getElementById('step-count');
    const btnFirst = document.getElementById('btn-first');
    const btnPrev = document.getElementById('btn-prev');
    const btnPlay = document.getElementById('btn-play');
    const btnNext = document.getElementById('btn-next');
    const btnLast = document.getElementById('btn-last');
    const speedSel = document.getElementById('speed');
    const btnRandom = document.getElementById('btn-random');
    const btnApply = document.getElementById('btn-apply');
    const graphInput = document.getElementById('graph-input');
    const inputError = document.getElementById('input-error');

    // 状態
    let graph = { n: 0, edges: [] }; // {n, edges: [[u, v], ...]}
    let pos = []; // 頂点の位置 {x, y}
    let steps = []; // buildSteps の結果
    let index = 0; // 今のステップ
    let timer = null; // 再生中なら setTimeout の番号
    let radius = 28; // 頂点の半径
    let edgeEls = [];
    let nodeEls = [];

    // 用意したグラフ
    const presetData = [
        {
            name: '基本の例',
            n: 8,
            edges: [ [0,1],[1,2],[2,0],[2,3],[3,4],[4,5],[5,3],[5,7],[1,6],[6,7],[7,6] ],
            pos: [
                [90,215],[220,340],[220,90],[390,90],[590,80],[500,210],[390,350],[600,350]
            ]
        },
        {
            name: 'ACL Practice G の入力例',
            n: 6,
            edges: [ [1,4],[5,2],[3,0],[5,5],[4,1],[0,3],[4,2] ],
            pos: [ [130,120],[330,120],[500,320],[130,320],[330,320],[600,130] ]
        },
        {
            name: '閉路がない (DAG)',
            n: 6,
            edges: [ [0,1],[0,2],[1,3],[2,3],[3,4],[3,5] ],
            pos: [ [90,220],[240,100],[240,340],[400,220],[590,100],[590,340] ]
        },
        {
            name: '全体が 1 つの成分',
            n: 6,
            edges: [ [0,1],[1,2],[2,3],[3,4],[4,5],[5,0],[1,4] ],
            pos: []
        }
    ];

    // グラフの選択肢
    function initPresetSelect() {
        presetData.forEach((p, i) => {
            const opt = el('option', null, p.name);
            opt.value = i;
            preset.appendChild(opt);
        });
        // 入力やランダムで作ったグラフ用
        const optCustom = el('option', null, '自分で入力したグラフ');
        optCustom.value = 'custom';
        optCustom.id = 'preset-custom';
        optCustom.hidden = true;
        preset.appendChild(optCustom);
        preset.addEventListener('change', onPresetChange);
    }

    function onPresetChange() {
        if (preset.value === 'custom') return;
        const p = presetData[preset.value];
        p.pos = p.pos.length ? p.pos : makeCircleLayout(p.n);
        loadGraph(p, false);
    }

    // 頂点を円周に並べる (頂点 0 が一番上、時計回り)
    function makeCircleLayout(n) {
        const r = n > 12 ? 163 : 150;
        const cx = 360, cy = 220;
        const vertices = [];
        for (let i = 0; i < n; ++i) {
            const ang = -Math.PI / 2 + 2 * Math.PI * i / n;
            vertices.push([cx + r * Math.cos(ang), cy + r * Math.sin(ang)]);
        }
        return vertices;
    }

    // 成分の色 (9 個目からは灰色)
    function colorVar(c) {
        return c < 8 ? `var(--c${c})` : `var(--c-none)`;
    }

    // グラフを読み込んで、ステップ列と SVG を作る
    function loadGraph(p, custom) {
        stop();
        if (custom) {
            document.getElementById('preset-custom').hidden = false;
            preset.value = 'custom';
        }
        graph.n = p.n;
        graph.edges = p.edges;
        pos = p.pos.map(p => ({ x: p[0], y: p[1] }));
        steps = buildSteps(graph.n, graph.edges);
        index = 0;

        radius = graph.n > 12 ? 21 : 28;

        // 入力欄
        const lines = [];
        lines.push(`${graph.n} ${graph.edges.length}`);
        graph.edges.forEach(e => lines.push(`${e[0]} ${e[1]}`));
        graphInput.value = lines.join('\n');
        inputError.textContent = '';

        // スライダー
        seek.max = steps.length - 1;
        seek.value = index;

        // SVG は読み込みのときに 1 回だけ作る
        svgGraph.innerHTML = '';
        const gEdges = svg('g', { class: 'edges' });
        const gNodes = svg('g', { class: 'nodes' });
        svgGraph.appendChild(gEdges);
        svgGraph.appendChild(gNodes);

        // 辺
        edgeEls = graph.edges.map((e, idx) => {
            const g = svg('g', { class: 'edge' });
            const shaft = svg('path', { class: 'shaft' });
            const head = svg('path', { class: 'head' });
            g.appendChild(shaft);
            g.appendChild(head);
            return { g, shaft, head, from: e[0], to: e[1] };
        });
        edgeEls.forEach(e => gEdges.appendChild(e.g));

        // 頂点
        nodeEls = pos.map((p, i) => {
            const g = svg('g', { class: 'node', 'data-id': i, transform: `translate(${p.x},${p.y})` });
            const ring = svg('circle', { class: 'ring', r: radius + 5 });
            const body = svg('circle', { class: 'body', r: radius });
            const name = svg('text', { class: 'name', y: 1, textContent: i });
            const sub = svg('text', { class: 'sub', y: graph.n > 12 ? 13 : 16, textContent: '' });
            g.appendChild(ring);
            g.appendChild(body);
            g.appendChild(name);
            g.appendChild(sub);
            return { g, ring, body, name, sub };
        });
        nodeEls.forEach(n => gNodes.appendChild(n.g));

        // ドラッグ
        nodeEls.forEach(d => {
            d.g.addEventListener('pointerdown', e => {
                const svgEl = d.g.ownerSVGElement;
                const pt = svgEl.createSVGPoint();
                pt.x = e.clientX; pt.y = e.clientY;
                const inv = svgEl.getScreenCTM().inverse();
                const p = pt.matrixTransform(inv);
                d.g.setPointerCapture(e.pointerId);
                d.offset = { x: p.x - pos[d.g.getAttribute('data-id')].x,
                                            y: p.y - pos[d.g.getAttribute('data-id')].y };
                d.g.addEventListener('pointermove', onMove);
                d.g.addEventListener('pointerup', onUp);
                d.g.addEventListener('pointercancel', onUp);
            });

            function onMove(e) {
                const svgEl = d.g.ownerSVGElement;
                const pt = svgEl.createSVGPoint();
                pt.x = e.clientX; pt.y = e.clientY;
                const inv = svgEl.getScreenCTM().inverse();
                const p = pt.matrixTransform(inv);
                const id = +d.g.getAttribute('data-id');
                let x = p.x - d.offset.x, y = p.y - d.offset.y;
                x = Math.max(34, Math.min(686, x));
                y = Math.max(34, Math.min(406, y));
                pos[id] = { x, y };
                d.g.setAttribute('transform', `translate(${x},${y})`);
                layoutEdges();
            }

            function onUp(e) {
                d.g.releasePointerCapture(e.pointerId);
                d.g.removeEventListener('pointermove', onMove);
                d.g.removeEventListener('pointerup', onUp);
                d.g.removeEventListener('pointercancel', onUp);
            }
        });

        layoutEdges();
        buildStateTable();
        buildCodeBox();
        render();
    }

    // 辺と矢印の形を決める
    function layoutEdges() {
        const rad = radius;
        const lookup = {};
        edgeEls.forEach(e => {
            const key = e.from + '->' + e.to;
            e.order = lookup[key] || 0;
            lookup[key] = e.order + 1;
        });
        edgeEls.forEach(e => {
            const u = e.from, v = e.to;
            const uPos = pos[u], vPos = pos[v];
            if (u === v) {
                // 自己ループ
                // 画面の中心と反対の側に出す
                const angle = Math.atan2(uPos.x - 360, 220 - uPos.y) * 180 / Math.PI;
                e.g.setAttribute('transform', `translate(${uPos.x},${uPos.y}) rotate(${angle})`);
                e.shaft.setAttribute('d', `M-10,${-rad} C-38,${-rad - 46} 38,${-rad - 46} 13,${-rad - 10}`);
                e.head.setAttribute('d', `M9,${-rad} L8,${-rad - 12} L18,${-rad - 8} Z`);
            } else {
                const dx = vPos.x - uPos.x, dy = vPos.y - uPos.y;
                const dlen = Math.hypot(dx, dy);
                const d = { x: dx / dlen, y: dy / dlen };
                const normal = { x: -d.y, y: d.x };
                let bend = 0;
                const revKey = v + '->' + u;
                const revCount = lookup[revKey] || 0;
                bend += revCount ? 26 : 0;
                bend += 24 * e.order;
                const mid = { x: (uPos.x + vPos.x) / 2, y: (uPos.y + vPos.y) / 2 };
                const ctrl = {
                    x: mid.x + normal.x * bend,
                    y: mid.y + normal.y * bend
                };
                const startDir = { x: ctrl.x - uPos.x, y: ctrl.y - uPos.y };
                const slen = Math.hypot(startDir.x, startDir.y);
                const start = { x: uPos.x + (startDir.x / slen) * (rad + 2),
                                                y: uPos.y + (startDir.y / slen) * (rad + 2) };
                const endDir = { x: ctrl.x - vPos.x, y: ctrl.y - vPos.y };
                const elen = Math.hypot(endDir.x, endDir.y);
                const end = { x: vPos.x + (endDir.x / elen) * (rad + 12),
                                            y: vPos.y + (endDir.y / elen) * (rad + 12) };
                e.shaft.setAttribute('d',
                    `M${start.x},${start.y} Q${ctrl.x},${ctrl.y} ${end.x},${end.y}`);
                // 矢印
                const hlen = Math.hypot(vPos.x - ctrl.x, vPos.y - ctrl.y);
                const hd = { x: (ctrl.x - vPos.x) / hlen, y: (ctrl.y - vPos.y) / hlen };
                const tip = { x: vPos.x + hd.x * (rad + 2), y: vPos.y + hd.y * (rad + 2) };
                const base = { x: tip.x + hd.x * 11, y: tip.y + hd.y * 11 };
                const left = { x: base.x + hd.y * 5.5, y: base.y - hd.x * 5.5 };
                const right = { x: base.x - hd.y * 5.5, y: base.y + hd.x * 5.5 };
                e.head.setAttribute('d',
                    `M${tip.x},${tip.y} L${left.x},${left.y} L${right.x},${right.y} Z`);
            }
        });
    }

    // ord / low / comp の表
    function buildStateTable() {
        stateTable.innerHTML = '';
        const trH = el('tr');
        const thV = el('th', null, 'v');
        trH.appendChild(thV);
        for (let i = 0; i < graph.n; ++i) {
            const th = el('th', null, i.toString());
            trH.appendChild(th);
        }
        stateTable.appendChild(trH);
        const rows = ['ord', 'low', 'comp'];
        rows.forEach(name => {
            const tr = el('tr');
            const th = el('th', null, name);
            tr.appendChild(th);
            for (let i = 0; i < graph.n; ++i) tr.appendChild(el('td'));
            stateTable.appendChild(tr);
        });
    }

    // コードの表示
    function buildCodeBox() {
        codeBox.innerHTML = '';
        SCC_CODE.forEach(line => {
            const span = el('span', 'line', line);
            codeBox.appendChild(span);
        });
    }

    // 現在のステップを描く
    function render() {
        const s = steps[index];
        const prev = index > 0 ? steps[index - 1] : null;

        // 辺
        edgeEls.forEach((e, i) => {
            const g = e.g;
            const state = s.edgeState[i];
            const classes = ['edge'];
            if (state !== 'none') classes.push(state);
            if (s.edge === i) classes.push('now');
            g.setAttribute('class', classes.join(' '));
        });

        // 頂点
        nodeEls.forEach((n, i) => {
            const v = i;
            const classes = graph.n > 12 ? ['node', 'small'] : ['node'];
            if (s.color[v] >= 0) classes.push('done');
            else if (s.ord[v] >= 0) classes.push('stack');
            if (v === s.cur) classes.push('cur');
            n.g.setAttribute('class', classes.join(' '));
            if (s.color[v] >= 0) {
                n.g.style.setProperty('--c', colorVar(s.color[v]));
            }
            // 頂点の中の小さい文字
            const sub = n.sub;
            if (s.kind === 'finish') sub.textContent = `成分 ${s.comp[v]}`;
            else if (s.ord[v] >= 0) sub.textContent = `${s.ord[v]}/${s.low[v]}`;
            else sub.textContent = '';
        });

        // 表
        const rows = stateTable.querySelectorAll('tr');
        ['ord', 'low', 'comp'].forEach((name, rIdx) => {
            const row = rows[rIdx + 1];
            for (let i = 0; i < graph.n; ++i) {
                const td = row.children[i + 1];
                const valS = s[name][i];
                const valP = prev ? prev[name][i] : null;
                td.textContent = valS === -1 ? '-' : valS.toString();
                td.classList.toggle('changed', valP !== null && valP !== valS);
            }
        });

        // 表の見出しで今の頂点を示す
        const headerRow = stateTable.querySelector('tr');
        if (headerRow) {
            const ths = headerRow.querySelectorAll('th');
            ths.forEach(th => th.classList.toggle('cur', th.textContent === String(s.cur)));
        }

        // スタック
        function renderStack(stackEl, arr) {
            stackEl.innerHTML = '';
            if (arr.length === 0) {
                stackEl.appendChild(el('span', 'empty', '空'));
                return;
            }
            arr.forEach(v => {
                const chip = el('span', 'chip', v.toString());
                stackEl.appendChild(chip);
            });
        }
        renderStack(stStack, s.st);
        renderStack(csStack, s.cs);

        // 成分の一覧
        groupsList.innerHTML = '';
        if (s.groups.length) {
            s.groups.forEach((grp, i) => {
                const li = el('li');
                li.style.setProperty('--c', colorVar(s.color[grp[0]]));
                li.textContent = `成分 ${i}: {${grp.join(', ')}}`;
                if (s.kind === 'finish') {
                    const reach = new Set();
                    graph.edges.forEach(([u, w]) => {
                        if (s.comp[u] === i) reach.add(s.comp[w]);
                    });
                    const arr = [...reach].filter(x => x !== i).sort((a, b) => a - b);
                    if (arr.length) {
                        const spanTo = el('span', 'to', `→ 成分 ${arr.join(', ')}`);
                        li.append(spanTo);
                    }
                }
                groupsList.appendChild(li);
            });
        } else {
            const li = el('li', 'empty', 'まだない');
            groupsList.appendChild(li);
        }

        // コードの強調
        const lines = codeBox.querySelectorAll('.line');
        const onLines = new Set();
        s.code.forEach(str => {
            for (let i = 0; i < lines.length; ++i) {
                if (lines[i].textContent.includes(str)) {
                    onLines.add(i);
                    break;
                }
            }
        });
        lines.forEach((l, i) => {
            l.classList.toggle('on', onLines.has(i));
        });
        // 強調した行が見えるように、コードの箱だけをスクロールする
        const on = [...lines].filter(l => l.classList.contains('on'));
        const first = on[0], last = on[on.length - 1];
        if (first.offsetTop < codeBox.scrollTop ||
                last.offsetTop + last.offsetHeight > codeBox.scrollTop + codeBox.clientHeight) {
            codeBox.scrollTop = first.offsetTop - 3 * first.offsetHeight;
        }

        // 説明文とボタン
        messageBox.textContent = s.msg;
        seek.value = index;
        stepCount.textContent = `${index} / ${steps.length - 1}`;
        btnFirst.disabled = index === 0;
        btnPrev.disabled = index === 0;
        btnNext.disabled = index === steps.length - 1;
        btnLast.disabled = index === steps.length - 1;
        btnPlay.textContent = timer ? '停止' : '再生';
    }

    // ステップの移動と再生
    function go(i) {
        stop();
        const n = Math.max(0, Math.min(steps.length - 1, Number(i)));
        index = n;
        render();
    }

    function play() {
        if (timer) { stop(); return; }
        if (index >= steps.length - 1) index = 0;
        function step() {
            index++;
            timer = index < steps.length - 1 ? setTimeout(step, Number(speedSel.value)) : null;
            render();
        }
        timer = setTimeout(step, Number(speedSel.value));
        render();
    }
    function stop() {
        if (timer) {
            clearTimeout(timer);
            timer = null;
            if (steps.length > 0) render();
        }
    }

    // 操作
    [preset, speedSel].forEach(sel => {
        let byPointer = false;
        sel.addEventListener('pointerdown', () => { byPointer = true; });
        sel.addEventListener('keydown', () => { byPointer = false; });
        sel.addEventListener('change', () => { if (byPointer) sel.blur(); });
    });

    seek.addEventListener('input', e => go(e.target.value));

    btnFirst.addEventListener('click', () => go(0));
    btnPrev.addEventListener('click', () => go(index - 1));
    btnNext.addEventListener('click', () => go(index + 1));
    btnLast.addEventListener('click', () => go(steps.length - 1));
    btnPlay.addEventListener('click', play);

    btnRandom.addEventListener('click', () => {
        const n = 7 + Math.floor(Math.random() * 3); // 7..9
        const edges = [];
        const maxAdd = n + 2 + Math.floor(Math.random() * 4);
        const seen = new Set();
        while (edges.length < maxAdd) {
            const u = Math.floor(Math.random() * n);
            let v = Math.floor(Math.random() * n);
            if (u === v) continue;
            const key = `${u}->${v}`;
            if (seen.has(key)) continue;
            seen.add(key);
            edges.push([u, v]);
        }
        const pos = makeCircleLayout(n);
        const p = { n, edges, pos };
        loadGraph(p, true);
    });

    btnApply.addEventListener('click', () => {
        try {
            const g = parseGraph(graphInput.value);
            const pos = makeCircleLayout(g.n);
            loadGraph({ n: g.n, edges: g.edges, pos }, true);
        } catch (e) {
            inputError.textContent = e.message;
        }
    });

    // キー操作
    document.addEventListener('keydown', e => {
        if (e.defaultPrevented) return;
        if (!(e.target instanceof Element)) return;
        if (e.target.matches('input,textarea,select') || e.metaKey || e.ctrlKey || e.shiftKey || e.altKey) return;
        if (e.key === 'ArrowLeft') { e.preventDefault(); go(index - 1); }
        else if (e.key === 'ArrowRight') { e.preventDefault(); go(index + 1); }
        else if (e.key === ' ') {
            if (e.target.matches('button,summary,a')) return;
            e.preventDefault(); play();
        }
    });

    // 最初の表示
    initPresetSelect();
    preset.value = '0';
    preset.dispatchEvent(new Event('change'));
})();
