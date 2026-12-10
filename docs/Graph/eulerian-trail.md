# オイラー路 (Hierholzer)

コード: [`Graph/eulerian-trail.hpp`](../../Graph/eulerian-trail.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Eulerian Trail (Directed)](https://judge.yosupo.jp/problem/eulerian_trail_directed) (辺がないときの頂点の出力に注意)
- [ ] [Library Checker - Eulerian Trail (Undirected)](https://judge.yosupo.jp/problem/eulerian_trail_undirected) (`directed = false`)
- [ ] [ABC286 G - Unique Walk](https://atcoder.jp/contests/abc286/tasks/abc286_g) (必ず通る辺以外で縮約して、オイラー路があるか)

## 説明

全ての辺をちょうど 1 回ずつ通る路を Hierholzer 法で O(N + M) で求める。存在の条件は、辺のある頂点が連結で、有向なら「出次数 - 入次数」が +1 と -1 の頂点が高々 1 つずつ (ほかは 0)、無向なら奇数次数の頂点が 0 か 2 個。

## 使い方

- `eulerian_trail(g, directed = true, start = -1)`: `{あるか, 辺の列}`。辺は `Edge<T>` で、`res[i].to == res[i + 1].from`。通った向きで入っている (無向でも `from` から `to` へ進んだ)
  - 有向グラフは `add_d_edge`、無向グラフは `add_edge` で作り、無向なら `directed = false` にする
  - `start >= 0` なら、その頂点から始まる路を探す
  - 辺が 1 本もなければ `{true, {}}`
- 頂点の列は `res[0].from` と各辺の `to` を並べる

## 注意

- 辺は `idx` で区別する (無向の 1 本は同じ `idx` の 2 つ)。`add_edge` / `add_d_edge` で作れば満たす。
- 閉路 (始点 = 終点) が欲しいときは、次数の条件 (有向なら全頂点で出次数 = 入次数、無向なら全頂点が偶数次数) を別に確かめる。
- 再帰しない。

## テスト

[`test/eulerian-trail/`](../../test/eulerian-trail/) にジェネレータ・解答・愚直解がある。愚直解は始点を全通り試し、未使用の辺をたどる全探索。解答側では、返した路がつながっているか、全辺を 1 回ずつ使うか、start から始まるかを確かめる。自己ループ・多重辺・孤立点を含む。
