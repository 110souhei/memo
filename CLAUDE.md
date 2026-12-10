# memo: 競プロ用 C++ ライブラリ

## 構成
- 競技プログラミング用の C++ ライブラリ・スニペット置き場。ビルドシステムはない。
- `test/<ライブラリ名>/` にライブラリごとのテスト (ジェネレータ `gen.cpp`、`sol.cpp`、愚直解 `naive.cpp`) を置く。
- ライブラリはカテゴリーごとのフォルダに置く。ファイル名は `kebab-case.hpp`。
  - `DataStructure/`: セグメント木、BIT、Union-Find など
  - `Math/`: 数論、modint、行列、組合せなど
  - `Graph/`: グラフと木のアルゴリズム
  - `String/`: 文字列
  - `Geometry/`: 幾何
  - `Misc/`: どれにも入らないもの (座標圧縮、Mo など)
  - `template/t.cpp`: コンテスト用のテンプレート
- ライブラリの説明・使い方・解ける問題のタスク一覧は `docs/<ライブラリのパス>.md` に書き、ライブラリのファイルにはコードだけを置く (例: `Graph/scc.hpp` の説明は `docs/Graph/scc.md`)。古いライブラリにはファイル内に説明コメントが残っている。
- ライブラリは `#include` を持たず、`template/t.cpp` (`bits/stdc++.h`, `using namespace std`, `ll`, `P`, `rep`, `mod`, `inf`) に貼り付けて使う前提。`INF` は `cpp.json` の `main` スニペットにある。例外は `Geometry/cgl.hpp` (それ自体が 1 つのプログラム)。
- `Graph/*.hpp` は `Graph/graph-template.hpp` の `Graph<T>` / `Edge<T>` に依存する。最大流のように逆辺を自分で持つものも、`Graph<T>` から作れるようにする。
- `cpp.json` は VS Code のユーザースニペット (JSONC)。

## 確認方法
- C++ ファイルを Write / Edit すると、PostToolUse フック (`.claude/hooks/check-cpp.ps1`) が `g++ -fsyntax-only` を走らせる。失敗するとエラーが返ってくるので直す。
- 手動で確認するとき: `g++ -std=gnu++20 -fsyntax-only -x c++ -include .claude/hooks/prelude.hpp <file>`
- `-fsyntax-only` ではテンプレートが実体化されない。ロジックを変えたら `test/<ライブラリ名>/` のテストを回す。テストケースはトークン節約のため手で書かず、ジェネレータで作って保存する (手順は add-library スキル)。
- ローカルの g++ は MSYS2 の GCC 16。`bits/stdc++.h` が `<cassert>` を含まないので、手元で単体ビルドするときは `#include <cassert>` が要る。
- 実行ファイルまで作るときは PowerShell から g++ を呼び、環境変数 `TMP` / `TEMP` を ASCII だけのパスにする (ユーザー名に日本語が入っていてリンクに失敗する)。Bash から呼んだ g++ はエラーを出さずに失敗することがある。

## 書き方
- 既存ファイルのスタイル (インデント、命名) に合わせる。
- 説明 (docs) やコメントは日本語でよい。
