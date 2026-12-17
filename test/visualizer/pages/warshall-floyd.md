title: 全点対最短経路 (Warshall-Floyd 法)
lead: すべての 2 頂点の組の最短距離を、経由してよい頂点を 1 つずつ増やしながら求める。
source: Graph/warshall_floyd.hpp
complexity: O(N^3)

## 定義
すべての頂点の組 (i, j) について、i から j への最短距離を求める問題を全点対最短経路問題という。

経由してよい頂点を 0 から k までに限ったときの最短距離を考える。k を新しく使えるようにすると、i から j への経路は「k を通らない」か「i → k → j と通る」かのどちらかになる。後者の長さは d[i][k] + d[k][j] なので、小さい方を選べばよい。k を最後まで増やすと、本当の最短距離になる。

## 疑似コード
init|d[i][j] ← 辺 i → j のコスト (なければ ∞), d[i][i] ← 0
k|k = 0, 1, ..., N-1 の順に:
ij|    全部の組 (i, j) について:
upd|        d[i][k] + d[k][j] < d[i][j] なら:
upd|            d[i][j] ← d[i][k] + d[k][j]
end|d が全部の組の最短距離になる

## 用語
k: 新しく経由できるようにする頂点。k のループがいちばん外側でないと、正しく求まらない。
d[i][i]: 計算のあとに負の値になっていたら、i を通る負閉路がある。

## 凡例
cell range: k の行と列 (k を出発・到着する距離)
cell cur: いま更新したマス
node cur: 経由する頂点 k

## 問題
- [AOJ GRL_1_C - All Pairs Shortest Path](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_1_C) 負閉路の判定も必要
- [ABC079 D - Wall](https://atcoder.jp/contests/abc079/tasks/abc079_d) 数字の書き換えを辺と見る
- [ABC073 D - joisino's travel](https://atcoder.jp/contests/abc073/tasks/abc073_d) 距離を求めてから順番を全部試す

## 実装
Input: parseGraph weighted, maxN 7, maxM 20, minW 1, maxW 50 (directed). inputHelp: 1 行目に「頂点数 辺数」、続けて辺「u v コスト」を 1 行ずつ (0-indexed、有向、7 頂点・20 辺まで、コストは 1〜50)。
Presets: 基本の例 (5 8 / 0 1 3 / 0 2 8 / 1 2 2 / 1 3 7 / 2 3 1 / 3 4 2 / 4 0 4 / 2 4 9); 一本道の輪 (5 5 / 0 1 1 / 1 2 1 / 2 3 1 / 3 4 1 / 4 0 1); 届かない組がある (5 5 / 0 1 4 / 1 2 1 / 0 2 9 / 3 4 2 / 4 3 5).
Random: n 5, m 8, weights 1..15.
If there are several edges i → j use the smallest weight.
Views: main table 'd[i][j] (行 i から列 j へ)' (head = vertices, one row per i with name = i; cells number or '∞'; during round k the cells of row k and column k have state 'range', the updated cell has 'cur'); graph 'グラフ' (directed, edge label = w, 'cur' for the vertex k, in an update step 'active' for the vertices i and j).
Steps: first at [init] `辺のコストを表に書く。辺がない組は ∞、自分自身は 0。`; for each k one step at [k, ij] `k = K: 頂点 K を経由してよいことにする。` (if no pair improves add ` 短くなる組はない。`); then for every improved pair (i, j) in row order one step, after the update, at [upd] `i → K → j: a + b = c < old なので、d[i][j] を c にする。` (old may be ∞); last at [end] `全部の頂点を経由できるようになった。表が最短距離。`
Result: the matrix d as an array of arrays, null for unreachable pairs.

## 愚直解
input: { n, edges: [{ u, v, w }] } (directed, w >= 1). Result: the n x n matrix of shortest distances (0 on the diagonal, null if unreachable): for every start vertex run Bellman-Ford (n rounds over all edges).
