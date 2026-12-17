(() => {
    'use strict';

    // ページの操作 (データの選択、再生、キー操作)。描画は views.js に任せる
    Viz.define = function (algo) {
        // DOM 参照
        const preset      = document.getElementById('preset');
        const btnRandom   = document.getElementById('btn-random');
        const mainView    = document.getElementById('main-view');
        const sideViews   = document.getElementById('side-views');
        const messageBox  = document.getElementById('message');
        const btnFirst    = document.getElementById('btn-first');
        const btnPrev     = document.getElementById('btn-prev');
        const btnPlay     = document.getElementById('btn-play');
        const btnNext     = document.getElementById('btn-next');
        const btnLast     = document.getElementById('btn-last');
        const seek        = document.getElementById('seek');
        const stepCount   = document.getElementById('step-count');
        const speedSel    = document.getElementById('speed');
        const inputHelp   = document.querySelector('details.editor #input-help');
        const txtArea     = document.querySelector('#graph-input');
        const inputError  = document.getElementById('input-error');
        const btnApply    = document.getElementById('btn-apply');
        const pseudoBox   = document.getElementById('pseudo');

        // 状態変数
        let steps      = [];
        let index      = 0;
        let timer      = null;
        let ctx        = [];
        let sideCon    = []; // 横に並べるビューの枠

        // preset セレクト
        function initPresetSelect() {
            algo.presets.forEach((p, i) => preset.add(new Option(p.name, i)));
            const custom = new Option('自分で入力したデータ', 'custom');
            custom.hidden = true;
            preset.add(custom);
            inputHelp.textContent = algo.inputHelp;
            preset.addEventListener('change', () => {
                const p = algo.presets[preset.value];
                if (p) load(p.text, p.pos, false);
            });
        }

        // ロード処理
        function load(text, pos, custom) {
            const next = [];
            try {
                algo.run(algo.parse(text), (at, msg, views) => {
                    next.push({ at: [].concat(at), msg, views: structuredClone(views) });
                });
            } catch (e) {
                inputError.textContent = e.message;
                return;
            }
            stop();
            steps = next;
            index = 0;
            txtArea.value = text;
            inputError.textContent = '';
            if (custom) {
                preset.options[algo.presets.length].hidden = false;
                preset.value = 'custom';
            }
            ctx = steps[0].views.map((_, i) => ({ pos: i === 0 && pos ? pos.map(p => [...p]) : null }));
            sideViews.textContent = '';
            sideCon = steps[0].views.slice(1).map(v => {
                const section = sideViews.appendChild(document.createElement('section'));
                section.appendChild(document.createElement('h2')).textContent = v.name;
                return section.appendChild(document.createElement('div'));
            });
            seek.max = steps.length - 1;
            render();
        }

        // 描画
        function render() {
            const s = steps[index];

            // メインビュー
            if (steps[0].views[0]) {
                const prev = index > 0 ? steps[index - 1].views[0] : null;
                Viz.render(mainView, s.views[0], prev, ctx[0]);
            }

            // サイドビュー
            sideCon.forEach((div, i) => {
                const view  = s.views[i + 1];
                const prev  = index > 0 ? steps[index - 1].views[i + 1] : null;
                Viz.render(div, view, prev, ctx[i + 1]);
            });

            // 強調行
            const lines = pseudoBox.querySelectorAll('.line');
            const onSet = new Set();
            s.at.forEach(key => {
                if (!key) return;
                lines.forEach((l, idx) => {
                    if (l.dataset.key === key) onSet.add(idx);
                });
            });
            lines.forEach((l, i) => {
                l.classList.toggle('on', onSet.has(i));
            });

            // pseudoBox スクロール
            const onLines = [...lines].filter(l => l.classList.contains('on'));
            if (onLines.length) {
                const first = onLines[0];
                const last  = onLines[onLines.length - 1];
                if (first.offsetTop < pseudoBox.scrollTop ||
                    last.offsetTop + last.offsetHeight > pseudoBox.scrollTop + pseudoBox.clientHeight) {
                    pseudoBox.scrollTop = first.offsetTop - 3 * first.offsetHeight;
                }
            }

            // UI 更新
            messageBox.textContent  = s.msg || '';
            seek.value              = index;
            stepCount.textContent   = `${index} / ${steps.length - 1}`;
            btnFirst.disabled = index === 0;
            btnPrev.disabled  = index === 0;
            btnNext.disabled  = index === steps.length - 1;
            btnLast.disabled  = index === steps.length - 1;
            btnPlay.textContent = timer ? '停止' : '再生';
        }

        // ステップ遷移
        function go(n) {
            stop();
            const i = Math.max(0, Math.min(steps.length - 1, Number(n)));
            index = i;
            render();
        }

        // 再生/停止
        function play() {
            if (timer) { stop(); return; }
            if (index >= steps.length - 1) index = 0;
            function step() {
                index++;
                timer = index < steps.length - 1
                    ? setTimeout(step, Number(speedSel.value))
                    : null;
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

        // イベントハンドラ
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

        btnRandom.addEventListener('click', () => load(algo.random(), null, true));
        btnApply.addEventListener('click', () => load(txtArea.value, null, true));

        document.addEventListener('keydown', e => {
            if (e.defaultPrevented) return;
            if (!(e.target instanceof Element)) return;
            if (e.target.matches('input,textarea,select') ||
                e.metaKey || e.ctrlKey || e.shiftKey || e.altKey) return;
            if (e.key === 'ArrowLeft') { e.preventDefault(); go(index - 1); }
            else if (e.key === 'ArrowRight') { e.preventDefault(); go(index + 1); }
            else if (e.key === ' ') {
                if (e.target.matches('button,summary,a')) return;
                e.preventDefault(); play();
            }
        });

        // 初期化
        initPresetSelect();
        load(algo.presets[0].text, algo.presets[0].pos, false);
    };
})();
