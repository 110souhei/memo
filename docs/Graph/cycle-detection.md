# 閉路検出

コード: [`Graph/cycle-detection.hpp`](../../Graph/cycle-detection.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Cycle Detection (Directed)](https://judge.yosupo.jp/problem/cycle_detection) (辺の `idx` を出力)
- [ ] [Library Checker - Cycle Detection (Undirected)](https://judge.yosupo.jp/problem/cycle_detection_undirected) (`directed = false`。頂点は各辺の `from`)
- [ ] [ABC285 D - Change Usernames](https://atcoder.jp/contests/abc285/tasks/abc285_d) (名前を頂点にした有向グラフに閉路がなければ Yes)
- [ ] [ABC311 C - Find it!](https://atcoder.jp/contests/abc311/tasks/abc311_c) (閉路の辺の `from` を順に出力)

## 説明

DFS で、探索中 (帰りがけ前) の頂点に戻る辺を見つけたら、その頂点から今の頂点までの DFS の経路とその辺が閉路になる。O(N + M)。

## 使い方

- `cycle_detection(g, directed = true)`: `Graph<T>` の閉路を 1 つ探し、辺 (`Edge<T>`) を順に返す。`res[i].to == res[i + 1].from`、最後の辺の `to` は最初の辺の `from`。閉路がなければ空
  - 有向グラフは `add_d_edge`、無向グラフは `add_edge` で作り、無向なら `directed = false` にする

## 注意

- 無向グラフでは、来た辺と同じ `idx` の辺は戻らないものとして扱う。そのため `idx` が辺ごとに違うこと (`add_edge` で作れば満たす)。多重辺は長さ 2、自己ループは長さ 1 の閉路になる。
- 返す閉路は同じ頂点を 2 度通らない。最短の閉路とは限らない。
- 再帰しない。

## テスト

[`test/cycle-detection/`](../../test/cycle-detection/) にジェネレータ・解答・愚直解がある。愚直解は、有向なら入次数 0 の頂点を消していく方法、無向なら辺数と「頂点数 - 連結成分数」の比較で閉路の有無を求める。解答側では、返した辺がつながって閉路になっているか、同じ辺・頂点を 2 度使っていないかを確かめる。自己ループ・多重辺を含む。
