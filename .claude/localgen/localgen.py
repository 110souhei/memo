#!/usr/bin/env python3
"""localgen: コード生成をローカルの gpt-oss-20b (Ollama) に任せるハーネス。

Claude は短い仕様を書いて渡し、最後の短いレポートだけを読む。ローカル LLM がコードを書き、
g++ の構文チェックとストレステスト (gen / sol / naive) で確かめ、失敗したらエラーを渡して直させる。
プロンプト・思考・出力・失敗した入力は work_dir/runs/<日時>-<種類>-<名前>/ に残る。
ライブラリのパスが .py なら Python のモジュールとして扱い (Qiskit など)、テストも gen.py / sol.py / naive.py にする。

  python .claude/localgen/localgen.py lib <spec.md>              ライブラリ・テスト・docs を一式作る
  python .claude/localgen/localgen.py file <path> --task "..."   1 ファイルを新規作成・書き換え
  python .claude/localgen/localgen.py test test/<name>            ストレステストだけ (LLM なし)
  python .claude/localgen/localgen.py snippet <lib>               cpp.json にスニペットを登録 (LLM なし)
  python .claude/localgen/localgen.py doctor                      Ollama・モデル・g++ を確かめる

標準ライブラリだけで動く。設定は config.json、プロンプトは prompts/。
"""
import argparse
import collections
import concurrent.futures as cf
import datetime
import glob
import hashlib
import json
import math
import os
import posixpath
import re
import subprocess
import sys
import time
import urllib.error
import urllib.request

HERE = os.path.dirname(os.path.abspath(__file__))
CFG = json.load(open(os.path.join(HERE, 'config.json'), encoding='utf-8'))
WORK = os.path.abspath(os.environ.get('LOCALGEN_WORK') or CFG['work_dir'])
PRELUDE = os.path.normpath(os.path.join(HERE, '..', 'hooks', 'prelude.hpp'))
CATEGORIES = ('DataStructure', 'Graph', 'Math', 'String', 'Geometry', 'Misc')
LC_CATEGORIES = ('data_structure', 'graph', 'tree', 'string', 'number_theory', 'polynomial', 'convolution', 'math',
                 'linear_algebra', 'geo', 'enumerative_combinatorics', 'set_power_series', 'other')
NON_CPP = ('vimrc', 'README', 'LICENSE', 'Makefile')
EXIT_NAMES = {3221225477: 'access violation', 3221225725: 'stack overflow', 3221225620: 'integer divide by zero',
              3221226505: 'abort / buffer overrun', 3: 'abort (assert failed?)'}
LOWER = {'high': 'medium', 'medium': 'low', 'low': 'low'}
ROOT = os.getcwd()   # エラー表示でパスを短くするため
CODE_LANG = 'cpp'    # 'python' なら Python のライブラリ。lib_context / test_context が決める
PY = [sys.executable, '-X', 'utf8']

for _s in (sys.stdout, sys.stderr):
    try:
        _s.reconfigure(encoding='utf-8', errors='replace')
    except Exception:
        pass


# ---------------------------------------------------------------- 小物

def now():
    return time.time()


def read(path):
    with open(path, encoding='utf-8', errors='replace') as f:
        return f.read()


def eol_of(path):
    """既存ファイルの改行 (git の autocrlf で CRLF のことがある)。新しいファイルは LF。"""
    try:
        with open(path, 'rb') as f:
            return '\r\n' if b'\r\n' in f.read() else '\n'
    except OSError:
        return '\n'


def write(path, text, keep_eol=True):
    nl = eol_of(path) if keep_eol else '\n'
    os.makedirs(os.path.dirname(os.path.abspath(path)), exist_ok=True)
    with open(path, 'w', encoding='utf-8', newline=nl) as f:
        f.write(text)


def dur(sec):
    m, s = divmod(int(sec), 60)
    return f'{m}m{s:02d}s'


def nlines(text):
    return len(text.splitlines())


def clip(text, max_lines=60, max_chars=5000):
    ls = text.splitlines()
    out = '\n'.join(ls[:max_lines])[:max_chars]
    if len(ls) > max_lines or len(text) > max_chars:
        out += f'\n... (truncated: {len(ls)} lines in total)'
    return out


def fence(code, lang=None):
    return f'```{CODE_LANG if lang is None else lang}\n{code.rstrip()}\n```'


def section(title, code, max_lines=80, lang=None):
    if not code:
        return ''
    return f'\n# {title}\n{fence(clip(code, max_lines, 9000), lang)}\n'


def head_comments(code):
    out = []
    for line in code.splitlines():
        if line.strip().startswith('#' if CODE_LANG == 'python' else '//'):
            out.append(line)
        elif line.strip():
            break
    return '\n'.join(out)


def rel(path, base=None):
    return os.path.relpath(path, base or ROOT).replace('\\', '/')


def git(repo, *args):
    r = subprocess.run(['git', '-C', repo, *args], capture_output=True, text=True, encoding='utf-8', errors='replace')
    return r.stdout if r.returncode == 0 else None


def toplevel(start):
    out = git(start, 'rev-parse', '--show-toplevel')
    return os.path.normpath(out.strip()) if out else os.path.normpath(os.path.abspath(start))


def is_cpp(path):
    name = os.path.basename(path)
    ext = os.path.splitext(name)[1].lower()
    return ext in ('.cpp', '.hpp', '.h', '.cc') or (ext == '' and name not in NON_CPP)


def prompt(name, **kw):
    """Python のライブラリでは <name>_py.md があればそれを使い、共通のプロンプトの C++ の名前を読み替える。"""
    py = os.path.join(HERE, 'prompts', name + '_py.md')
    path = py if CODE_LANG == 'python' and os.path.exists(py) else os.path.join(HERE, 'prompts', name + '.md')
    text = re.sub(r'\{\{(\w+)\}\}', lambda m: str(kw.get(m.group(1), '')), read(path))
    if CODE_LANG == 'python':
        text = re.sub(r'\b(gen|sol|naive)\.cpp\b', r'\1.py', text).replace('```cpp', '```python')
    return text


def think(step):
    return CFG['think'].get(step, 'medium')


def repair_effort(attempt):
    """修正は repair、何度も失敗したら repair_hard。gpt-oss-20b の high は 9 割が上限まで考えて答えないので、既定ではどちらも medium。"""
    return think('repair') if attempt < CFG.get('escalate_after', 2) else think('repair_hard')


class Run:
    """1 回の実行。ログと LLM の入出力を work_dir/runs/ に残す。"""

    def __init__(self, kind, name):
        ts = datetime.datetime.now().strftime('%Y%m%d-%H%M%S')
        self.kind, self.name = kind, name
        self.dir = os.path.join(WORK, 'runs', f'{ts}-{kind}-{name}')
        os.makedirs(self.dir, exist_ok=True)
        self.t0 = now()
        self.calls = self.prompt_tokens = self.gen_tokens = 0
        self.repairs = collections.Counter()
        self.log_file = open(os.path.join(self.dir, 'log.txt'), 'a', encoding='utf-8')

    def log(self, msg, show=True):
        line = f'[{dur(now() - self.t0)}] {msg}'
        self.log_file.write(line + '\n')
        self.log_file.flush()
        if show:
            print(line, flush=True)

    def save(self, name, text):
        path = os.path.join(self.dir, name)
        write(path, text)
        return path

    def over_time(self):
        return now() - self.t0 > CFG['max_minutes'] * 60


# ---------------------------------------------------------------- Ollama

def ollama(path, body=None, timeout=10):
    url = CFG['ollama_url'].rstrip('/') + path
    data = json.dumps(body).encode('utf-8') if body is not None else None
    req = urllib.request.Request(url, data=data, headers={'Content-Type': 'application/json'})
    with urllib.request.urlopen(req, timeout=timeout) as r:
        return json.loads(r.read().decode('utf-8'))


def ensure_ollama():
    try:
        ollama('/api/version')
        return
    except Exception:
        pass
    flags = 0x00000008 | 0x00000200 if os.name == 'nt' else 0   # DETACHED_PROCESS | CREATE_NEW_PROCESS_GROUP
    try:
        subprocess.Popen(['ollama', 'serve'], stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL,
                         stderr=subprocess.DEVNULL, creationflags=flags)
    except OSError as e:
        sys.exit(f'localgen: cannot start ollama ({e}). Install Ollama and run: ollama pull {CFG["model"]}')
    for _ in range(40):
        time.sleep(1)
        try:
            ollama('/api/version')
            return
        except Exception:
            pass
    sys.exit(f'localgen: Ollama is not reachable at {CFG["ollama_url"]}')


FENCE = re.compile(r'```[^\n`]*\n(.*?)\n?```', re.S)


