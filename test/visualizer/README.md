# アルゴリズムのビジュアライザ

`docs/visualizer/` (GitHub Pages で公開) を作り、検査するための道具。

| 場所 | 内容 |
|---|---|
| `pages/<名前>.md` | 1 ページ分の原稿。タイトル、定義、疑似コード、用語、凡例、練習問題と、localgen に渡す実装の指示 |
| `contract.md` | `algo.js` の書き方の約束 (localgen に渡す) |
| `make.py` | 原稿から `algo.js` と愚直解を localgen に書かせ、検査に落ちたら直させる。HTML も作り直す |
| `check.js` | `algo.js` の結果を愚直解とランダムな入力で比べる。`--browser` で実際の画面を操作して調べ、`shots/` に画像を残す |
| `dump.js` | ステップの説明文とビューの中身を文字で出す |
| `links.js` | 練習問題の URL が開けて、題名が合うかを調べる |
| `sheet.py` | 画像を 1 枚にまとめる (4 ページずつ見ると読みやすい) |
| `build.js` | 原稿から `docs/visualizer/<名前>/index.html` と一覧 `docs/index.html` を作る |

## 1 回分の手順 (30 個ほど)

1. 作業ツリーは `.claude/worktrees/scc-visualizer`、ブランチは `pages/visualizers`。`git fetch` し、`git merge origin/main` で main に追いつく (push 済みのブランチなので rebase や force push はしない)。
2. まだ `pages/` にないアルゴリズムを `lib/*` ブランチから選ぶ。1 ステップずつ見て面白いもの (グラフ、木、文字列、幾何、DP、データ構造) を優先し、分野が偏らないようにする。ソースの置き場所で分野が決まらないもの (`segmenttree` など) は、原稿に `category: DataStructure` のように書く。入出力の高速化や modint など、動きを見せても意味がないものは選ばない。
3. `pages/<名前>.md` を書く。原稿の形は `pages/` の既存のものに合わせる。
   - 必ず入れるもの: 定義 (問題の定義と、解き方の考え方)、疑似コード (C++ のコードではなく言葉で)、練習問題。
   - 練習問題は `lib/<名前>` の `docs/` にあるものを元にし、`node links.js <名前>...` で、URL が開けて題名が合うことを確かめる。確かめられないものは載せない。
   - 実装の指示には、入力の形と上限、用意する例 (3〜4 個)、ビュー、ステップごとの疑似コードのキーと説明文を書く。
4. `python test/visualizer/make.py <名前>...` をバックグラウンドで回し (1 個あたり 3〜4 分)、終わったら結果を読む。`FAIL` は原稿を直すか、`algo.js` を数行直して `make.py` をもう一度回す。
5. 検査に通っても、見せ方が原稿とずれていることがある。`V=9 node test/visualizer/dump.js <名前>...` で説明文と状態を、`python test/visualizer/sheet.py mid|end <4 ページ>` の画像で見た目を確かめ、`algo.js` を直す。ローカル LLM がよく間違えるところ:
   - 説明文に変数名がそのまま残る (「点 p を積む」「j 文字まで一致」)
   - まだ決まっていない値を、空欄 (`null`) ではなく 0 や `-` で出す
   - まだ見ていない要素に `off` を付ける。終わった要素の状態が次のステップで消える
   - `parse` が返す名前が原稿と違う (愚直解と食い違う)
6. コミットして `pages/visualizers` に push する (ユーザーの許可済み)。main には push しない。main へのマージと公開はユーザーが行う。
