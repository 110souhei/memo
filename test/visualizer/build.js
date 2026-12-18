// test/visualizer/build.js
//
// Markdown からビジュアライザページを生成するビルドスクリプト
// (CommonJS, 依存なし)

const fs = require('fs');
const path = require('path');
const { execFileSync } = require('child_process');

// ルートディレクトリ(2階層上)
const ROOT = path.resolve(__dirname, '..', '..');

// マークダウンファイルリスト取得
const PAGE_DIR = path.join(ROOT, 'test', 'visualizer', 'pages');
const pageFiles = fs.readdirSync(PAGE_DIR).filter(f => f.endsWith('.md'));

// エスケープ関数
function escapeHTML(str) {
    return str
        .replace(/&/g, '&amp;')
        .replace(/</g, '&lt;')
        .replace(/>/g, '&gt;')
        .replace(/"/g, '&quot;');
}
// backticks を <code> で囲む
function codeSpan(str) {
    return escapeHTML(str).replace(/`([^`]+)`/g, '<code>$1</code>');
}

// Git でソースがあるか確認
function sourceUrl(source, name) { // name: lib/ ブランチの名前 (原稿の branch、なければページ名)
    const refs = [
        `origin/main:${source}`,
        `origin/lib/${name}:${source}`
    ];
    for (const ref of refs) {
        try {
            execFileSync('git', ['cat-file', '-e', ref], { cwd: ROOT, stdio: ['ignore', 'ignore', 'ignore'] });
            const url = ref.startsWith('origin/main')
                ? `https://github.com/110souhei/memo/blob/main/${source}`
                : `https://github.com/110souhei/memo/blob/lib/${name}/${source}`;
            return url;
        } catch (_) {}
    }
    return null;
}

