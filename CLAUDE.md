# memo: 競プロ用 C++ ライブラリ

## 構成
- 競技プログラミング用の C++ ライブラリ・スニペット置き場。ビルドシステムはない。
- `test/<ライブラリ名>/` にライブラリごとのテスト (ジェネレータ `gen.cpp`、`sol.cpp`、愚直解 `naive.cpp`) を置く。
- ライブラリは `#include` を持たず、`template/t.cpp` (`bits/stdc++.h`, `using namespace std`, `ll`, `P`, `rep`, `mod`, `inf`) に貼り付けて使う前提。`INF` は `cpp.json` の `main` スニペットにある。
- 拡張子なしのファイル (`segmenttree`, `union-find` など) も C++。例外は `vimrc`。
- `Graph/*.hpp` は `Graph/graph-template.hpp` の `Graph<T>` / `Edge<T>` に依存する。
- `cpp.json` は VS Code のユーザースニペット (JSONC)。
- 例外として `Quantum/*.py` は Python 3.12 + Qiskit 2.x の量子アルゴリズム (基本ゲートと `Statevector` だけを使う)。テストは `test/<ライブラリ名>/{gen,sol,naive}.py` で、localgen が `path` の拡張子 `.py` を見て Python 用に切り替える。

## コード生成はローカル LLM に任せる
- コードを書く作業 (ライブラリ一式・テスト・docs の新規作成、10 行を超える書き換え、cpp.json へのスニペット登録) は、Claude が直接書かずに local-codegen スキル (`.claude/localgen/localgen.py`、ローカルの gpt-oss-20b) で生成する。Claude は短い仕様を書き、レポートを読み、review が指摘したライブラリだけを読む。
- Claude が直接書くのは、数行の修正、localgen が 2 回失敗したもの、ハーネス自体 (`.claude/` の中) だけ。
- 時間がかかってもトークンが少ない方を選ぶ (ユーザーの方針)。複数のライブラリは 1 回のバックグラウンド実行にまとめて終わりの通知だけを待ち、読むのは `OK*` と FAIL のものだけにする。サブエージェントは使わない。

## 確認方法
- C++ ファイルを Write / Edit すると、PostToolUse フック (`.claude/hooks/check-cpp.ps1`) が `g++ -fsyntax-only` を走らせる。失敗するとエラーが返ってくるので直す。
- 手動で確認するとき: `g++ -std=gnu++20 -fsyntax-only -x c++ -include .claude/hooks/prelude.hpp <file>`
- `-fsyntax-only` ではテンプレートが実体化されない。ロジックを変えたら `test/<ライブラリ名>/` のテストを回す。テストケースはトークン節約のため手で書かず、ジェネレータで作って保存する (手順は add-library スキル)。
- ローカルの g++ は MSYS2 の GCC 16。`bits/stdc++.h` が `<cassert>` を含まないので、手元で単体ビルドするときは `#include <cassert>` が要る。

## 書き方
- 既存ファイルのスタイル (インデント、命名) に合わせる。
- 説明コメントは日本語でよい。
