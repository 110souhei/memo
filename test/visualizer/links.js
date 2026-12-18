// 練習問題のリンクが開けて、題名が合うかを調べる。使い方: node links.js <名前>...
const fs = require('fs'), path = require('path');
const norm = s => s.normalize('NFKC').toLowerCase().replace(/&#\d+;|&[a-z]+;|[^a-z0-9ぁ-んァ-ヶ一-龠]/g, '');
(async () => {
    let bad = 0;
    for (const name of process.argv.slice(2)) {
        const md = fs.readFileSync(path.join(__dirname, 'pages', name + '.md'), 'utf8');
        for (const [, title, url] of md.matchAll(/^- (?:\[[ x]\] )?\[(.*?)\]\((.*?)\)/gm)) {
            const want = norm(title.split(' - ').pop());
            let got = '', status = '';
            try {
                // AOJ は問題文の見出し、Library Checker は問題の id があるかで調べる
                const aoj = url.match(/onlinejudge\/description\.jsp\?id=(\w+)/), lc = url.match(/judge\.yosupo\.jp\/problem\/(\w+)/);
                const real = lc ? 'https://api.github.com/repos/yosupo06/library-checker-problems/git/trees/master?recursive=1' : url;
                const r = await fetch(real, { headers: { 'user-agent': 'Mozilla/5.0' } }); status = r.status;
                const body = await r.text();
                if (aoj) got = ((body.match(/<H1>([\s\S]*?)<\/H1>/) || [])[1] || '').replace(/<[^>]*>/g, ' ');
                else if (lc) got = body.includes(`/${lc[1]}/info.toml`) ? title : '';
                else got = (body.match(/<title>(.*?)<\/title>/s) || [])[1] || '';
            } catch (e) { status = e.message; }
            const ok = status === 200 && norm(got).includes(want);
            if (!ok) bad++;
            console.log(`${ok ? 'ok  ' : 'NG  '} ${name}: ${title} -> ${status} ${got.trim().slice(0, 60)}`);
            await new Promise(r => setTimeout(r, 400));
        }
    }
    process.exit(bad ? 1 : 0);
})();
