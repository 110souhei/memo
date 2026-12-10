# 二部マッチング (Hopcroft-Karp)

コード: [`Graph/bipartite-matching.hpp`](../../Graph/bipartite-matching.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Matching on Bipartite Graph](https://judge.yosupo.jp/problem/bipartitematching) (`max_matching` と `matching`)
- [ ] [ABC091 C - 2D Plane 2N Points](https://atcoder.jp/contests/abc091/tasks/arc092_a) (赤と青の点の組める組を辺にする)
- [ ] [ALPC D - Maxflow](https://atcoder.jp/contests/practice2/tasks/practice2_d) (マスを市松模様に塗り分けて、隣どうしを辺にする)

## 説明

最短の増加路をまとめて探す Hopcroft-Karp 法で、二部グラフの最大マッチングを O(E √V) で求める。マッチングから König の定理で最小頂点被覆も求める。

## 使い方

- `BipartiteMatching bm(n, m)`: 左 n 頂点、右 m 頂点
- `bm.add_edge(l, r)`: 左 l と右 r の間の辺
- `bm.max_matching()`: 最大マッチングの大きさ。辺を足してから呼び直すと続きから増やす
- `bm.ml[l]`, `bm.mr[r]`: 組む相手 (なければ -1)
- `bm.matching()`: 組 `{l, r}` の列
- `bm.min_vertex_cover()`: 最小頂点被覆 `{左の頂点の列, 右の頂点の列}`。大きさは最大マッチングと同じ。`max_matching` の後に呼ぶ。補集合が最大独立集合
- `bipartite_matching(g)`: `Graph<T>` (無向) の最大マッチング。頂点ごとの相手の列 (なければ -1) を返す。二部グラフでなければ空

## 注意

- 再帰しないので、深い増加路でもスタックは溢れない。
- 左右それぞれ 10^5 頂点、2 × 10^5 辺のランダムなグラフで 0.02 秒 (手元)。
- 重み付きや一般のグラフのマッチングではない。

## テスト

[`test/bipartite-matching/`](../../test/bipartite-matching/) にジェネレータ・解答・愚直解がある。愚直解は使った右の頂点の集合の bit DP と、`Graph` 版用に頂点の集合の bit DP と彩色の全列挙。解答側では、マッチングと頂点被覆が正しいか (辺が実在する、頂点が重ならない、全辺を覆う) を確かめる。多重辺と、二部グラフでないグラフを含む。
