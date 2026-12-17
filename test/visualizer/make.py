"""ページをまとめて作る。使い方: python make.py <名前>... [--force]

pages/<名前>.md から、localgen (ローカル LLM) に algo.js と愚直解 brute/<名前>.js を書かせ、
check.js が落ちたら、その内容を渡して直させる。最後に HTML を作り直し、ブラウザで調べる。
"""
import os, re, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.abspath(os.path.join(HERE, '../..'))
LOCALGEN = os.environ.get('LOCALGEN', 'D:/memo/.claude/localgen/localgen.py')
TRIES = 4

def run(*cmd):
    r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, encoding='utf-8', errors='replace')
    return r.returncode == 0, (r.stdout + r.stderr).strip()

def gen(path, task, *refs):
    with tempfile.NamedTemporaryFile('w', suffix='.md', delete=False, encoding='utf-8') as f: f.write(task)
    ok, out = run(sys.executable, LOCALGEN, 'file', path, '--task-file', f.name, '--allow-shrink', *[x for r in refs for x in ('--ref', r)])
    os.unlink(f.name)
    return ok

def make(name, force):
    page = open(f'{HERE}/pages/{name}.md', encoding='utf-8').read()
    algo, brute = f'docs/visualizer/{name}/algo.js', f'test/visualizer/brute/{name}.js'
    intro = 'This is the page file of one visualizer. Follow the contract.\n\n' + page.split('\n## 愚直解')[0]
    if force or not os.path.exists(f'{ROOT}/{brute}'):
        gen(brute, 'Write a Node module (CommonJS, 4-space indent, no comments needed): `module.exports = input => result;` It is a slow but obviously correct solution, used to test a faster one. '
            'Do not use the algorithm named in the title.\n\nTitle: ' + re.search(r'title: (.*)', page)[1] + '\n' + page.split('\n## 愚直解')[1].strip())
    if force or not os.path.exists(f'{ROOT}/{algo}'):
        refs = ['test/visualizer/contract.md'] + (['docs/visualizer/scc/algo.js'] if name != 'scc' and os.path.exists(f'{ROOT}/docs/visualizer/scc/algo.js') else [])
        gen(algo, f'Write `algo.js` of the page `{name}`. The reference `docs/visualizer/scc/algo.js` shows the style and quality that is expected. ' + intro, *refs)
        gen(algo, f'Review `algo.js` of the page `{name}` against its page file and the contract, sentence by sentence, and fix every deviation: preset names, texts and positions; views (type, name, order, rows, head); '
            'which element has which state in which step (states of finished elements must stay in later steps); every message exactly as specified with the variable names replaced by their values; the keys in `at`. Keep what is right.\n\n' + intro, *refs)
    for i in range(TRIES + 1):
        ok, out = run('node', 'test/visualizer/check.js', name)
        if ok or i == TRIES: return ok, i, out
        gen(algo, f'`algo.js` of the page `{name}` fails its check. Find the cause and fix it; keep everything else.\n\nThe check says:\n{out[:1500]}\n\n' + intro, 'test/visualizer/contract.md')

names = [a for a in sys.argv[1:] if not a.startswith('--')]
good = []
for n in names:
    ok, tries, out = make(n, '--force' in sys.argv)
    print(f'[{tries} repairs] {out[:700]}', flush=True)
    if ok: good.append(n)
print(run('node', 'test/visualizer/build.js')[1], flush=True)
if good: print(run('node', 'test/visualizer/check.js', '--browser', *good)[1], flush=True)