def chat(run, step, system, user, effort):
    body = {
        'model': CFG['model'], 'stream': False, 'think': effort, 'keep_alive': CFG['keep_alive'],
        'messages': [{'role': 'system', 'content': system}, {'role': 'user', 'content': user}],
        'options': {'num_ctx': CFG['num_ctx'], 'num_predict': CFG['num_predict'],
                    'temperature': CFG['temperature'], 'top_p': CFG['top_p']},
    }
    content = ''
    for _ in range(3):
        t = now()
        try:
            o = ollama('/api/chat', body, timeout=CFG['llm_timeout_sec'])
        except Exception as e:   # 接続切れ・タイムアウト
            run.log(f'llm {step}: error {e!r}', show=False)
            time.sleep(5)
            continue
        msg = o.get('message') or {}
        content = msg.get('content') or ''
        run.calls += 1
        run.prompt_tokens += o.get('prompt_eval_count') or 0
        run.gen_tokens += o.get('eval_count') or 0
        run.save(f'{run.calls:02d}-{step}.md',
                 f"# {step}: think={body['think']} {now() - t:.0f}s prompt={o.get('prompt_eval_count')} "
                 f"gen={o.get('eval_count')} done={o.get('done_reason')}\n\n## system\n\n{system}\n\n"
                 f"## user\n\n{user}\n\n## thinking\n\n{msg.get('thinking') or ''}\n\n## answer\n\n{content}\n")
        run.log(f'llm {step}: {now() - t:.0f}s, {o.get("eval_count")} tokens', show=False)
        if content.strip() and (o.get('done_reason') != 'length' or FENCE.search(content)):
            return content
        body['think'] = LOWER[body['think']]   # 考えすぎて答えが出なかった: 浅くしてやり直す
    return content


def extract_code(text):
    text = text or ''
    blocks = FENCE.findall(text)
    if blocks:
        return max(blocks, key=len).strip('\n') + '\n'
    m = re.search(r'```[^\n`]*\n(.*)', text, re.S)   # 閉じていないブロック
    if m and m.group(1).strip():
        return m.group(1).strip('\n') + '\n'
    t = text.strip()
    return t + '\n' if t and ('{' in t or '#include' in t or re.search(r'^(def|import|from) ', t, re.M)) else None


# ---------------------------------------------------------------- コードの後始末

PRELUDE_DUP = re.compile(
    r'^\s*(#\s*include\b|using\s+namespace\s+std\s*;|#\s*define\s+rep\s*\(|typedef\s+long\s+long\s+ll\s*;'
    r'|using\s+ll\s*=\s*long\s+long\s*;|typedef\s+pair\s*<\s*int\s*,\s*int\s*>\s*P\s*;|using\s+P\s*=\s*pair'
    r'|const\s+int\s+(mod|inf)\s*=|const\s+ll\s+INF\s*=|#\s*pragma\s+once)')


def strip_main(code):
    m = re.search(r'^[ \t]*(?:signed|int)\s+main\s*\(', code, re.M)
    if not m:
        return code
    i = code.find('{', m.end())
    if i < 0:
        return code[:m.start()]
    depth = 0
    for j in range(i, len(code)):
        if code[j] == '{':
            depth += 1
        elif code[j] == '}':
            depth -= 1
            if depth == 0:
                return code[:m.start()] + code[j + 1:]
    return code[:m.start()]


def sanitize_library(code):
    """prelude と重なる行・#include・main を消す (ライブラリは t.cpp に貼る前提)。Python はそのまま。"""
    if CODE_LANG == 'python':
        return code.strip('\n') + '\n'
    code = '\n'.join(line for line in code.splitlines() if not PRELUDE_DUP.match(line))
    return re.sub(r'\n{3,}', '\n\n', strip_main(code)).strip('\n') + '\n'


def prelude_lines():
    lines = [re.sub(r'\s*//.*$', '', line) for line in read(PRELUDE).splitlines()]
    return [line for line in lines if line.strip()]


def sol_head(ctx):
    up = posixpath.relpath('.', ctx['tdir_rel'])
    if CODE_LANG == 'python':   # ライブラリを相対パスで読み込み、lib.<名前> で使う
        return ('import importlib.util, os, sys\n'
                f"LIB = '{up}/{ctx['lib_rel']}'\n"
                "_spec = importlib.util.spec_from_file_location('lib', os.path.join(os.path.dirname("
                "os.path.abspath(__file__)), *LIB.split('/')))\n"
                'lib = importlib.util.module_from_spec(_spec)\n'
                '_spec.loader.exec_module(lib)')
    lines = prelude_lines() + ['']
    if ctx['graph'] and ctx['lib_rel'] != 'Graph/graph-template.hpp':
        lines.append(f'#include "{up}/Graph/graph-template.hpp"')
    lines.append(f'#include "{up}/{ctx["lib_rel"]}"')
    return '\n'.join(lines)


def fix_sol_includes(code, ctx):
    """sol.cpp がライブラリを正しい相対パスで読み込むようにする。"""
    head = sol_head(ctx)
    if CODE_LANG == 'python':
        if 'spec_from_file_location' in code and f"/{ctx['lib_rel']}'" in code:
            return code
        return head + '\n\n' + re.sub(r'^LIB\s*=.*\n', '', code, flags=re.M)
    inc = head.splitlines()[-1]
    if inc in code:
        return code
    code = re.sub(r'^[ \t]*#\s*include\s+"[^"]*"[ \t]*\n', '', code, flags=re.M)
    want = [line for line in head.splitlines() if line.startswith('#include "')]
    lines = code.splitlines()
    anchor = max((i for i, line in enumerate(lines) if re.match(r'(const\s+ll\s+INF|using\s+namespace\s+std)', line)),
                 default=None)
    if anchor is None:
        return head + '\n\n' + code
    return '\n'.join(lines[:anchor + 1] + [''] + want + lines[anchor + 1:]) + '\n'


# ---------------------------------------------------------------- g++

def gxx_env():
    env = dict(os.environ)
    tmp = os.path.join(WORK, 'tmp')
    os.makedirs(tmp, exist_ok=True)
    env['TMP'] = env['TEMP'] = env['TMPDIR'] = tmp   # 既定の TEMP は日本語を含み、アセンブラが失敗する
    d = CFG.get('gxx_dir')
    if d and os.path.isdir(d):
        env['PATH'] = d + os.pathsep + env.get('PATH', '')
    return env


def gxx_exe():
    d = CFG.get('gxx_dir') or ''
    exe = os.path.join(d, 'g++.exe')
    return exe if d and os.path.exists(exe) else 'g++'


def compact_errors(text, max_lines=50):
    for prefix in (ROOT + os.sep, ROOT.replace('\\', '/') + '/'):
        text = text.replace(prefix, '')
    ls = [line for line in text.splitlines() if line.strip()]
    out = []
    for i, line in enumerate(ls):
        if re.search(r'\b(error|fatal error)\b|undefined reference', line):
            out.extend(ls[i:i + 3])
        if len(out) >= max_lines:
            break
    return '\n'.join(out[:max_lines] or ls[:max_lines])


def gxx(args, timeout=300):
    r = subprocess.run([gxx_exe(), *args], capture_output=True, text=True, encoding='utf-8', errors='replace',
                       env=gxx_env(), timeout=timeout)
    return r.returncode == 0, compact_errors(r.stderr + r.stdout)


def py_check(path, load=False):
    """Python: 構文を確かめる。load なら import して、先頭のコード (import 文など) も実行する。"""
    if load:
        args = PY + ['-c', 'import importlib.util, sys; s = importlib.util.spec_from_file_location("m", sys.argv[1]); '
                           's.loader.exec_module(importlib.util.module_from_spec(s))', path]
    else:
        args = PY + ['-m', 'py_compile', path]
    try:
        r = subprocess.run(args, capture_output=True, text=True, encoding='utf-8', errors='replace', timeout=180)
    except subprocess.TimeoutExpired:
        return False, 'importing the module did not finish within 180 s (module-level code must only define things)'
    err = r.stderr.strip()
    for prefix in (ROOT + os.sep, ROOT.replace('\\', '/') + '/'):
        err = err.replace(prefix, '')
    return r.returncode == 0, '\n'.join(err.splitlines()[-30:])


def syntax_check(path):
    if path.endswith('.py'):
        return py_check(path, load=True)
    args = ['-std=' + CFG['std'], '-fsyntax-only', '-x', 'c++']
    if not re.search(r'#\s*include', read(path)):
        args += ['-include', PRELUDE]
        for t in sorted(glob.glob(os.path.join(os.path.dirname(os.path.abspath(path)), '*-template.hpp'))):
            if os.path.normcase(os.path.abspath(t)) != os.path.normcase(os.path.abspath(path)):
                args += ['-include', t]
    return gxx(args + [path])


def build(src, exe, big_stack, checks=False):
    """checks: vector などの添字の範囲チェック (ストレステスト用。範囲外の入力やアクセスをその場で落とす)。"""
    if src.endswith('.py'):   # Python は構文だけ確かめて、そのまま実行する
        return py_check(src)
    os.makedirs(os.path.dirname(exe), exist_ok=True)
    args = (['-std=' + CFG['std'], '-O2', '-static'] + (['-Wl,--stack,268435456'] if big_stack else [])
            + (['-D_GLIBCXX_ASSERTIONS'] if checks else []))
    return gxx(args + ['-o', exe, src])


def compile_loop(run, path, label, system, libstyle, context=''):
    """構文チェックが通るまで LLM に直させる。"""
    err = ''
    for i in range(CFG['max_compile_repairs'] + 1):
        ok, err = syntax_check(path)
        if ok:
            return True, ''
        if i == CFG['max_compile_repairs'] or run.over_time():
            break
        run.log(f'{label}: compile error -> repair {i + 1}')
        old = read(path)
        note = ''
        missing = sorted(set(re.findall(r"'(\w+)' (?:was not declared in this scope|does not name a type)", err)))
        if missing and libstyle:   # 参考コードの構造体などを外から使おうとしている
            note = (f"Names such as {', '.join(f'`{m}`' for m in missing[:5])} are not defined anywhere. This file is "
                    'compiled alone after the prelude (and the Graph template for graphs): it cannot include or use '
                    'other library files. Define every helper it needs inside this file.')
        user = prompt('fix_compile', file=label, errors=err, code=fence(old), context=context, note=note)
        key = 'sol' if re.search(r'\bmain\s*\(', old) else 'lib'
        new = extract_code(chat(run, 'fix-compile', system, user, think('repair')))
        if new and not looks_complete(old, new, key):   # 一部だけ返してきた
            new = merge_partial(run, system, label, old, new)
        if new and looks_complete(old, new, key):
            write(path, sanitize_library(new) if libstyle else new)
        run.repairs[f'{os.path.basename(label)}:compile'] += 1
    return False, err


