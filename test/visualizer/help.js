// 原稿の `inputHelp: ...` の文を、そのまま algo.js に写す (ローカル LLM は言い換えてしまうため)。使い方: node help.js [名前...]
const fs = require('fs'), path = require('path');
const pages = path.join(__dirname, 'pages'), docs = path.resolve(__dirname, '../../docs/visualizer');
const str = `(?:'(?:[^'\\\\]|\\\\.)*'|"(?:[^"\\\\]|\\\\.)*"|\`(?:[^\`\\\\]|\\\\.)*\`)`;
const names = process.argv.slice(2).length ? process.argv.slice(2) : fs.readdirSync(pages).map(f => f.slice(0, -3));
for (const n of names) {
    const file = path.join(docs, n, 'algo.js'), help = fs.readFileSync(path.join(pages, n + '.md'), 'utf8').match(/^.*?inputHelp: *([^\r\n]+)/m);
    if (!help || !fs.existsSync(file)) continue;
    const src = fs.readFileSync(file, 'utf8');
    const out = src.replace(new RegExp(`inputHelp:\\s*${str}(?:\\s*\\+\\s*${str})*`), () => `inputHelp: '${help[1].trim().replace(/[\\']/g, '\\$&')}'`);
    if (out !== src) { fs.writeFileSync(file, out); console.log(`inputHelp を直した: ${n}`); }
}
