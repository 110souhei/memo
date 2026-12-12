#!/usr/bin/env python3
"""localgen の評価。eval/*.md (過去に Opus のサブエージェントへ出した指示を仕様に変換したもの) で
`localgen.py lib` を回し、成功・修正回数・時間・ローカルで生成したトークン数を表にする。
リポジトリは汚さない (work_dir/eval/<日時>/<名前>/ に書く)。プロンプトや config.json を変えたら回して比べる。

  python .claude/localgen/eval.py                         eval/*.md を全部 (docs なし)
  python .claude/localgen/eval.py .claude/localgen/eval/hungarian.md --steps lib,tests,stress,docs
"""
import argparse
import datetime
import glob
import json
import os
import re
import shutil
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
CFG = json.load(open(os.path.join(HERE, 'config.json'), encoding='utf-8'))
WORK = os.path.abspath(os.environ.get('LOCALGEN_WORK') or CFG['work_dir'])


def main():
    for s in (sys.stdout, sys.stderr):   # LLM の文に cp932 にない文字 (U+2011 など) が混ざる
        try:
            s.reconfigure(encoding='utf-8', errors='replace')
        except Exception:
            pass
    p = argparse.ArgumentParser()
    p.add_argument('specs', nargs='*')
    p.add_argument('--steps', default='lib,tests,stress')
    a = p.parse_args()
    specs = a.specs or sorted(glob.glob(os.path.join(HERE, 'eval', '*.md')))
    base = os.path.join(WORK, 'eval', datetime.datetime.now().strftime('%Y%m%d-%H%M%S'))
    repo = os.path.normpath(os.path.join(HERE, '..', '..'))
    rows = []
    for spec in specs:
        name = os.path.splitext(os.path.basename(spec))[0]
        ws = os.path.join(base, name)
        os.makedirs(os.path.join(ws, 'Graph'), exist_ok=True)
        shutil.copy(os.path.join(repo, 'Graph', 'graph-template.hpp'), os.path.join(ws, 'Graph'))
        t = time.time()
        r = subprocess.run([sys.executable, os.path.join(HERE, 'localgen.py'), 'lib', spec, '--root', ws,
                            '--steps', a.steps], capture_output=True, text=True, encoding='utf-8', errors='replace')
        out = r.stdout + r.stderr
        with open(os.path.join(ws, 'localgen.out'), 'w', encoding='utf-8') as f:
            f.write(out)
        m = re.search(r'^  log: (.+)$', out, re.M)
        rep = {}
        if m and os.path.exists(os.path.join(m.group(1).strip(), 'report.json')):
            rep = json.load(open(os.path.join(m.group(1).strip(), 'report.json'), encoding='utf-8'))
        stress = next((line for line in rep.get('lines', []) if line.startswith('stress')), '-')
        review = next((line[len('review: '):] for line in rep.get('lines', []) if line.startswith('review')), '')
        flagged = bool(review) and not review.startswith('follows the specification')
        row = {'name': name, 'ok': r.returncode == 0, 'sec': round(time.time() - t), 'calls': rep.get('calls'),
               'gen_tokens': rep.get('gen_tokens'), 'repairs': sum((rep.get('repairs') or {}).values()),
               'stress': stress, 'review': review if flagged else ('ok' if review else '-'), 'flagged': flagged,
               'log': m.group(1).strip() if m else ws}
        rows.append(row)
        result = 'FAIL' if not row['ok'] else 'OK* ' if flagged else 'OK  '   # OK*: テストは通ったが review の指摘あり
        print(f"{name:32s} {result} {row['sec']:5d}s calls={row['calls']} "
              f"repairs={row['repairs']} tokens={row['gen_tokens']}  {stress[:90]}"
              + (f"\n{'':32s} review: {review[:150]}" if flagged else ''), flush=True)
    ok = sum(r['ok'] for r in rows)
    flagged = sum(r['ok'] and r['flagged'] for r in rows)
    summary = [f'# localgen eval {os.path.basename(base)} ({CFG["model"]})', '',
               f'{ok}/{len(rows)} OK ({flagged} of them flagged by the review), '
               f'total {sum(r["sec"] for r in rows) // 60} min, '
               f'{sum(r["gen_tokens"] or 0 for r in rows) / 1000:.0f}k tokens generated locally', '',
               '| name | result | time | LLM calls | repairs | stress | review |', '|---|---|---|---|---|---|---|']
    summary += [f"| {r['name']} | {'OK' if r['ok'] else 'FAIL'} | {r['sec'] // 60}m{r['sec'] % 60:02d}s | {r['calls']} "
                f"| {r['repairs']} | {r['stress']} | {r['review']} |" for r in rows]
    os.makedirs(base, exist_ok=True)
    with open(os.path.join(base, 'summary.md'), 'w', encoding='utf-8') as f:
        f.write('\n'.join(summary) + '\n')
    print('\n'.join(summary[:3]))
    print('summary:', os.path.join(base, 'summary.md'))
    return 0 if ok == len(rows) else 1


if __name__ == '__main__':
    sys.exit(main())