# ---------------------------------------------------------------- ストレステスト

def exit_name(rc):
    if rc == 'timeout':
        return 'timeout'
    return f'exit code {rc}' + (f' ({EXIT_NAMES[rc]})' if rc in EXIT_NAMES else '')


def run_exe(exe, args=(), inp=b'', timeout=10.0):
    t = now()
    try:
        cmd = list(exe) if isinstance(exe, list) else [exe]
        r = subprocess.run([*cmd, *map(str, args)], input=inp, capture_output=True, timeout=timeout)
        return r.returncode, r.stdout, r.stderr, now() - t
    except subprocess.TimeoutExpired:
        return 'timeout', b'', b'', timeout


def same_output(a, b, eps):
    ta, tb = a.split(), b.split()
    if ta == tb:
        return True
    if not eps or len(ta) != len(tb):
        return False
    for x, y in zip(ta, tb):
        if x != y:
            try:
                fx, fy = float(x), float(y)
            except ValueError:
                return False
            if not abs(fx - fy) <= eps * max(1.0, abs(fx), abs(fy)):
                return False
    return True


def stress(run, ctx):
    """gen / sol / naive をビルドしてシードごとに比べる。失敗なら {'ok': False, 'kind': ...}。"""
    P = ctx['paths']
    bdir = os.path.join(run.dir, 'build')
    with cf.ThreadPoolExecutor(3) as ex:
        futs = {f: ex.submit(build, P[f], os.path.join(bdir, f + '.exe'), f != 'sol', True)
                for f in ('gen', 'sol', 'naive')}
    for f in ('gen', 'sol', 'naive'):
        ok, err = futs[f].result()
        if not ok:
            return {'ok': False, 'kind': 'build', 'file': f, 'detail': err}
    if CODE_LANG == 'python':   # 起動のたびに qiskit などを import するので長めに待つ
        exe = {f: PY + [P[f]] for f in ('gen', 'sol', 'naive')}
        limit = max(CFG['run_timeout_sec'], CFG.get('py_run_timeout_sec', 60))
    else:
        exe = {f: os.path.join(bdir, f + '.exe') for f in ('gen', 'sol', 'naive')}
        limit = CFG['run_timeout_sec']

    def check(inp, seed):
        """1 つの入力で sol と naive を比べる。"""
        res, fails = {}, {}
        for who in ('sol', 'naive'):
            rc, out, err, t = run_exe(exe[who], inp=inp, timeout=limit)
            if rc != 0:
                fails[who] = (rc, err)
            else:
                res[who] = (out.decode('utf-8', 'replace'), t)
        if fails:   # 両方落ちるなら入力 (gen) を疑う
            who = 'both' if len(fails) == 2 else next(iter(fails))
            rc, err = fails.get('sol', fails.get('naive'))
            return {'kind': f'{who}-' + ('timeout' if rc == 'timeout' else 'crash'), 'file': 'sol' if who == 'both' else who,
                    'seed': seed, 'rc': rc, 'stderr': err, 'input': inp,
                    'naive_rc': fails['naive'][0] if who == 'both' else None}
        got, exp = res['sol'][0], res['naive'][0]
        if re.search(r'^\s*BAD', got, re.M):
            return {'kind': 'bad', 'file': 'sol', 'seed': seed, 'input': inp, 'got': got}
        if not same_output(got, exp, ctx['eps']):
            return {'kind': 'mismatch', 'seed': seed, 'input': inp, 'got': got, 'exp': exp}
        return {'kind': 'ok', 'hash': hashlib.md5(got.encode()).hexdigest(), 'empty': not got.strip(),
                'insize': len(inp), 'time': res['sol'][1]}

    def one(seed):
        rc, inp, err, _ = run_exe(exe['gen'], [seed], timeout=limit)
        if rc != 0:
            return {'kind': 'gen-' + ('timeout' if rc == 'timeout' else 'crash'), 'file': 'gen', 'seed': seed,
                    'rc': rc, 'stderr': err, 'input': b''}
        return check(inp, seed)

    def isolate(f):
        """gen はケースの間に空行を入れる。失敗したケースだけを T = 1 の入力にして見せる。"""
        if f['kind'] not in ('mismatch', 'bad', 'sol-crash', 'naive-crash'):
            return f
        text = f['input'].decode('utf-8', 'replace').replace('\r\n', '\n')
        first, _, rest = text.partition('\n')
        blocks = [b.strip('\n') for b in re.split(r'\n[ \t]*\n', rest.strip('\n')) if b.strip()]
        if not first.strip().isdigit() or int(first) != len(blocks) or len(blocks) < 2:
            return f
        for i, b in enumerate(blocks):
            r = check(f'1\n{b}\n'.encode(), f['seed'])
            if r['kind'] == f['kind']:
                r.update(case=i + 1, cases=len(blocks))
                return r
        return f

    results = []
    jobs = max(1, CFG['jobs'])
    with cf.ThreadPoolExecutor(jobs) as ex:
        for lo in range(1, ctx['seeds'] + 1, jobs * 4):
            batch = list(ex.map(one, range(lo, min(ctx['seeds'], lo + jobs * 4 - 1) + 1)))
            bad = [r for r in batch if r['kind'] != 'ok']
            if bad:
                f = isolate(min(bad, key=lambda r: len(r.get('input') or b'')))   # いちばん小さい入力で直させる
                f['ok'] = False
                return f
            results += batch
    n = len(results)
    stats = {'seeds': n, 'distinct': len({r['hash'] for r in results}),
             'avg_in': sum(r['insize'] for r in results) / n, 'max_time': max(r['time'] for r in results)}
    if all(r['empty'] for r in results):
        return {'ok': False, 'kind': 'trivial', 'detail': 'sol.cpp and naive.cpp printed nothing for every seed.'}
    if n >= 10 and stats['distinct'] == 1:
        return {'ok': False, 'kind': 'trivial',
                'detail': f'All {n} seeds produced exactly the same output, so the test checks nothing. '
                          'Make gen.cpp produce varied cases (and make sure sol/naive print per-case answers).'}
    stats['ok'] = True
    if ctx.get('perf'):   # 速さは範囲チェックなしで測る
        fast = os.path.join(bdir, 'sol-fast.exe')
        ok, _ = build(P['sol'], fast, False) if CODE_LANG == 'cpp' else (False, '')
        p = perf_check({'gen': exe['gen'], 'sol': fast if ok else exe['sol']})
        if p.get('fail'):
            p.update(ok=False, kind='perf', stats=stats)
            return p
        stats['perf'] = p
    return stats


def perf_check(exe):
    rc, big, err, _ = run_exe(exe['gen'], [1, 'big'], timeout=120)
    if rc != 0:
        return {'fail': True, 'file': 'gen', 'detail': f'`gen 1 big` failed: {exit_name(rc)}'}
    rc, out, err, t = run_exe(exe['sol'], inp=big, timeout=CFG['perf_timeout_sec'])
    if rc == 'timeout':
        return {'fail': True, 'detail': f'sol.cpp did not finish within {CFG["perf_timeout_sec"]} s on the big case '
                                        f'(`gen 1 big`, {len(big)} bytes). Probably the complexity is wrong.'}
    if rc != 0:
        return {'fail': True, 'detail': f'sol.cpp crashed on the big case (`gen 1 big`, {len(big)} bytes): '
                                        f'{exit_name(rc)}. Deep recursion overflows the 1 MB stack.',
                'stderr': err}
    return {'sec': t, 'bytes': len(big)}


