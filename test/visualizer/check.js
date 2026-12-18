// ビジュアライザの検査。使い方: node check.js [--browser] <名前>...
//   既定      : algo.js を Node で動かし、ステップの形と、愚直解 (brute/<名前>.js) との一致を調べる
//   --browser : 全ページを Chrome で開いて操作し、エラーを調べてスクリーンショットを shots/ に残す
const fs = require('fs'), path = require('path'), vm = require('vm');
const ROOT = path.resolve(__dirname, '../..'), PAGES = path.join(ROOT, 'docs/visualizer');
const read = p => fs.readFileSync(p, 'utf8');
const STATES = ['active', 'done', 'range', 'cur', 'off', 'use', 'alt', 'skip', 'now'];
const TYPES = { graph: ['nodes', 'edges'], tree: ['nodes'], plane: ['points'], bars: ['values'], table: ['rows'], list: ['items'] };

function load(name) {
    // localgen がファイルに残すことのある ``` の行を取り除く
    for (const p of [path.join(PAGES, name, 'algo.js'), path.join(__dirname, 'brute', name + '.js')]) {
        const s = read(p), t = s.replace(/^```.*\r?\n?/gm, '');
        if (s !== t) fs.writeFileSync(p, t);
    }
    let algo = null;
    const ctx = vm.createContext({ console, structuredClone, __set: a => { algo = a; } });
    vm.runInContext(read(path.join(PAGES, 'common/helpers.js')) + ';Viz.define = __set;\n' + read(path.join(PAGES, name, 'algo.js')), ctx, { filename: name + '/algo.js', timeout: 5000 });
    if (!algo) throw new Error('Viz.define was not called');
    const md = read(path.join(__dirname, 'pages', name + '.md'));
    const pseudo = md.split('## 疑似コード')[1].split('\n## ')[0];
    const legend = [...((md.split('## 凡例')[1] || '').split('\n## ')[0]).matchAll(/^(node|edge|cell|bar|box|point|polygon)((?: [a-z]+)+): /gm)].map(m => m[1] + m[2]);
    // 無限ループで検査が止まらないように、時間を区切って呼ぶ
    const call = (what, f) => {
        ctx.__f = f;
        try { return vm.runInContext('__f()', ctx, { timeout: 5000 }); }
        catch (e) { throw e.code === 'ERR_SCRIPT_EXECUTION_TIMEOUT' ? new Error(`${what} does not finish within 5 seconds: there is an infinite loop`) : e; }
    };
    return { algo, call, legend, keys: new Set([...pseudo.matchAll(/^([a-z0-9]+)\|/gm)].map(m => m[1])) };
}

function checkItem(x, where) {
    if (x === undefined) throw new Error(`${where} is undefined`);
    if (typeof x === 'number' && Number.isNaN(x)) throw new Error(`${where} is NaN`);
    if (x === null || typeof x !== 'object') return;
    for (const w of String(x.state || '').split(' ').filter(Boolean)) if (!STATES.includes(w)) throw new Error(`${where}: unknown state "${w}"`);
    if (x.group !== undefined && !(Number.isInteger(x.group) && x.group >= 0)) throw new Error(`${where}: group must be an integer >= 0, got ${x.group}`);
    for (const k of ['label', 'sub', 'edgeLabel', 'v']) if (/undefined|NaN|Infinity|\[object/.test(String(x[k] ?? ''))) throw new Error(`${where}.${k} = ${x[k]}`);
}

function checkViews(views, first) {
    if (!Array.isArray(views) || !views.length) throw new Error('views must be a non-empty array');
    const shape = views.map(v => v.type + ':' + v.name).join(' | ');
    if (first && shape !== first) throw new Error(`views changed between steps: "${first}" -> "${shape}"`);
    for (const v of views) {
        const at = `view "${v.name}"`;
        if (!TYPES[v.type]) throw new Error(`${at}: unknown type ${v.type}`);
        for (const k of TYPES[v.type]) if (!Array.isArray(v[k])) throw new Error(`${at}: ${k} must be an array`);
        const n = (v.nodes || []).length;
        (v.nodes || []).forEach((x, i) => {
            checkItem(x, `${at} nodes[${i}]`);
            if (String(x.sub ?? '').length > 7) throw new Error(`${at} nodes[${i}].sub is too long: ${x.sub}`);
            if (v.type === 'tree' && !(Number.isInteger(x.parent) && x.parent >= -1 && x.parent < n && x.parent !== i)) throw new Error(`${at} nodes[${i}].parent = ${x.parent}`);
        });
        for (const k of ['edges', 'links']) (v[k] || []).forEach((x, i) => {
            checkItem(x, `${at} ${k}[${i}]`);
            if (!(x.u >= 0 && x.u < n && x.v >= 0 && x.v < n)) throw new Error(`${at} ${k}[${i}]: bad ends ${x.u}, ${x.v}`);
        });
        (v.points || []).concat(v.circles || []).forEach((x, i) => { checkItem(x, `${at} points[${i}]`); if (!Number.isFinite(x.x) || !Number.isFinite(x.y)) throw new Error(`${at} points[${i}]: x, y must be numbers`); });
        (v.lines || []).forEach((x, i) => { checkItem(x, `${at} lines[${i}]`); if (![...x.from, ...x.to].every(Number.isFinite)) throw new Error(`${at} lines[${i}]: from, to must be [x, y]`); });
        (v.polygons || []).forEach((x, i) => { checkItem(x, `${at} polygons[${i}]`); if (!x.points.flat().every(Number.isFinite)) throw new Error(`${at} polygons[${i}]: points must be [[x, y], ...]`); });
        (v.values || []).forEach((x, i) => { checkItem(x, `${at} values[${i}]`); if (!(x.v >= 0)) throw new Error(`${at} values[${i}].v = ${x.v}`); });
        (v.boxes || []).forEach((x, i) => { checkItem(x, `${at} boxes[${i}]`); if (!(x.from >= 0 && x.to < v.values.length && x.from <= x.to && x.height >= 0)) throw new Error(`${at} boxes[${i}]: from ${x.from}, to ${x.to}, height ${x.height}`); });
        (v.items || []).forEach((x, i) => { checkItem(x, `${at} items[${i}]`); if (x && typeof x === 'object' && !('v' in x)) throw new Error(`${at} items[${i}]: an object item must have the key v (the value shown)`); });
        (v.rows || []).forEach((r, i) => {
            if (!Array.isArray(r.cells)) throw new Error(`${at} rows[${i}].cells must be an array`);
            for (let j = 0; j < r.cells.length; j++) checkItem(r.cells[j], `${at} rows[${i}].cells[${j}]`);
            for (let j = 0; j < r.cells.length; j++) if (r.cells[j] && typeof r.cells[j] === 'object' && !('v' in r.cells[j])) throw new Error(`${at} rows[${i}].cells[${j}]: an object cell must have the key v (the value shown)`);
            if (v.head && r.cells.length !== v.head.length) throw new Error(`${at} rows[${i}] has ${r.cells.length} cells but head has ${v.head.length}`);
        });
    }
    return shape;
}

// ビューに出てくる「種類 状態」を集める (凡例にあるのに一度も出ないものを見つけるため)
function collect(views, seen) {
    const add = (kind, x) => { if (x && typeof x === 'object') for (const w of String(x.state || '').split(' ').filter(Boolean)) seen.add(kind + ' ' + w); };
    for (const v of views) {
        for (const [k, list] of [['node', v.nodes], ['edge', v.edges], ['edge', v.links], ['edge', v.lines], ['edge', v.circles], ['bar', v.values], ['box', v.boxes], ['point', v.points], ['polygon', v.polygons], ['cell', v.items]]) for (const x of list || []) add(k, x);
        for (const x of v.nodes || []) add('edge', { state: x.edgeState });
        for (const r of v.rows || []) for (const x of r.cells) add('cell', x);
    }
}

function checkNode(name, runs = 300) {
    const seen = new Set(), { algo, call, keys, legend } = load(name), used = new Set(), lens = [];
    for (const k of ['inputHelp', 'presets', 'random', 'parse', 'run']) if (!algo[k]) throw new Error(`Viz.define: ${k} is missing`);
    for (const p of algo.presets) if (!p.text || /random|ランダム|乱数/i.test(p.name)) throw new Error(`remove the preset "${p.name}": "Random" in the page file describes the function random(), it is not a preset`);
    const brute = require(path.join(__dirname, 'brute', name + '.js'));
    const texts = algo.presets.map(p => p.text).concat(Array.from({ length: runs }, () => call('random()', () => algo.random())));
    const results = new Set();
    texts.forEach((text, t) => {
        const label = t < algo.presets.length ? `preset "${algo.presets[t].name}"` : 'random input', steps = [];
        let prevAt = null;
        let shape = null;
        try {
            const input = algo.parse(text), copy = structuredClone(input);
            const result = call('run()', () => algo.run(input, (at, msg, views) => {
                const i = steps.length;
                try {
                    for (const k of [].concat(at)) { if (!keys.has(k)) throw new Error(`unknown pseudo-code key "${k}"`); used.add(k); }
                    if (typeof msg !== 'string' || !msg || /undefined|NaN|\[object|Infinity/.test(msg)) throw new Error(`bad message: ${msg}`);
                    const left = msg.match(/\[[a-z]( [-+] \w+)?\]|(^|[\s(、])[a-z] (→|- [a-z]\b)|→ [a-z]\b|\b(old|new)\b/);
                    if (left && !/^[a-z]+$/i.test(text.trim())) throw new Error(`the message still has a variable name ("${left[0].trim()}") where the value must be: ${msg}`);
                    if (!/[。」)]$/.test(msg)) throw new Error(`the message must end with 。: ${msg}`);
                    if (/。 /.test(msg)) throw new Error(`no space after 。 in Japanese: ${msg}`);
                    if (/[\d\w)] ので/.test(msg)) throw new Error(`write なので after a number or a name, not ので: ${msg}`);
                    if (/^(初期状態|初期化|開始)。$/.test(msg)) throw new Error(`a step that only says "${msg}" is not in the page file: remove it, or say what the first state is`);
                    if (i > 0 && steps[i - 1] === msg && prevAt !== null && ![].concat(at).some(k => prevAt.split(',').includes(k))) throw new Error(`two steps in a row say the same thing: one step may have several keys in \`at\`, e.g. ['a', 'b'] (${msg})`);
                    shape = checkViews(structuredClone(views), shape);
                    collect(views, seen);
                    if (t < algo.presets.length && algo.presets[t].pos && views[0].type !== 'graph') throw new Error('remove pos from the presets: it is only for a main view of type graph');
                    if (t < algo.presets.length && algo.presets[t].pos && algo.presets[t].pos.some(([x, y]) => !(34 <= x && x <= 686 && 34 <= y && y <= 406))) throw new Error(`preset "${algo.presets[t].name}": every pos must be inside x 34..686, y 34..406 (the graph box is 720 x 440)`);
                    if (t < algo.presets.length && algo.presets[t].pos && algo.presets[t].pos.length !== views[0].nodes.length) throw new Error('pos must have one [x, y] per node');
                } catch (e) { throw new Error(`step ${i} ("${msg}"): ${e.message}`); }
                steps.push(msg); prevAt = [].concat(at).join(',');
                if (steps.length > 600) throw new Error('more than 600 steps');
            }));
            const want = JSON.stringify(call('the brute force', () => brute(copy, structuredClone(result)))), got = JSON.stringify(result);
            if (want !== got) throw new Error(`wrong result ${got}, brute force says ${want}`);
            if (t >= algo.presets.length) results.add(got);
            if (t < algo.presets.length) lens.push(steps.length);
        } catch (e) { throw new Error(`${label}\n${text}\n-> ${e.message}\n${(e.stack || '').split('\n').filter(l => l.includes('algo.js')).slice(0, 2).join('\n')}`); }
    });
    // run と愚直解が同じように間違えて (答えが 0 や [] のまま) 通るのを防ぐ
    if (runs >= 20 && results.size === 1) throw new Error(`run() returns the same result ${[...results][0]} for every random input: it must return the answer described under "Result"`);
    for (const bad of ['', 'x y z', '0', '-1 -1', '99 99', '3 1\n0 9 9 9']) {
        try { call('parse() or run()', () => algo.run(algo.parse(bad), () => { })); } catch (e) { if (!/[぀-ヿ一-鿿]/.test(e.message)) throw new Error(`bad input ${JSON.stringify(bad)} gives a non-Japanese error: ${e.message}`); }
    }
    const unused = [...keys].filter(k => !used.has(k)), unseen = legend.filter(l => !l.split(' ').slice(1).every(w => seen.has(l.split(' ')[0] + ' ' + w)));
    if (unused.length) throw new Error(`these pseudo-code keys are never passed in \`at\`: ${unused.join(', ')}`);
    if (unseen.length) throw new Error(`the legend explains these states, but no view ever has them: ${unseen.join(', ')}`);
    // 凡例にない状態は、説明文だけで意味がわかるか目で確かめる (いま見ている要素の cur, now と、答えのマスの done は除く)
    const known = new Set(legend.flatMap(l => l.split(' ').slice(1).map(w => l.split(' ')[0] + ' ' + w)));
    const extra = [...seen].filter(x => !known.has(x) && !/ (cur|now)$|^cell done$/.test(x));
    return `${texts.length} inputs ok, preset steps ${lens.join('/')}${extra.length ? ' (not in the legend: ' + extra.join(', ') + ')' : ''}`;
}