// 各ページのデータを構築
const pages = pageFiles.map(file => {
    const content = fs.readFileSync(path.join(PAGE_DIR, file), 'utf8').replace(/\r\n/g, '\n');
    const name = path.basename(file, '.md');

    // ヘッダーとセクション分割
    const [headerPart, ...rest] = content.split(/\n(?=## )/);
    const meta = {};
    headerPart.split('\n').forEach(line => {
        const m = line.match(/^(\w+):\s*(.*)$/);
        if (m) meta[m[1].toLowerCase()] = m[2].trim();
    });

    const sectionsRaw = rest.join('\n');
    const sections = {};
    let current = null;
    sectionsRaw.split('\n').forEach(l => {
        const m = l.match(/^##\s+(.*)$/);
        if (m) {
            current = m[1].toLowerCase();
            sections[current] = [];
        } else if (current) {
            sections[current].push(l);
        }
    });

    // 読めなかった原稿から空のページを作らない
    for (const k of ['title', 'lead', 'source', 'complexity']) if (!meta[k]) throw new Error(`${file}: ${k} がない`);
    for (const k of ['定義', '疑似コード', '凡例', '問題']) if (!(sections[k] || []).some(l => l.trim())) throw new Error(`${file}: 「${k}」が空`);

    // 定義（パラグラフ）
    const defParagraphs = (sections['定義'] || [])
        .join('\n')
        .trim().split(/\n\s*\n/)
        .map(p => `<p>${codeSpan(p.trim())}</p>`).join('\n');

    // 疑似コード
    const pseudoLines = (sections['疑似コード'] || [])
        .filter(l => l.trim() !== '')
        .map(line => {
            const bar = line.indexOf('|');
            const realKey = line.slice(0, bar).trim();
            const realTxt = line.slice(bar + 1);
            const body = realTxt.trimStart(), indent = realTxt.length - body.length; // 折り返した行も字下げをそろえる
            return `<span class="line" data-key="${escapeHTML(realKey)}"${indent ? ` style="--indent: ${indent}"` : ''}>${codeSpan(body)}</span>`;
        }).join('');

    // 用語
    const terms = (sections['用語'] || []).map(l => {
        const idx = l.indexOf(': ');
        if (idx !== -1) {
            const term = l.slice(0, idx).trim();
            const desc = l.slice(idx + 2).trim();
            return { term, desc };
        }
        return null;
    }).filter(Boolean);

    // 凡例
    const legends = (sections['凡例'] || []).map(l => {
        const idx = l.indexOf(': ');
        if (idx !== -1) {
            const ks = l.slice(0, idx).trim().split(/\s+/);
            const kind = ks[0];
            const states = ks.slice(1);
            const classes = ['key', `k-${kind}`].concat(states.map(s => `s-${s}`)).join(' ');
            const txt = codeSpan(l.slice(idx + 2).trim());
            return `<li><span class="${classes}" aria-hidden="true"></span>${txt}</li>`;
        }
        return null;
    }).filter(Boolean).join('\n');

    // 問題
    const problems = (sections['問題'] || []).map(l => {
        let line = l.trim();
        // Drop optional status
        line = line.replace(/^- (\[[x ]\] )?/, '');
        const m = line.match(/^\[([^\]]+)\]\(([^)]+)\)(?:\s+(.*))?$/);
        if (m) {
            return {
                title: m[1],
                url: m[2],
                note: m[3] ? m[3].trim() : ''
            };
        }
        return null;
    }).filter(Boolean);

    return {
        name,
        title: meta['title'] || name,
        lead: meta['lead'] || '',
        source: meta['source'] || '',
        branch: meta['branch'] || '',
        category: meta['category'] || '',
        complexity: meta['complexity'] || '',
        defParagraphs,
        pseudoLines,
        terms,
        legends,
        problems,
        algoExists: fs.existsSync(path.join(ROOT, 'docs', 'visualizer', name, 'algo.js'))
    };
});

// ページをビルド
pages.forEach(page => {
    if (!page.algoExists) {
        console.log(`skip ${page.name}`);
        return;
    }

    const outDir = path.join(ROOT, 'docs', 'visualizer', page.name);
    if (!fs.existsSync(outDir)) fs.mkdirSync(outDir, { recursive: true });

    const lines = [
        '<!DOCTYPE html>',
        '<html lang="ja">',
        '<head>',
        '    <meta charset="utf-8">',
        '    <meta name="viewport" content="width=device-width, initial-scale=1">',
        `    <title>${codeSpan(page.title)} ビジュアライザ</title>`,
        '    <link rel="icon" href="data:,">',
        '    <link rel="stylesheet" href="../common/style.css">',
        '    <link rel="stylesheet" href="../common/views.css">',
        '</head>',
        '<body>',
        '<header class="page-head">',
        '    <p class="back"><a href="../../">アルゴリズム一覧</a><a href="#definition">定義と計算量</a><a href="#notes">用語と練習問題</a></p>',
        `    <h1>${codeSpan(page.title)}</h1>`,
        `    <p>${codeSpan(page.lead)}</p>`,
        '</header>',
        '<main class="layout">',
        '    <div class="col-main">',
        '        <div class="toolbar">',
        '            <label for="preset">データ</label>',
        '            <select id="preset"></select>',
        '            <button type="button" id="btn-random">ランダム</button>',
        '        </div>',
        '        <div class="controls">',
        '            <button type="button" id="btn-first">最初</button>',
        '            <button type="button" id="btn-prev">戻る</button>',
        '            <button type="button" id="btn-play" class="primary">再生</button>',
        '            <button type="button" id="btn-next">進む</button>',
        '            <button type="button" id="btn-last">最後</button>',
        '            <input type="range" id="seek" min="0" value="0" aria-label="ステップ">',
        '            <output id="step-count"></output>',
        '            <span class="speed"><label for="speed">速さ</label>',
        '            <select id="speed">',
        '                <option value="2200">遅い</option>',
        '                <option value="1200" selected>ふつう</option>',
        '                <option value="500">速い</option>',
        '            </select></span>',
        '        </div>',
        '        <p id="message" class="message" aria-live="polite"></p>',
        '        <div class="canvas" id="main-view"></div>',
        `        <ul class="legend">${page.legends}</ul>`,
        '        <p class="hint">← → キーで 1 ステップずつ、スペースキーで再生と停止。</p>',
        '        <details class="editor">',
        '            <summary>自分で入力する</summary>',
        '            <label for="graph-input" id="input-help"></label>',
        '            <textarea id="graph-input" rows="7" spellcheck="false"></textarea>',
        '            <p id="input-error" class="error" role="alert"></p>',
        '            <button type="button" id="btn-apply">この入力で始める</button>',
        '        </details>',
        '    </div>',
        '    <div class="col-side">',
        '        <section>',
        '            <h2>疑似コード</h2>',
        `            <pre id="pseudo" tabindex="0" aria-label="疑似コード">${page.pseudoLines}</pre>`,
        '        </section>',
        '        <div id="side-views" class="col-side"></div>',
        '    </div>',
        '</main>',
        '<section class="definition" id="definition">',
        `    <h2>定義</h2>`,
        `    ${page.defParagraphs}`,
        `    <p>計算量: ${codeSpan(page.complexity)}</p>`,
        '</section>',
        '<section class="notes" id="notes">',
    ];

    // 用語
    if (page.terms.length > 0) {
        lines.push('    <h2>用語</h2>');
        lines.push('    <dl>');
        page.terms.forEach(t => {
            lines.push(`        <dt><code>${codeSpan(t.term)}</code></dt>`);
            lines.push(`        <dd>${codeSpan(t.desc)}</dd>`);
        });
        lines.push('    </dl>');
    }

    // 問題
    if (page.problems.length > 0) {
        lines.push('    <h2>練習問題</h2>');
        lines.push('    <ul class="problems">');
        page.problems.forEach(p => {
            const note = p.note ? `<span class="note">${codeSpan(p.note)}</span>` : '';
            lines.push(`        <li><a href="${codeSpan(p.url)}" target="_blank" rel="noopener">${codeSpan(p.title)}</a>${note}</li>`);
        });
        lines.push('    </ul>');
    }

    // ソースリンク
    const srcUrl = sourceUrl(page.source, page.branch || page.name);
    if (srcUrl) {
        lines.push(`    <p class="source">C++ の実装: <a href="${srcUrl}">${escapeHTML(page.source)}</a></p>`);
    }

    lines.push('</section>');
    // スクリプト
    lines.push('    <script src="../common/helpers.js"></script>');
    lines.push('    <script src="../common/views.js"></script>');
    lines.push('    <script src="../common/core.js"></script>');
    lines.push('    <script src="algo.js"></script>');
    lines.push('</body>');
    lines.push('</html>');

    const html = lines.join('\n') + '\n';
    fs.writeFileSync(path.join(outDir, 'index.html'), html, 'utf8');
});

// インデックスページ作成
const categories = {
    Graph: 'グラフ',
    Tree: '木',
    DataStructure: 'データ構造',
    String: '文字列',
    Math: '数学',
    Convolution: '畳み込み',
    Geometry: '幾何',
    Misc: 'その他',
    Quantum: '量子'
};

const indexPages = {};
pages.filter(p => p.algoExists).forEach(p => {
    const src = p.source || '';
    const firstDir = p.category || src.split('/')[0];
    const cat = categories[firstDir] || categories.Misc;
    (indexPages[cat] = indexPages[cat] || []).push(p);
});

const indexLines = [
    '<!DOCTYPE html>',
    '<html lang="ja">',
    '<head>',
    '    <meta charset="utf-8">',
    '    <meta name="viewport" content="width=device-width, initial-scale=1">',
    '    <title>アルゴリズムのビジュアライザ</title>',
    '    <link rel="icon" href="data:,">',
    '    <link rel="stylesheet" href="visualizer/common/style.css">',
    '    <link rel="stylesheet" href="visualizer/common/views.css">',
    '</head>',
    '<body>',
    '<header class="page-head">',
    '    <h1>アルゴリズムのビジュアライザ</h1>',
    '    <p>競プロで使うアルゴリズムを、1 ステップずつ動かして見る。ソースは <a href="https://github.com/110souhei/memo">memo</a> にある。</p>',
    '</header>',
    '<main class="catalog">'
];

// カテゴリ順
const order = ['Graph', 'Tree', 'DataStructure', 'String', 'Math', 'Convolution', 'Geometry', 'Misc', 'Quantum'];
order.forEach(catKey => {
    const catName = categories[catKey];
    const pagesInCat = indexPages[catName];
    if (!pagesInCat) return;
    indexLines.push('    <section>');
    indexLines.push(`        <h2>${catName}</h2>`);
    indexLines.push('        <ul class="pages">');
    pagesInCat
        .sort((a, b) => a.name.localeCompare(b.name))
        .forEach(p => {
            indexLines.push(`            <li><a href="visualizer/${p.name}/">${codeSpan(p.title)}</a><p>${codeSpan(p.lead)}</p></li>`);
        });
    indexLines.push('        </ul>');
    indexLines.push('    </section>');
});

indexLines.push('</main>');
indexLines.push('</body>');
indexLines.push('</html>');

const indexHtml = indexLines.join('\n') + '\n';
fs.writeFileSync(path.join(ROOT, 'docs', 'index.html'), indexHtml, 'utf8');

// 統計
const built = pages.filter(p => p.algoExists).length;
console.log(`built ${built}`);