def describe_failure(f, labels):
    k = f['kind']
    parts = []
    if k == 'build':
        parts.append(f"`{labels[f['file']]}` does not compile:\n```\n{f['detail']}\n```")
    elif k.startswith('both-'):
        parts.append(f"Both sol.cpp ({exit_name(f.get('rc'))}) and naive.cpp ({exit_name(f.get('naive_rc'))}) failed "
                     f"on the input of seed {f['seed']}. Usually gen.cpp prints input that does not match its own "
                     'documented format (e.g. a missing line with the sizes), or sol/naive read the format differently.')
    elif k.endswith(('-crash', '-timeout')):
        what = (f"did not finish within {CFG['run_timeout_sec']} s" if k.endswith('timeout')
                else f"crashed: {exit_name(f.get('rc'))}")
        other = 'sol.cpp' if f['file'] == 'naive' else 'naive.cpp'
        checks = ('All programs are built with -D_GLIBCXX_ASSERTIONS, so an out-of-range index into a vector or '
                  'string aborts. ' if CODE_LANG == 'cpp' else '')
        parts.append(f"`{labels[f['file']]}` {what} (seed {f['seed']}), but {other} did not. {checks}First check "
                     'that the input follows the format and constraints in the gen.cpp header (only indices, versions '
                     f'and sizes that exist); if it does not, fix gen.cpp: {other} may just have tolerated the bad input.')
        err = (f.get('stderr') or b'').decode('utf-8', 'replace').strip()
        if err:
            if CODE_LANG == 'python':   # traceback は最後の方に原因がある
                err = '\n'.join(err.splitlines()[-15:])
            parts.append('stderr:\n```\n' + clip(err, 15, 1500) + '\n```')
    elif k == 'bad':
        bad = [line.strip() for line in f['got'].splitlines() if line.strip().startswith('BAD')]
        parts.append(f"sol.cpp found an invalid answer from the library (seed {f['seed']}): " + ' / '.join(bad[:3]))
    elif k == 'mismatch':
        exp, got = f['exp'].splitlines(), f['got'].splitlines()
        i = next((i for i in range(max(len(exp), len(got)))
                  if i >= len(exp) or i >= len(got) or exp[i].split() != got[i].split()), 0)
        lo = max(0, i - 2)
        parts.append(f"Outputs differ at seed {f['seed']}, output line {i + 1} "
                     f"(naive.cpp printed {len(exp)} lines, sol.cpp printed {len(got)} lines).\n"
                     f"naive.cpp (expected), from line {lo + 1}:\n```\n" + '\n'.join(exp[lo:i + 3]) + '\n```\n'
                     f"sol.cpp (library), from line {lo + 1}:\n```\n" + '\n'.join(got[lo:i + 3]) + '\n```')
    else:   # trivial / perf
        parts.append(f['detail'])
        if f.get('stderr'):
            parts.append('stderr:\n```\n' + clip(f['stderr'].decode('utf-8', 'replace'), 10, 1000) + '\n```')
    inp = (f.get('input') or b'').decode('utf-8', 'replace')
    if inp:
        what = (f"only test case {f['case']} of {f['cases']} fails; this input contains just that case (T = 1)"
                if f.get('case') else 'stdin of sol.cpp and naive.cpp')
        parts.append(f'Input ({what}):\n```\n{clip(inp, 60, 3000)}\n```')
    text = '\n\n'.join(parts)
    return text if CODE_LANG == 'cpp' else re.sub(r'\b(gen|sol|naive)\.cpp\b', r'\1.py', text)


def choices_for(f):
    k = f['kind']
    if k == 'build':
        return {'gen': ['gen'], 'naive': ['naive'], 'sol': ['sol', 'lib']}[f['file']]
    return {'gen-crash': ['gen'], 'gen-timeout': ['gen'], 'both-crash': ['gen', 'sol', 'naive'],
            'both-timeout': ['gen', 'sol', 'naive'], 'sol-crash': ['lib', 'sol', 'gen'],
            'sol-timeout': ['lib', 'sol', 'gen'], 'naive-crash': ['naive', 'gen'], 'naive-timeout': ['naive', 'gen'],
            'bad': ['lib', 'sol'],
            'mismatch': ['lib', 'sol', 'naive', 'gen'], 'trivial': ['gen', 'sol', 'naive'],
            'perf': ['lib', 'sol', 'gen']}[k]


def resolve_target(name, ctx, choices, code):
    base = os.path.basename(name.strip().strip('`*"\''))
    for k in choices:
        if base and base == os.path.basename(ctx['labels'][k]):
            return k
    for k in choices:
        if base.lower().startswith(k):
            return k
    if CODE_LANG == 'python':
        guess = ('sol' if 'spec_from_file_location' in code else 'gen' if 'sys.argv' in code
                 else 'naive' if re.search(r'\bprint\s*\(', code) else 'lib')
    elif not re.search(r'\bmain\s*\(', code):
        guess = 'lib'
    elif '#include "' in code:
        guess = 'sol'
    elif 'argv' in code and 'mt19937' in code:
        guess = 'gen'
    else:
        guess = 'naive'
    return guess if guess in choices else choices[0]


def merge_partial(run, system, name, old, partial):
    """直した部分だけを返してきたとき、元のファイルに組み込ませる (もう考える必要はないので low)。"""
    user = (f'Below are the current `{name}` and a corrected fragment of it. Merge the fragment into the file: replace '
            f'the parts it rewrites and keep everything else unchanged. Output the COMPLETE file in one ```{CODE_LANG} block.\n\n'
            f'# Current `{name}`\n{fence(old)}\n\n# Corrected fragment\n{fence(partial)}\n')
    return extract_code(chat(run, 'merge', system, user, 'low'))


def looks_complete(old, new, key):
    """修正の答えがファイル全体か (直したメソッドだけを返すことがある)。"""
    if key in ('gen', 'sol', 'naive'):
        if CODE_LANG == 'python':
            return bool(re.search(r'\bprint\s*\(|stdout', new))
        return bool(re.search(r'\bmain\s*\(', new))
    for name in set(re.findall(r'^\s*(?:template\s*<[^\n]*>\s*)?(?:struct|class)\s+(\w+)', old, re.M)):
        if not re.search(r'\b(?:struct|class)\s+' + name + r'\b', new):
            return False
    return not old or nlines(new) >= 0.35 * nlines(old)


def strip_comments(code):
    if CODE_LANG == 'python':
        return re.sub(r'#[^\n]*', '', code)
    return re.sub(r'//[^\n]*|/\*.*?\*/', '', code, flags=re.S)


LINT = {   # テストの決まり違反: (見つける関数, モデルに伝える文)
    'gen': (lambda c: not (re.search(r'^\s*(?://|#)\s*出力\s*[:：]', c[:3000], re.M)
                           and re.search(r'^\s*(?://|#)\s*答え\s*[:：]', c[:3000], re.M)),
            'gen.cpp must begin with the header comment from the requirements: `// 使い方:`, `// 出力:` (the input '
            'it prints) and `// 答え:` (what sol.cpp and naive.cpp print). They are written from that header alone.'),
    'sol': (lambda c: re.search(r'\bbig\b', strip_comments(c), re.I) is not None,
            'sol.cpp must treat every input the same way: do not detect the big speed-test case or skip work for it.'),
}


def lint_test(key, code, old=None):
    """テストの決まり違反を返す (なければ '')。old を渡すと、新しく持ち込んだ違反だけを見る。"""
    if CODE_LANG == 'python' and key in ('gen', 'naive'):   # ライブラリや qiskit を使わせない
        def uses(c):
            return bool(re.search(r'spec_from_file_location|exec\s*\(\s*open|^\s*(?:from|import)\s+qiskit',
                                  strip_comments(c), re.M))
        if uses(code) and (old is None or not uses(old)):
            return f'{key}.py must be standalone: it must not load the library under test or import qiskit'
    if key not in LINT:
        return ''
    bad, msg = LINT[key]
    if CODE_LANG == 'python':
        msg = msg.replace('`// ', '`# ').replace('.cpp', '.py')
    return msg if bad(code) and (old is None or not bad(old)) else ''


SLOW_WORDS = re.compile(r'\b(naive|brute[\s-]*force)\b', re.I)


def downgraded(old, new):
    """ライブラリを愚直な方法に置き換えたか (小さいテストを通すためにやることがある)。"""
    return bool(SLOW_WORDS.search(new)) and not SLOW_WORDS.search(old)


def not_brute_force(run, ctx, code):
    """naive.cpp がライブラリのアルゴリズムを持ち込んでいたら、その理由を返す (修正で答えを合わせにいくことがある)。"""
    out = chat(run, 'naive-check', 'You are an expert competitive programmer reviewing test code.',
               prompt('naive_check', lib=ctx['labels']['lib'], spec=ctx['spec'], naive=fence(code)), think('review'))
    try:
        v = json.loads(re.search(r'\{.*\}', out, re.S).group(0))
    except Exception:
        return ''
    if v.get('brute_force') is not False:
        return ''
    return re.sub(r'\s+', ' ', str(v.get('reason') or 'it is not a brute force')).strip()[:200]


def apply_fix(run, ctx, target, code):
    path = ctx['paths'][target]
    if target == 'lib':
        code = sanitize_library(code)
    elif target == 'sol':
        code = fix_sol_includes(code, ctx)
    elif target in ('naive', 'gen') and CODE_LANG == 'cpp' and re.search(r'#\s*include\s+"', code):
        run.log(f'rejected a {target}.cpp fix that includes a library file', show=False)
        return
    write(path, code)
    if target == 'lib':
        compile_loop(run, path, ctx['labels']['lib'], ctx['sys_lib'], True)


