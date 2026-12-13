---
name: local-codegen
description: コードを書く作業 (ライブラリ一式・テスト・docs の新規作成、10 行を超える書き換え、cpp.json へのスニペット登録) をローカルの gpt-oss-20b に任せ、Claude の出力トークンを節約する。仕様の書き方、localgen.py の実行、レポートの読み方、失敗したときの対処。
---

# ローカル LLM でコードを生成する (localgen)

Claude はコードを直接書かない。短い仕様を書いて `.claude/localgen/localgen.py` に渡し、最後の短いレポートだけを読む。
ローカルの gpt-oss-20b (Ollama、全層 GPU で約 160 tok/s) がコードを書く。ハーネスが g++ の構文チェックとストレステスト (gen / sol / naive) で確かめ、失敗したらエラーを渡して直させる。
ローカル側で使うトークンは無料。Claude が払うのは仕様を書く数百トークンと、レポートやコードを読む分だけ。

## 使い分け

| 作業 | やり方 |
|---|---|
| 新しいライブラリ (本体・テスト・docs) | `lib <spec>` |
| 既存ライブラリのテストや docs だけ | `lib <spec> --steps tests,stress,docs` (本体はそのまま。テストもあれば残す) |
| 1 ファイルの新規作成、10 行を超える書き換え | `file <path> --task "..."` |
| 数行の修正 | Claude が Edit で直す (ローカルに頼む方が高くつく) |
| テストを回すだけ | `test test/<name>` (LLM なし) |
| cpp.json へのスニペット登録 | `snippet <lib>...` (LLM なし。JSON を手で書かない) |

コマンドはリポジトリのルートで `python .claude/localgen/localgen.py <サブコマンド> ...`。`lib` は 5〜20 分かかるので、Bash の `run_in_background: true` で回して完了の通知を待つ (待つ間に別の作業をしてよい)。GPU は 1 枚なので、`lib` を並べて回しても速くならない。1 つずつ回す。

### トークンを最小にする (既定の方針)