async function browser(names) {
    const { spawn } = require('child_process'), http = require('http'), os = require('os');
    const sleep = ms => new Promise(r => setTimeout(r, ms));
    const MIME = { '.html': 'text/html', '.js': 'text/javascript', '.css': 'text/css' };
    const server = http.createServer((q, r) => {
        let p = path.join(ROOT, 'docs', decodeURIComponent(q.url.split('?')[0])); if (p.endsWith(path.sep)) p += 'index.html';
        fs.readFile(p, (e, d) => { r.writeHead(e ? 404 : 200, { 'content-type': MIME[path.extname(p)] || 'text/plain' }); r.end(d || ''); });
    });
    await new Promise(r => server.listen(0, '127.0.0.1', r));
    const base = `http://127.0.0.1:${server.address().port}/`, shots = path.join(__dirname, 'shots');
    fs.mkdirSync(shots, { recursive: true });
    const prof = fs.mkdtempSync(path.join(os.tmpdir(), 'viz-'));
    const chrome = spawn(process.env.CHROME || 'C:/Program Files/Google/Chrome/Application/chrome.exe', ['--headless=new', '--remote-debugging-port=0', '--user-data-dir=' + prof, '--no-first-run', '--hide-scrollbars', 'about:blank'], { stdio: 'ignore' });
    let port; for (let i = 0; i < 100 && !port; i++) { await sleep(100); try { port = read(path.join(prof, 'DevToolsActivePort')).split('\n')[0]; } catch { } }
    const tab = (await (await fetch(`http://127.0.0.1:${port}/json`)).json()).find(t => t.type === 'page');
    const ws = new WebSocket(tab.webSocketDebuggerUrl); await new Promise(r => { ws.onopen = r; });
    let id = 0, errors = []; const wait = {};
    ws.onmessage = e => {
        const m = JSON.parse(e.data); if (m.id) wait[m.id](m);
        if (m.method === 'Runtime.exceptionThrown') errors.push(m.params.exceptionDetails.exception?.description || m.params.exceptionDetails.text);
        if (m.method === 'Log.entryAdded') errors.push(m.params.entry.text + ' ' + (m.params.entry.url || ''));
    };
    const send = (method, params = {}) => new Promise(r => { wait[++id] = r; ws.send(JSON.stringify({ id, method, params })); });
    const ev = async x => { const r = await send('Runtime.evaluate', { expression: `(()=>{${x}})()`, returnByValue: true }); if (r.result.exceptionDetails) errors.push(r.result.exceptionDetails.exception?.description); return r.result.result?.value; };
    const size = (w, h, mobile) => send('Emulation.setDeviceMetricsOverride', { width: w, height: h, deviceScaleFactor: 1, mobile: !!mobile });
    const shot = async f => fs.writeFileSync(path.join(shots, f + '.png'), Buffer.from((await send('Page.captureScreenshot', { format: 'png' })).result.data, 'base64'));
    const key = async (k, code) => { for (const type of ['keyDown', 'keyUp']) await send('Input.dispatchKeyEvent', { type, key: k, code }); };
    for (const m of ['Runtime', 'Log', 'Page']) await send(m + '.enable');
    let ok = true;
    for (const arg of names) {
        const [name, preset] = arg.split(':');   // scc:2 なら、mid と end の画像を 2 番目 (0 始まり) の例で撮る
        errors = [];
        const expect = (c, t) => { if (!c) errors.push(t); };
        const count = () => ev(`return document.getElementById('step-count').textContent`);
        const seek = f => ev(`const s=document.getElementById('seek');s.value=Math.round(s.max*${f});s.dispatchEvent(new Event('input',{bubbles:true}))`);
        await size(1280, 1000); await send('Page.navigate', { url: base + 'visualizer/' + name + '/' }); await sleep(400);
        expect(/^0 \/ \d+/.test(await count()), 'page did not start: ' + await count());
        expect(await ev(`return document.getElementById('main-view').getBoundingClientRect().top`) < 330, 'the drawing starts too low on the screen');
        await key('ArrowRight', 'ArrowRight'); expect(/^1 \//.test(await count()), 'arrow key does not step');
        await ev(`document.getElementById('speed').value='500';document.getElementById('btn-play').click()`); await sleep(650);
        expect(/^2 \//.test(await count()), 'play does not step: ' + await count()); await ev(`document.getElementById('btn-play').click()`);
        if (preset) await ev(`const s=document.getElementById('preset');s.selectedIndex=${preset};s.dispatchEvent(new Event('change',{bubbles:true}))`);
        await seek(0.6); await shot(name + '-mid'); await seek(1); await shot(name + '-end');
        const n = await ev(`return document.getElementById('preset').options.length-1`);
        for (let i = 0; i < n; i++) {
            await ev(`const s=document.getElementById('preset');s.selectedIndex=${i};s.dispatchEvent(new Event('change',{bubbles:true}))`);
            for (const f of [0, 0.3, 0.7, 1]) await seek(f);
        }
        for (let i = 0; i < 5; i++) { await ev(`document.getElementById('btn-random').click()`); await seek(1); }
        await ev(`document.getElementById('graph-input').value='?';document.getElementById('btn-apply').click()`);
        expect(await ev(`return document.getElementById('input-error').textContent`), 'no message for bad input');
        expect((await ev(`return document.getElementById('input-error').textContent.replace(/「[^」]*」/g, '').match(/[a-zA-Z]{6,}/)`)) === null, 'raw error text shown');
        await ev(`const s=document.getElementById('preset');s.selectedIndex=0;s.dispatchEvent(new Event('change',{bubbles:true}))`); await seek(0.6);
        for (const w of [1280, 375]) { await size(w, 900, w < 500); await sleep(80); const o = await ev(`return document.documentElement.scrollWidth-document.documentElement.clientWidth`); expect(o <= 0, `page is ${o}px too wide at ${w}px`); }
        await shot(name + '-mobile');
        console.log(`${errors.length ? 'FAIL' : 'ok  '} browser ${name}`); for (const e of [...new Set(errors)].slice(0, 4)) console.log('     ' + String(e).split('\n').slice(0, 3).join('\n     '));
        if (errors.length) ok = false;
    }
    errors = []; await size(1280, 1000); await send('Page.navigate', { url: base }); await sleep(300); await shot('_index');
    ws.close(); chrome.kill(); server.close(); await sleep(500); try { fs.rmSync(prof, { recursive: true, force: true }); } catch { }
    return ok;
}

(async () => {
    const args = process.argv.slice(2), names = args.filter(a => !a.startsWith('--'));
    let ok = true;
    if (args.includes('--browser')) ok = await browser(names);
    else for (const n of names) { try { console.log(`ok   ${n}: ${checkNode(n)}`); } catch (e) { ok = false; console.log(`FAIL ${n}: ${e.message}`); } }
    process.exit(ok ? 0 : 1);
})();