def stress_loop(run, ctx, allowed=None):
    last, history = None, []
    for r in range(CFG['max_test_repairs'] + 1):
        res = stress(run, ctx)
        if res['ok']:
            return res
        last = res
        run.log(f"stress: {res['kind']}" + (f" ({res['file']})" if res.get('file') else '')
                + (f" at seed {res['seed']}" if 'seed' in res else ''))
        choices = [c for c in choices_for(res) if not allowed or c in allowed]
        if r == CFG['max_test_repairs'] or run.over_time() or not choices:
            break
        detail = describe_failure(res, ctx['labels'])
        files = '\n\n'.join(f"# {ctx['labels'][k]}\n{fence(read(ctx['paths'][k]))}"
                            for k in ('lib', 'gen', 'sol', 'naive') if os.path.exists(ctx['paths'][k]))
        lib_fixes = sum(v for k, v in run.repairs.items() if k.startswith(os.path.basename(ctx['labels']['lib']) + ':')
                        and not k.endswith(':compile'))
        if 'lib' not in choices:
            hint = ''
        elif lib_fixes >= 2:   # ライブラリを何度直してもだめなら、愚直解やテストの側を疑わせる
            hint = (f'The library has already been changed {lib_fixes} times without fixing this, so first check whether '
                    'naive.cpp is a true brute force that follows the specification, and whether gen.cpp follows its header.\n')
        else:
            hint = 'The library file is the one to fix unless the evidence clearly says otherwise.\n'
        if history:   # 同じところを直し続けないように、これまでの試みを伝える
            hint += 'Earlier attempts in this run did not fix the problem:\n' + ''.join(f'- {h}\n' for h in history)
            if len(history) >= 2:
                hint += ('Do not patch the same lines again. Re-derive the algorithm (or the brute force) from first '
                         'principles, check it against the failing input by hand, and rewrite the faulty part.\n')
        user = prompt('fix_test', lib=ctx['labels']['lib'], failure=detail, spec=ctx['spec'], files=files, hint=hint,
                      choices=', '.join(f"`{os.path.basename(ctx['labels'][c])}`" for c in choices))
        out = chat(run, 'fix-' + res['kind'], ctx['sys_test'], user, repair_effort(r))
        code = extract_code(out)
        if not code:
            continue
        m = re.search(r'^\W*FILE\W*:\s*(\S+)', out, re.M)
        target = resolve_target(m.group(1) if m else '', ctx, choices, code)
        name = os.path.basename(ctx['labels'][target])
        old = read(ctx['paths'][target]) if os.path.exists(ctx['paths'][target]) else ''
        if not looks_complete(old, code, target):   # 一部だけ返してきたら、全体を出し直させる
            run.log(f'  partial answer for {name}; merging it into the file', show=False)
            code = merge_partial(run, ctx['sys_test'], name, old, code)
            if not code or not looks_complete(old, code, target):
                history.append(f"{res['kind']} -> your answer for {name} was incomplete and was discarded")
                continue
        problem = lint_test(target, code, old)
        if target in ('naive', 'gen') and CODE_LANG == 'cpp' and re.search(r'#\s*include\s+"', code):
            problem = f'{name} must be standalone: it must not include the library or any other local file'
        if target == 'lib' and downgraded(old, code):   # テストを通すために遅い方法へ逃げた
            problem = 'it replaced the required algorithm with a naive one'
        if not problem and target == 'naive':   # ライブラリと同じ方法にすれば一致するが、テストの意味がなくなる
            why = not_brute_force(run, ctx, code)
            if why:
                problem = f'naive.cpp must stay an independent brute force ({why})'
        if problem:
            run.log(f'  rejected a fix of {name}: {problem}', show=False)
            history.append(f"{res['kind']} -> your answer for {name} was discarded: {problem}")
            continue
        cause = re.sub(r'\s+', ' ', out[:m.start()] if m else '').strip()[:200]
        history.append(f"{res['kind']} -> you changed {name}" + (f' (your diagnosis: {cause})' if cause else ''))
        run.log(f'  -> fixing {name}')
        apply_fix(run, ctx, target, code)
        run.repairs[f"{name}:{res['kind']}"] += 1
    last['text'] = describe_failure(last, ctx['labels'])
    return last


# ---------------------------------------------------------------- 参考コード (lib/* ブランチから似たものを選ぶ)

def corpus(repo):
    heads = git(repo, 'for-each-ref', '--format=%(refname:short) %(objectname)', 'refs/heads/') or ''
    key = hashlib.sha1((repo + heads).encode()).hexdigest()[:12]
    cache = os.path.join(WORK, 'cache', f'corpus-{key}.json')
    if os.path.exists(cache):
        return json.load(open(cache, encoding='utf-8'))
    revs = ['HEAD'] + [line.split()[0] for line in heads.splitlines() if line.startswith('lib/')]
    items = {}
    pat = re.compile(r'^(%s)/([^/]+)\.hpp$' % '|'.join(CATEGORIES))
    for rev in revs:
        files = set((git(repo, 'ls-tree', '-r', '--name-only', rev, '--', *CATEGORIES, 'test') or '').splitlines())
        for f in sorted(files):
            m = pat.match(f)
            if not m or m.group(2).endswith('-template') or m.group(2) in items:
                continue
            t = f'test/{m.group(2)}/'
            items[m.group(2)] = {'rev': rev, 'path': f,
                                 'tests': {k: t + k + '.cpp' for k in ('gen', 'sol', 'naive') if t + k + '.cpp' in files}}
    write(cache, json.dumps(items, ensure_ascii=False))
    return items


def words(s):
    """照合に使う語。1 文字の語 (n, k, s などの変数名) は偶然の一致を生むので使わない。"""
    return [w for w in re.findall(r'[a-z][a-z0-9]*|[0-9]+', s.lower()) if len(w) >= 2]


def pick_refs(items, name, lib_rel, body, exclude=(), k=1):
    if name in items:   # 同じブランチで作ったもの (答えそのもの) は使わない
        exclude = set(exclude) | {n for n, it in items.items() if it['rev'] == items[name]['rev'] != 'HEAD'}
    n = len(items) or 1
    df = collections.Counter(w for it in items for w in set(words(it)))
    q = collections.Counter()
    for w in words(name):
        q[w] += 3
    for w in words(body)[:400]:
        q[w] += 1
    cat = lib_rel.split('/')[0] + '/' if '/' in lib_rel else '#'
    scored = []
    for nm, it in items.items():
        if nm == name or nm in exclude:
            continue
        s = sum(math.log((n + 1) / (df[w] + 0.5)) * min(q[w], 4) for w in set(words(nm)) if w in q)
        # 同じカテゴリから選ぶ (別カテゴリの名前の偶然の一致 "max" -> max-flow などより、スタイルが近い)
        s += (100.0 if it['path'].startswith(cat) else 0) + (0.5 if len(it['tests']) == 3 else -2)
        scored.append((s, nm))
    scored.sort(reverse=True)
    return [nm for _, nm in scored[:k]]


def load_ref(repo, root, spec):
    """'path' (作業ツリー) か 'rev:path' を読む。"""
    if ':' in spec and not re.match(r'^[A-Za-z]:[\\/]', spec):
        rev, p = spec.split(':', 1)
        return git(repo, 'show', f'{rev}:{p}')
    p = spec if os.path.isabs(spec) else os.path.join(root, spec)
    return read(p) if os.path.exists(p) else git(repo, 'show', f'HEAD:{spec}')


# ---------------------------------------------------------------- lib: 仕様からライブラリ一式

def parse_spec(path):
    text = read(path).replace('\r\n', '\n')
    if text.startswith('---\n'):
        text = text[4:]
    head, sep, body = text.partition('\n---\n')
    if not sep:
        sys.exit('localgen: the spec needs header lines (name:, path:, ...), then a line "---", then the body')
    meta = collections.defaultdict(list)
    for line in head.splitlines():
        m = re.match(r'^\s*([A-Za-z_]+)\s*:\s*(.*?)\s*$', line)
        if m:
            meta[m.group(1).lower()].append(m.group(2))
    return meta, body.strip()


def system_prompts(root, repo, graph):
    gblock = ''
    if graph:
        gt = os.path.join(root, 'Graph', 'graph-template.hpp')
        text = read(gt) if os.path.exists(gt) else (git(repo, 'show', 'HEAD:Graph/graph-template.hpp') or '')
        gblock = prompt('graph', graph_template=text.strip())
    sys_lib = prompt('system_lib', prelude=read(PRELUDE).strip(), graph=gblock,
                     graph_short=' and the Graph template' if graph else '')
    return sys_lib, prompt('system_test', graph=gblock)


def make_ctx(root, repo, name, lib_rel, tdir_rel, spec, graph, seeds, eps=0.0, perf=''):
    ext = '.py' if lib_rel.endswith('.py') else '.cpp'
    labels = {'lib': lib_rel, 'gen': f'{tdir_rel}/gen{ext}', 'sol': f'{tdir_rel}/sol{ext}', 'naive': f'{tdir_rel}/naive{ext}'}
    sys_lib, sys_test = system_prompts(root, repo, graph)
    return {'root': root, 'repo': repo, 'name': name, 'lib_rel': lib_rel, 'tdir_rel': tdir_rel, 'spec': spec,
            'graph': graph, 'seeds': seeds, 'eps': eps, 'perf': perf, 'labels': labels,
            'paths': {k: os.path.join(root, *v.split('/')) for k, v in labels.items()},
            'sys_lib': sys_lib, 'sys_test': sys_test}