- 時間よりトークンを優先する (ユーザーの方針)。待ち時間は気にしない
- 長いセッションでは、やり取り 1 回ごとに会話全体を読み直す (キャッシュ読み込み)。途中経過を監視しない、ツール呼び出しは 1 回のメッセージにまとめる、などでやり取りの回数を減らす
- ライブラリが複数あるときは、仕様をまとめて書き、`python .claude/localgen/eval.py <spec>... --steps lib,tests,stress,docs` を 1 回バックグラウンドで回す (`C:/temp/localgen/eval/<日時>/<name>/` にできる)。FAIL と `OK*` のヒントもまとめて渡して回し直し、できたものをスクリプトで lib/* ブランチにコミットする
- 2026-12-13 の比較 (同じ 5 個): Claude の出力は localgen で 13k、Claude が直接書いて 28k。前回のサブエージェント方式は 1 個あたり 27k
- FAIL の原因がテスト側にあるとき (値が大きくなってオーバーフローする、図形が退化している、naive がコンパイルできない) は、`--steps tests,stress,docs --force --hint "..."` でテストだけ作り直す。2026-12-13 の 25 個では 1 回目に 20 個が通り (76 分)、残りの 5 個もヒントを付けた再実行で全部通った

## lib: 仕様からライブラリ一式を作る

1. 仕様を scratchpad に書く。本文は英語で短く書く (英語の方がトークンが少なく、gpt-oss も英語の指示に強い)。
   ```
   name: persistent-segment-tree
   path: DataStructure/persistent-segment-tree.hpp
   perf: N = Q = 2e5
   problems: range_kth_smallest, rectangle_sum
   ref: segmenttree
   ---
   - Persistent segment tree over a monoid (S, op, e given as function objects, like `segmenttree`).
   - API: `PersistentSegmentTree(const vector<S>& v, Op op, S e)`; `int set(int root, int i, S x)` returns the new root;
     `S prod(int root, int l, int r)` half-open, returns e when l == r; `S get(int root, int i)`. Version 0 = initial array.
   - Node pool in vectors, O(log N) per operation.
   - Brute force: copy the whole array for every version.
   ```
   - ヘッダー (`---` より上): `name` と `path` は必須。`perf` を書くと gen に最悪ケースを作らせ、sol の時間を測る (10 秒を超えたら直させる。2 秒を超えたらレポートに `slow` と出るので計算量を確かめる)。`problems` は Library Checker の問題 id の候補。ローカル LLM が出した候補と合わせ、ハーネスが実在を確かめ、問題文を読ませて解けると判断したものだけ docs に載せる。`ref` は API やスタイルを合わせたいファイル (`path` か `rev:path`。何個でも)。ほかに `test:`、`docs:`、`seeds:`、`eps:` (小数の出力を許容誤差で比べる)
   - 本文に書くこと: API (シグネチャ・意味・0-indexed か・半開区間か)、計算量、使うアルゴリズム、愚直解の作り方、端のケース
   - 本文に書かないこと: 実装の中身。似たライブラリを lib/* ブランチから 1 つ自動で選び、スタイルの例として渡すので、規約 (prelude、4 スペース、非再帰など) も書かなくてよい
   - `path` が `.py` で終わると Python モードになる (量子アルゴリズムは `Quantum/<name>.py`)。テストは gen.py / sol.py / naive.py。ライブラリは Python 3.12 + Qiskit 2.x の基本ゲートと `Statevector` だけを使い (QFT・GroverOperator・initialize などの部品は使わない)、確率はサンプリングせず厳密に出す。naive は numpy だけで計算する。Qiskit の読み込みに 1 回 1 秒ほどかかるので `seeds: 30` にする
2. 実行する: `python .claude/localgen/localgen.py lib <spec>`
   - 生成の順: ライブラリ → gen.cpp (先頭のコメントに、出す入力の形式 `// 出力:` と、sol / naive が出すもの `// 答え:` を書く。ないと書き直させる) → sol.cpp → naive.cpp (ライブラリを見せずに仕様だけから書かせる) → ストレステストと修正 → docs
   - ハーネスが自動ではねるもの: 先頭コメントのない gen.cpp、big を特別扱いする sol.cpp、ライブラリと同じアルゴリズムの naive.cpp (ローカル LLM が判定)、ライブラリを愚直な方法に置き換える修正。ストレステストは `-D_GLIBCXX_ASSERTIONS` 付きでビルドするので、範囲外アクセスはその場で落ちる (速さは付けずに測る)
   - すでにあるファイルは作り直さない (`--force` で作り直す)。`--steps lib,tests,stress,docs` で一部だけ回せる
3. 最後の `RESULT:` までの十数行を読む。

### RESULT: OK のとき

- `review:` に指摘がなければ、ライブラリは読まずに受け入れる (トークンを優先する方針)。指摘があるときだけライブラリ本体を Read し、仕様どおりか (API、計算量、O(N) の深さの再帰がないか) を確かめる。直す箇所が数行なら Edit で直し、`test test/<name>` で確かめる
  - 修正の途中で、テストを通すためにライブラリを愚直な方法へ置き換えることがある。ハーネスはそういう修正をはね、最後の review も計算量と仕様を見る
  - `review:` 行は、ローカル LLM が仕様と見比べた結果 (別のアルゴリズム、遅い方法、API の欠け)。指摘があればその点を重点的に読む。仕様どおりに直すなら `--steps lib,stress,docs --force --hint "..."` でライブラリだけ作り直す (テストは残る)
- テスト (gen / sol / naive) は読まない。読むのは失敗の原因を探すときだけ
- `note: repairs changed naive.cpp` は、修正のたびにローカルの判定 (愚直解のままか) を通っているので、読まなくてよい
- docs は流し読みでよい。問題リンクは Library Checker だけで、実在と問題文との関係は確かめてある。AtCoder の問題を載せたいときは手で足す

### RESULT: FAIL のとき

gpt-oss-20b はアルゴリズムを誤って覚えていることがある。そのときは何回修正させても同じ箇所をいじり続ける (レポートの `repairs` で同じファイルが何回も出る)。ハーネスでは埋まらない知識の穴なので、Claude が要点を教える。

1. レポートの failure 抜粋を見る。失敗した 1 ケースだけを切り出した小さな入力と、食い違った行が載っている。全文は `last-failure.md`
2. ライブラリ本体 (たいてい 100 行以下) を Read して、間違っている考え方を特定する
3. 正しいやり方を `--hint` に英語で 1 段落書き、続きから回す (ファイルは残っている):
   ```
   python .claude/localgen/localgen.py lib <spec> --steps stress,docs --hint "query(l, r): k = 31 - __builtin_clz(l ^ (r - 1)); never use the midpoint of a truncated block; ..."
   ```
   例: disjoint sparse table は 6 回の修正でも直らなかったが、段の選び方と構築を 1 段落で伝えたら 2 回の修正で通った。range-parallel-union-find は `OK*` (review が「1 組ずつ併合している」と指摘) だったが、倍々の構造を 1 段落で伝えて `--steps lib,stress --force` で作り直したら 1 分半で通った
- テストの側 (gen の形式、sol と naive の食い違い) が原因なら、`--hint` で gen の形式を指定する
- 仕様が曖昧だったときは仕様を直して `--force` で作り直す
- ヒントを渡してもだめなら、Claude が該当箇所だけ Edit で直して `test` で確かめる。ライブラリを丸ごと Claude が書き直すのは最後の手段
- LLM の思考と出力は log ディレクトリの `NN-<step>.md` にある。読むのは原因がどうしてもわからないときだけ

## file: 1 ファイルを作る・書き換える

```
python .claude/localgen/localgen.py file <path> --task "<what to do, in English>" [--ref <path>] [--test test/<name>]
```
- 既存のファイルは丸ごと書き直させる (300 行程度まで)。レポートの `+追加 -削除` 行数と `git diff --stat` で確かめる。半分以上消えたら警告が出る
- C++ なら構文チェックが通るまで直させる。`--test` を付けるとストレステストも回し、通るまでそのファイルを直させる (`--allow-tests` でテストのファイルも直してよくなる)
- 長い指示は `--task-file <file>` で渡す

## test / snippet / doctor

- `test test/<name> [--seeds 500] [--perf]`: gen / sol / naive をビルドして比べるだけ。Claude が手で直したあとの確認に使う
- `snippet <lib>... [--force]`: ライブラリをそのまま cpp.json のスニペットにする (キーと prefix はファイル名から拡張子を外したもの。`--force` で置き換え)
- `doctor [--speed]`: Ollama・モデル・g++ を確かめる。Ollama が止まっていれば起動する

## 決まり

- localgen のログ (`C:/temp/localgen/runs/`) やテストの入出力は、失敗の原因を探すとき以外読まない
- サブエージェントにライブラリを作らせない (1 体で数万トークンかかる)。メインの会話から localgen を直接回す
- コミットは Claude がする (localgen はコミットしない)。変わったファイルを `git status` で確かめてから
- ハーネスを直すとき (`prompts/` や `config.json`) は、`python .claude/localgen/eval.py` で過去のタスク 8 件を回し、成功数が下がらないことを確かめる (30〜60 分。background で。途中でハーネスを変えると結果が混ざる)
  - 基準 (2026-12-13): 8 件中 6 件がテスト通過 (うち prime-count と range-parallel-union-find は review が仕様違反を指摘して `OK*`)。FAIL は disjoint-sparse-table と double-ended-priority-queue (どちらも `--hint` が要る)。計 33 分
