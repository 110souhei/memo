# 二重頂点連結成分分解と Block-Cut Tree

コード: [`Graph/block-cut-tree.hpp`](../../Graph/block-cut-tree.hpp) (要 [`Graph/graph-template.hpp`](../../Graph/graph-template.hpp))

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Biconnected Components](https://judge.yosupo.jp/problem/biconnected_components) (`comp_vertices` をそのまま出力する)
- [ ] [ABC318 G - Typical Path Problem](https://atcoder.jp/contests/abc318/tasks/abc318_g) (`tree` の A から C へのパス上の成分のどれかが B を含むか)
- [ ] [ARC062 F - Painting Graphs with AtCoDeer](https://atcoder.jp/contests/arc062/tasks/arc062_d) (成分ごとに頂点数と辺数を比べて、橋・閉路・それ以外に分けて数える)
- [ ] [ABC334 G - Christmas Color Grid 2](https://atcoder.jp/contests/abc334/tasks/abc334_g) (頂点 v を消すと連結成分は「v を含む成分の個数 - 1」増える。孤立点なら 1 減る)

## 説明

無向グラフの辺を二重頂点連結成分に分ける。異なる 2 辺が同じ成分になるのは、両方を通る単純閉路があるとき。橋は 1 本だけで 1 つの成分になる。辺はちょうど 1 つの成分に入るが、頂点は複数の成分に入りうる。2 つ以上の成分に入る頂点が関節点 (取り除くと連結成分が増える頂点) である。

Block-Cut Tree は、元の頂点と、それを含む成分を辺で結んだ森。「u から v への単純パスが必ず通る頂点」や「単純パスで通れる頂点」を、木の上のパスの問題に直せる。

DFS の lowlink で求める。O(N + M)。

## 使い方

- `BlockCutTree<T> bct(g)`: `Graph<T>` (`add_edge` で作った無向グラフ) から計算する。O(N + M)
- `bct.size()`: 成分の個数 K
- `bct.comp_vertices[i]`: 成分 i の頂点の列 (重複なし、順不同)
- `bct.comp_edges[i]`: 成分 i の辺番号 `idx` の列 (順不同)
- `bct.edge_comp[idx]`: 辺番号 idx の辺が入る成分の番号 (自己ループは -1)
- `bct.articulation`: 関節点 (昇順)
- `bct.is_articulation(v)`: v が関節点か。O(1)
- `bct.tree`: Block-Cut Tree (`Graph<int>`、N + K 頂点)。頂点 0..N-1 が元の頂点、N + i が成分 i。`bct.tree.g[v].size()` が v を含む成分の個数

## 注意

- 孤立点は、その 1 頂点だけで辺のない成分になる (Library Checker の出力と同じ)。そのため、どの頂点も 1 つ以上の成分に入る。
- 自己ループは無視する。どの成分にも入らず、自己ループしか持たない頂点は孤立点と同じ扱いになる。
- 多重辺は長さ 2 の閉路とみなし、同じ成分に入る。2 頂点の成分が橋とは限らないので、橋かどうかは `comp_edges[i].size() == 1` で判定する。
- 非連結でもよい。`tree` の連結成分は元のグラフの連結成分と対応する。
- 非再帰なので、深いグラフでもスタックは溢れない。
- 手元で N = M = 5 × 10^5 のとき、パスで 0.4〜0.6 秒、三角形の連なりで 0.3〜0.4 秒、1 つの閉路とランダムなグラフで 0.2〜0.3 秒 (グラフの構築と入出力は除く)。

## テスト

[`test/block-cut-tree/`](../../test/block-cut-tree/) にジェネレータ・解答・愚直解がある。愚直解は頂点を 1 つずつ取り除いて連結性を調べ、どの頂点を取り除いても離れない 2 辺を同じ成分とする。比べるのは成分の個数、辺の分け方、関節点。解答側では、成分の頂点が辺の端点の集合と一致することと、`tree` が正しい辺を持つ森であることも確かめる。N = 1、辺なし、自己ループだけ、多重辺、非連結、スター、閉路の連なりを含む。