def lib_context(a):
    global CODE_LANG
    meta, body = parse_spec(a.spec)

    def one(k, default=''):
        return meta[k][0] if meta.get(k) else default

    name, lib_rel = one('name'), one('path').replace('\\', '/').strip('/')
    if not name or not lib_rel:
        sys.exit('localgen: the spec header needs "name:" and "path:"')
    CODE_LANG = 'python' if lib_rel.endswith('.py') else 'cpp'
    if not re.fullmatch(r'[A-Za-z0-9_.-]+', name):
        sys.exit('localgen: name must be ASCII letters, digits, "-", "_" or "."')
    root = os.path.abspath(a.root) if a.root else toplevel(os.getcwd())
    repo = toplevel(HERE)
    cat = posixpath.dirname(lib_rel)
    tdir_rel = one('test', f'test/{name}').replace('\\', '/').strip('/')
    perf = one('perf')
    if a.hint:
        body += f'\n\nNote from the reviewer: {a.hint}'
    spec = f'File: `{lib_rel}`\n' + (f'Speed target: {perf}\n' if perf else '') + '\n' + body
    graph = lib_rel.startswith('Graph/') or 'Graph<' in body
    ctx = make_ctx(root, repo, name, lib_rel, tdir_rel, spec, graph,
                   int(a.seeds or one('seeds') or CFG['seeds']), float(one('eps') or 0), perf)
    ctx['docs_rel'] = one('docs', f'docs/{cat}/{name}.md' if cat else f'docs/{name}.md').replace('\\', '/')
    ctx['labels']['docs'] = ctx['docs_rel']
    ctx['paths']['docs'] = os.path.join(root, *ctx['docs_rel'].split('/'))
    ctx['problems'] = [p.strip() for v in meta.get('problems', []) for p in v.split(',') if p.strip()]
    # 参考コード: 仕様で指定したもの + lib/* から自動で 1 つ
    items = corpus(repo)
    exclude = [e for v in (a.exclude_ref or []) for e in v.split(',')]
    auto = pick_refs(items, name, lib_rel, body, exclude) if not a.no_ref and CODE_LANG == 'cpp' else []
    refs = [(r, load_ref(repo, root, r)) for r in meta.get('ref', [])]
    for nm in auto:
        it = items[nm]
        if any(r.split(':')[-1] == it['path'] for r, _ in refs):   # 仕様で指定済み
            ctx['ref_tests'] = {k: git(repo, 'show', f"{it['rev']}:{p}") for k, p in it['tests'].items()}
            continue
        refs.append((f"{it['rev']}:{it['path']}", git(repo, 'show', f"{it['rev']}:{it['path']}")))
        ctx['ref_tests'] = {k: git(repo, 'show', f"{it['rev']}:{p}") for k, p in it['tests'].items()}
    ctx.setdefault('ref_tests', {})
    ctx['ref_names'] = [r for r, _ in refs]
    ctx['lib_refs'] = ''.join(section(f'Reference from this repository: {r} (follow its style; do not copy unrelated parts)',
                                      code, 160) for r, code in refs if code)
    return ctx


def write_test(run, ctx, key, user):
    def clean(code):
        if key == 'sol':
            return fix_sol_includes(code, ctx)
        if CODE_LANG == 'python':
            return code
        return re.sub(r'^[ \t]*#\s*include\s+"[^"]*"[ \t]*\n', '', code, flags=re.M)   # gen / naive はライブラリを読まない

    code = None
    for _ in range(2):
        code = extract_code(chat(run, key, ctx['sys_test'], user, think(key)))
        if code:
            break
    if not code:
        code = '# (the model returned no code)\n' if CODE_LANG == 'python' else '// (the model returned no code)\nint main() {}\n'
    code = clean(code)
    for _ in range(2):   # 決まり違反 (gen の先頭コメントがない、sol が big を特別扱いする) を直させる
        msg = lint_test(key, code)
        if not msg:
            break
        run.log(f'  {key}.cpp breaks a rule; asking for a fix', show=False)
        fixed = extract_code(chat(run, key + '-rule', ctx['sys_test'],
                                  f'{user}\n\n# Your answer\n{fence(code)}\n\nProblem: {msg}\n'
                                  f'Output the complete corrected file in one ```{CODE_LANG} block.', 'low'))
        if fixed:
            code = clean(fixed)
    if key == 'naive':   # 愚直解がライブラリと同じアルゴリズムなら、1 回だけ書き直させる
        why = not_brute_force(run, ctx, code)
        if why:
            run.log(f'  naive.cpp is not a brute force ({why}); asking again', show=False)
            fixed = extract_code(chat(run, 'naive-redo', ctx['sys_test'],
                                      f'{user}\n\n# Your answer\n{fence(code)}\n\nProblem: this is not an independent '
                                      f'brute force: {why}\nRewrite it as a direct brute force. Output the complete '
                                      f'file in one ```{CODE_LANG} block.', think('naive')))
            if fixed:
                code = clean(fixed)
    write(ctx['paths'][key], code)


def gen_tests(run, ctx, force):
    P, L = ctx['paths'], ctx['labels']
    lib = read(P['lib'])
    ref = ctx['ref_tests']
    new_gen = force or not os.path.exists(P['gen'])
    if new_gen:
        perf = ctx['perf']
        rule = (f'- If argv[2] is "big", print ONE large case instead (T = 1) for a speed test: {perf}. Make it a worst '
                'case for the required complexity: every size at that maximum, every length or range parameter '
                '(k, r - l, ...) near its maximum in most operations, and every operation type present. '
                'Generate it in linear time.\n') if perf else ''
        write_test(run, ctx, 'gen', prompt(
            'gen', tdir=ctx['tdir_rel'], lib=L['lib'], spec=ctx['spec'], library=fence(lib), perf_rule=rule,
            big_usage=' [big]' if perf else '',
            ref=section('Style example: gen.cpp of another library in this repository', ref.get('gen'), 40)))
    gen = read(P['gen'])
    if new_gen or not os.path.exists(P['sol']):
        write_test(run, ctx, 'sol', prompt(
            'sol', tdir=ctx['tdir_rel'], lib=L['lib'], sol_head=sol_head(ctx), gen=fence(gen), library=fence(lib),
            ref=section('Style example: sol.cpp of another library in this repository', ref.get('sol'), 60)))
    if new_gen or not os.path.exists(P['naive']):
        write_test(run, ctx, 'naive', prompt('naive', tdir=ctx['tdir_rel'], spec=ctx['spec'], gen=fence(gen)))
    run.log('tests: ' + ', '.join(f"{k} {nlines(read(P[k]))} lines" for k in ('gen', 'sol', 'naive')))


def fetch(url):
    req = urllib.request.Request(url, headers={'User-Agent': 'localgen'})
    with urllib.request.urlopen(req, timeout=15) as r:
        return r.read().decode('utf-8', 'replace')


def verify_lc(pid):
    """Library Checker の問題があるか (info.toml が取れるか) を確かめ、タイトルと問題文を返す。"""
    for cat in LC_CATEGORIES:
        base = f'https://raw.githubusercontent.com/yosupo06/library-checker-problems/master/{cat}/{pid}/'
        try:
            text = fetch(base + 'info.toml')
        except urllib.error.HTTPError as e:
            if e.code == 404:
                continue
            return None
        except Exception:
            return None
        m = re.search(r'^\s*title\s*=\s*["\'](.+?)["\']', text, re.M)
        try:
            task = fetch(base + 'task.md')
        except Exception:
            task = ''
        return {'title': m.group(1) if m else pid, 'task': task}
    return None


def find_problems(run, ctx, lib):
    cands = []
    for s in ctx['problems']:
        m = re.match(r'^([a-z0-9_]+)\s*(?:\((.*)\))?$', s)
        if m:
            cands.append((m.group(1), m.group(2) or ''))
    if CFG.get('suggest_problems'):
        out = chat(run, 'problems', 'You are an expert competitive programmer.',
                   prompt('problems', spec=ctx['spec'], library=fence(clip(lib, 150, 8000))), think('problems'))
        try:
            for o in json.loads(re.search(r'\[.*\]', out, re.S).group(0))[:6]:
                pid = str(o.get('id', '')).strip()
                if re.fullmatch(r'[a-z0-9_]+', pid) and pid not in [c[0] for c in cands]:
                    cands.append((pid, str(o.get('use', '')).strip()))
        except Exception:
            pass
    with cf.ThreadPoolExecutor(6) as ex:
        infos = list(ex.map(lambda c: verify_lc(c[0]), cands))
    ok = [(pid, note, info) for (pid, note), info in zip(cands, infos) if info]
    rejected = [pid for (pid, _), info in zip(cands, infos) if not info]
    if ok:   # 問題文を読ませて、本当にこのライブラリで解けるものだけ残す
        listing = '\n\n'.join(f"## {pid}: {info['title']}\n{clip(info['task'], 40, 1800)}" for pid, _, info in ok)
        out = chat(run, 'problems-check', 'You are an expert competitive programmer.',
                   prompt('problems_check', lib=ctx['labels']['lib'], library=fence(clip(lib, 150, 8000)),
                          problems=listing), think('problems'))
        try:
            verdict = {str(o.get('id')): o for o in json.loads(re.search(r'\[.*\]', out, re.S).group(0))}
            keep = []
            for pid, note, info in ok:
                v = verdict.get(pid)
                if v and v.get('solvable') is True:
                    keep.append((pid, str(v.get('use') or note).strip(), info))
                else:
                    rejected.append(pid)
            ok = keep
        except Exception:
            run.log('problems-check: could not parse the answer; keeping the candidates', show=False)
    return ok, rejected


def review_library(run, ctx):
    """テストではわからない仕様違反 (別のアルゴリズム、遅い方法、API の欠け) をローカル LLM に探させる。"""
    out = chat(run, 'review', 'You are an expert competitive programmer reviewing a library.',
               prompt('review', spec=ctx['spec'], lib=ctx['labels']['lib'], library=fence(read(ctx['paths']['lib']))),
               think('review'))
    try:
        v = json.loads(re.search(r'\{.*\}', out, re.S).group(0))
    except Exception:
        run.log('review: could not parse the answer', show=False)
        return []
    if v.get('ok') is not False:
        return []
    return [re.sub(r'\s+', ' ', str(p)).strip()[:200] for p in v.get('problems') or []][:4] or ['(no reason given)']


def make_docs(run, ctx, res, problems=True):
    P, L = ctx['paths'], ctx['labels']
    lib = read(P['lib'])
    perf = (res or {}).get('perf') or {}
    perf_note = (f"手元で {ctx['perf']} の最大ケース (`gen 1 big`) が {perf['sec']:.2f} 秒 (sol.cpp 全体)"
                 if perf.get('sec') is not None else '未計測')
    ddir = os.path.dirname(P['docs'])
    user = prompt('docs', lib=L['lib'], perf_note=perf_note, tdir=ctx['tdir_rel'],
                  tdir_link=rel(os.path.join(ctx['root'], ctx['tdir_rel']), ddir) + '/', spec=ctx['spec'],
                  library=fence(lib), gen_head=fence(head_comments(read(P['gen'])), ''),
                  naive_head=fence(head_comments(read(P['naive'])), ''))
    md = chat(run, 'docs', 'You write concise, accurate technical documentation in Japanese.', user, think('docs'))
    md = re.sub(r'^\s*```(?:markdown|md)?\s*\n|\n```\s*$', '', md.strip())
    m = re.match(r'#\s+(.+)\n', md)
    title, body = (m.group(1).strip(), md[m.end():]) if m else (ctx['name'], md)
    if CODE_LANG == 'python':   # Library Checker の問題は探さない
        write(P['docs'], '\n'.join([f'# {title}', '', f"コード: [`{L['lib']}`]({rel(P['lib'], ddir)})", '',
                                    body.strip(), '']))
        return [], []
    found, rejected = find_problems(run, ctx, lib) if problems else ([], [])
    out = [f'# {title}', '', f"コード: [`{L['lib']}`]({rel(P['lib'], ddir)})", '',
           '## 要確認: 解ける問題 (人がチェックする)', '',
           '問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。'
           'このライブラリで解けることを確かめたら `[x]` にする。', '']
    out += [f"- [ ] [Library Checker - {info['title']}](https://judge.yosupo.jp/problem/{pid})"
            + (f' ({note})' if note else '') for pid, note, info in found] or ['- (候補なし)']
    write(P['docs'], '\n'.join(out + ['', body.strip(), '']))
    return [pid for pid, _, _ in found], rejected


def finish(run, ok, lines, fail=None):
    out = [f"[localgen] {run.kind} {run.name}: {'OK' if ok else 'FAIL'}"] + ['  ' + line for line in lines]
    if run.repairs:
        out.append('  repairs: ' + ', '.join(f'{k} x{v}' for k, v in sorted(run.repairs.items())))
        bent = sorted({k.split(':')[0] for k in run.repairs} & {'naive.cpp', 'gen.cpp', 'naive.py', 'gen.py'})
        if bent:
            out.append(f"  note: repairs changed {', '.join(bent)}; check that the brute force was not bent "
                       'to match the library (naive.cpp changes passed the local brute-force check)')
    out.append(f'  llm: {run.calls} calls, {run.gen_tokens / 1000:.1f}k tokens generated locally, {dur(now() - run.t0)}')
    if fail:
        out.append(f"  failure (full text: {run.save('last-failure.md', fail)}):")
        out += ['  | ' + line for line in clip(fail, 16, 1600).splitlines()]
    out.append(f'  log: {run.dir}')
    out.append('RESULT: ' + ('OK' if ok else 'FAIL'))
    text = '\n'.join(out)
    run.save('report.txt', text)
    run.save('report.json', json.dumps({
        'ok': ok, 'kind': run.kind, 'name': run.name, 'calls': run.calls, 'gen_tokens': run.gen_tokens,
        'prompt_tokens': run.prompt_tokens, 'seconds': round(now() - run.t0), 'repairs': dict(run.repairs),
        'lines': lines}, ensure_ascii=False, indent=1))
    print(text, flush=True)
    return 0 if ok else 1


def stress_line(res):
    s = res.get('stats', res)
    line = (f"OK {s['seeds']} seeds, {s['distinct']} distinct outputs, avg input {s['avg_in']:.0f} B, "
            f"slowest sol run {s['max_time'] * 1000:.0f} ms")
    p = s.get('perf')
    if p:
        size = f"{p['bytes'] // 1000} KB" if p['bytes'] >= 10000 else f"{p['bytes']} B"
        line += f"; perf {p['sec']:.2f} s on `gen 1 big` ({size})"
        warn = CFG.get('perf_warn_sec', 2)
        if p['sec'] > warn:   # 制限内でも遅すぎるのは計算量が仕様と違うことが多い
            line += f' (slow: over {warn} s, check the complexity)'
    return line


def cmd_lib(a):
    global ROOT
    ctx = lib_context(a)
    ROOT = ctx['root']
    run = Run('lib', ctx['name'])
    steps = set((a.steps or 'lib,tests,stress,docs').split(','))
    P, L = ctx['paths'], ctx['labels']
    ensure_ollama()
    run.log(f"lib {ctx['name']}: refs {', '.join(ctx['ref_names']) or '-'}")
    lines = []
    if 'lib' in steps and (a.force or not os.path.exists(P['lib'])):
        user = prompt('library', lib=L['lib'], spec=ctx['spec'], refs=ctx['lib_refs'])
        code = ''
        for attempt in range(3):   # アルゴリズムがわからず、コードなしで断ることがある。出し直させる
            nudge = '' if attempt == 0 else (
                '\n\nYour previous attempt ended without code. Write your best implementation of the specified '
                f'algorithm now, in one ```{CODE_LANG} block; the harness tests it and reports failures back to you.')
            code = extract_code(chat(run, 'library', ctx['sys_lib'], user + nudge, think('library')))
            if code:
                break
        if not code:
            return finish(run, False, ['library: the model returned no code 3 times; '
                                       'explain the algorithm with --hint'])
        write(P['lib'], sanitize_library(code))
        made = 'generated'
    elif not os.path.exists(P['lib']):
        return finish(run, False, [f"{L['lib']} does not exist (add lib to --steps)"])
    else:
        made = 'kept existing'
    ok, err = compile_loop(run, P['lib'], L['lib'], ctx['sys_lib'], True)
    lines.append(f"library: {L['lib']} ({nlines(read(P['lib']))} lines, {made})")
    if not ok:
        return finish(run, False, lines, fail=f"{L['lib']} does not compile:\n{err}")
    run.log(lines[-1])
    if 'tests' in steps:
        gen_tests(run, ctx, a.force)
    res = None
    if 'stress' in steps:
        res = stress_loop(run, ctx)
        lines[0] = f"library: {L['lib']} ({nlines(read(P['lib']))} lines, {made})"   # 修正で変わる
        lines.append(f"tests: {ctx['tdir_rel']}/ (gen {nlines(read(P['gen']))}, sol {nlines(read(P['sol']))}, "
                     f"naive {nlines(read(P['naive']))} lines)")
        if not res['ok']:
            lines.append(f"stress: FAIL {res['kind']}" + (f" at seed {res['seed']}" if 'seed' in res else ''))
            return finish(run, False, lines, fail=res['text'])
        lines.append('stress: ' + stress_line(res))
        run.log(lines[-1])
        issues = review_library(run, ctx)
        lines.append('review: ' + ('; '.join(issues) + ' (read the library before accepting it)' if issues
                                   else 'follows the specification (local LLM check)'))
        run.log(lines[-1])
    if 'docs' in steps:
        found, rejected = make_docs(run, ctx, res, problems=not a.no_problems)
        lines.append(f"docs: {L['docs']} (Library Checker verified: {', '.join(found) or '-'}"
                     + (f"; rejected: {', '.join(rejected)}" if rejected else '') + ')')
    return finish(run, True, lines)


# ---------------------------------------------------------------- test: ストレステストだけ

def test_context(root, tdir, spec=''):
    global CODE_LANG
    if not os.path.isabs(tdir) and not os.path.isdir(tdir):   # test/<name> は --root から見たパスとして読む
        tdir = os.path.join(root, tdir)
    tdir = os.path.abspath(tdir)
    tdir_rel = rel(tdir, root)
    sol = os.path.join(tdir, 'sol.cpp')
    incs = re.findall(r'^\s*#\s*include\s+"([^"]+)"', read(sol), re.M) if os.path.exists(sol) else []
    if os.path.exists(os.path.join(tdir, 'sol.py')):   # Python のテスト: LIB = '<相対パス>' からライブラリを知る
        CODE_LANG = 'python'
        incs = re.findall(r"^LIB\s*=\s*'([^']+)'", read(os.path.join(tdir, 'sol.py')), re.M)
    lib = os.path.normpath(os.path.join(tdir, incs[-1])) if incs else ''
    lib_rel = rel(lib, root) if lib else f'{tdir_rel}/(library)'
    if not spec:   # 仕様の代わりに docs を渡す
        docs = glob.glob(os.path.join(root, 'docs', '**', os.path.basename(tdir) + '.md'), recursive=True)
        spec = clip(read(docs[0]), 80, 6000) if docs else '(no specification; infer it from the library code)'
    return make_ctx(root, toplevel(HERE), os.path.basename(tdir), lib_rel, tdir_rel, spec,
                    lib_rel.startswith('Graph/'), CFG['seeds'])


def cmd_test(a):
    global ROOT
    ROOT = os.path.abspath(a.root) if a.root else toplevel(os.getcwd())
    ctx = test_context(ROOT, a.tdir)
    ctx['seeds'] = a.seeds or ctx['seeds']
    ctx['eps'] = a.eps
    ctx['perf'] = 'big' if a.perf else ''
    run = Run('test', ctx['name'])
    res = stress(run, ctx)
    if res['ok']:
        return finish(run, True, ['stress: ' + stress_line(res)])
    return finish(run, False, [f"stress: FAIL {res['kind']}"], fail=describe_failure(res, ctx['labels']))


# ---------------------------------------------------------------- file: 1 ファイルの生成・書き換え

def cmd_file(a):
    global ROOT
    ROOT = root = os.path.abspath(a.root) if a.root else toplevel(os.getcwd())
    repo = toplevel(HERE)
    path = os.path.abspath(a.path)
    rp = rel(path, root)
    run = Run('file', re.sub(r'[^A-Za-z0-9_.-]', '_', os.path.basename(path)) or 'file')
    task = a.task or read(a.task_file)
    if a.hint:
        task += f'\n\nNote: {a.hint}'
    exists = os.path.exists(path)
    cur = read(path) if exists else ''
    cpp = is_cpp(path)
    libstyle = cpp and not re.search(r'#\s*include', cur) and (exists or os.path.splitext(path)[1] in ('.hpp', ''))
    graph = rp.startswith('Graph/') or 'Graph<' in task
    sys_lib, sys_test = system_prompts(root, repo, graph)
    system = sys_lib if libstyle else sys_test if cpp else prompt('system_generic')
    lang = 'cpp' if cpp else os.path.splitext(path)[1].lstrip('.')
    refs = ''.join(section(f'Reference: {r}', load_ref(repo, root, r), 200, 'cpp' if is_cpp(r) else '')
                   for r in a.ref or [])
    ensure_ollama()
    user = prompt('file', task=task, refs=refs,
                  action=f'Modify the file `{rp}` as instructed.' if exists else f'Create the file `{rp}`.',
                  current=f'\n# Current `{rp}`\n{fence(cur, lang)}\n' if exists else '',
                  answer=f"Output the complete {'modified' if exists else 'new'} file `{rp}` in one ```{lang} block.")
    run.log(f'file {rp}: {"edit" if exists else "new"}')
    code = extract_code(chat(run, 'file', system, user, a.think or think('file')))
    if not code:
        return finish(run, False, ['the model returned no code'])
    write(path, sanitize_library(code) if libstyle else code, keep_eol=True)
    lines = []
    if cpp:
        ok, err = compile_loop(run, path, rp, system, libstyle)
        if not ok:
            return finish(run, False, [f'{rp}: does not compile'], fail=err)
        lines.append(f'{rp}: compiles (g++ -fsyntax-only)')
    elif path.endswith('.json'):
        try:
            json.loads(read(path))
        except ValueError as e:
            lines.append(f'warning: not valid JSON ({e})')
    elif path.endswith('.py'):
        r = subprocess.run([sys.executable, '-m', 'py_compile', path], capture_output=True, text=True)
        lines.append('python: compiles' if r.returncode == 0 else f'warning: py_compile failed: {r.stderr.strip()[:300]}')
    if a.test:
        ctx = test_context(root, a.test, spec=task)
        key = next((k for k, p in ctx['paths'].items() if os.path.normcase(p) == os.path.normcase(path)), None)
        res = stress_loop(run, ctx, allowed=None if a.allow_tests else [key] if key else ['__none__'])
        if not res['ok']:
            return finish(run, False, lines + [f"stress: FAIL {res['kind']}"], fail=res['text'])
        lines.append('stress: ' + stress_line(res))
    new = read(path)
    sm = __import__('difflib').SequenceMatcher(None, cur.splitlines(), new.splitlines())
    added = sum(j2 - j1 for op, i1, i2, j1, j2 in sm.get_opcodes() if op in ('replace', 'insert'))
    removed = sum(i2 - i1 for op, i1, i2, j1, j2 in sm.get_opcodes() if op in ('replace', 'delete'))
    lines.insert(0, f'{rp}: {nlines(new)} lines (+{added} -{removed})')
    if exists and nlines(new) < nlines(cur) * 0.5 and not a.allow_shrink:
        lines.append('warning: the file shrank by more than half; check that nothing was dropped (git diff)')
    return finish(run, True, lines)


# ---------------------------------------------------------------- snippet: cpp.json に登録 (LLM なし)

def object_end(text, start):
    depth, i, in_str = 0, start, False
    while i < len(text):
        c = text[i]
        if in_str:
            if c == '\\':
                i += 1
            elif c == '"':
                in_str = False
        elif c == '"':
            in_str = True
        elif c == '{':
            depth += 1
        elif c == '}':
            depth -= 1
            if depth == 0:
                return i
        i += 1
    return -1


def cmd_snippet(a):
    root = os.path.abspath(a.root) if a.root else toplevel(os.getcwd())
    target = os.path.join(root, 'cpp.json')
    rows = []
    for lib in a.libs:
        key = a.prefix if a.prefix and len(a.libs) == 1 else os.path.splitext(os.path.basename(lib))[0]
        body = ',\n'.join('            ' + json.dumps(line.replace('$', '\\$'), ensure_ascii=False)
                          for line in read(lib).rstrip('\n').splitlines())
        entry = (f'    {json.dumps(key)}: {{\n        "prefix": {json.dumps(key)},\n        "body": [\n{body}\n'
                 f'        ],\n        "description": {json.dumps(a.description or "", ensure_ascii=False)}\n    }}')
        text = read(target)
        m = re.search(r'^[ \t]*' + re.escape(json.dumps(key)) + r'\s*:\s*\{', text, re.M)
        if m:
            if not a.force:
                rows.append(f'{key}: already in cpp.json (use --force to replace)')
                continue
            s = text.rfind('\n', 0, m.start()) + 1
            text = text[:s] + entry + text[object_end(text, m.end() - 1) + 1:]
            rows.append(f'{key}: replaced')
        else:
            end = text.rstrip().rfind('}')
            prev = text[:end].rstrip()
            sep = '' if prev.endswith((',', '{')) else ','
            text = prev + sep + '\n' + entry + ',\n' + text[end:]
            rows.append(f'{key}: added ({nlines(read(lib))} lines)')
        write(target, text, keep_eol=True)
    print('\n'.join(rows))
    return 0


# ---------------------------------------------------------------- doctor

def cmd_doctor(a):
    ok = True
    try:
        ensure_ollama()
        print('ollama:', ollama('/api/version').get('version'))
        tags = [m.get('name') for m in ollama('/api/tags').get('models', [])]
        has = CFG['model'] in tags
        ok &= has
        print('model:', CFG['model'], 'present' if has else f'MISSING -> ollama pull {CFG["model"]}')
    except SystemExit as e:
        print(e)
        ok = False
    r = subprocess.run([gxx_exe(), '--version'], capture_output=True, text=True, env=gxx_env())
    print('g++:', (r.stdout.splitlines() or ['MISSING'])[0])
    print('prelude:', PRELUDE, 'ok' if os.path.exists(PRELUDE) else 'MISSING')
    print('work dir:', WORK)
    if ok and a.speed:
        run = Run('doctor', 'speed')
        t = now()
        chat(run, 'speed', 'You are helpful.', 'Write a C++ function that returns the gcd of two long longs.', 'low')
        ps = ollama('/api/ps').get('models', [])
        gpu = next((m.get('size_vram', 0) / max(m.get('size', 1), 1) for m in ps if m.get('name') == CFG['model']), 0)
        print(f'speed: {run.gen_tokens / max(now() - t, 1e-9):.0f} tokens/s (incl. load), on GPU {gpu:.0%}')
    return 0 if ok else 1


# ---------------------------------------------------------------- main

def main():
    p = argparse.ArgumentParser(description='Local code generation with gpt-oss (Ollama), checked by g++ and stress tests.')
    sub = p.add_subparsers(dest='cmd', required=True)

    q = sub.add_parser('lib', help='generate a library, its tests and docs from a spec file')
    q.add_argument('spec')
    q.add_argument('--steps', help='comma list of lib,tests,stress,docs (default: all)')
    q.add_argument('--force', action='store_true', help='regenerate files that already exist')
    q.add_argument('--hint', help='extra note added to the spec (e.g. after a failure)')
    q.add_argument('--seeds', type=int)
    q.add_argument('--root', help='where files are written (default: git top level of cwd)')
    q.add_argument('--no-ref', action='store_true', help='do not add a reference library automatically')
    q.add_argument('--exclude-ref', action='append', help='names not to use as references')
    q.add_argument('--no-problems', action='store_true', help='skip the Library Checker lookup')
    q.set_defaults(fn=cmd_lib)

    q = sub.add_parser('file', help='create or rewrite one file')
    q.add_argument('path')
    g = q.add_mutually_exclusive_group(required=True)
    g.add_argument('--task')
    g.add_argument('--task-file')
    q.add_argument('--ref', action='append', help='file to show as reference: path or rev:path')
    q.add_argument('--test', help='test directory (test/<name>) to stress after writing')
    q.add_argument('--allow-tests', action='store_true', help='let repairs change the test files too')
    q.add_argument('--allow-shrink', action='store_true')
    q.add_argument('--hint')
    q.add_argument('--think', choices=('low', 'medium', 'high'))
    q.add_argument('--root')
    q.set_defaults(fn=cmd_file)

    q = sub.add_parser('test', help='build and stress test test/<name> (no LLM)')
    q.add_argument('tdir')
    q.add_argument('--seeds', type=int)
    q.add_argument('--eps', type=float, default=0.0)
    q.add_argument('--perf', action='store_true', help='also time sol on `gen 1 big`')
    q.add_argument('--root')
    q.set_defaults(fn=cmd_test)

    q = sub.add_parser('snippet', help='add libraries to cpp.json as VS Code snippets (no LLM)')
    q.add_argument('libs', nargs='+')
    q.add_argument('--prefix')
    q.add_argument('--description')
    q.add_argument('--force', action='store_true')
    q.add_argument('--root')
    q.set_defaults(fn=cmd_snippet)

    q = sub.add_parser('doctor', help='check Ollama, the model and g++')
    q.add_argument('--speed', action='store_true')
    q.set_defaults(fn=cmd_doctor)

    a = p.parse_args()
    return a.fn(a)


if __name__ == '__main__':
    sys.exit(main())
