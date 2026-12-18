title: 牛ゲー (差の制約を最短路で解く)
lead: 「x_v - x_u ≤ w」という形の制約を、u から v への重み w の辺にする。最短距離が、制約を満たす中で最大の x_v - x_0 になる。
source: Graph/difference-constraints.hpp
complexity: O(N M)

## 定義
変数 x_0, ..., x_{N-1} について、「x_v - x_u ≤ w」という形の制約がいくつもあるとき、x_v - x_0 が取りうる最大の値を求める。この形の問題を、牛ゲー (差分制約) という。

制約を u から v への重み w の辺にすると、どの道 0 → ... → v でも、制約を足し合わせて x_v - x_0 ≤ (道の重み) が成り立つ。だから x_v - x_0 は最短距離 d[v] 以下で、実際に x_v = d[v] とおくと全部の制約を満たす。負の閉路があれば、制約は矛盾していて解がない。0 から行けない頂点は、x_v をいくらでも大きくできる。

## 疑似コード
init|d[0] ← 0、ほかは ∞
round|N - 1 回くり返す: 全部の制約 (辺) を順に見る
relax|    d[u] + w < d[v] なら d[v] ← d[u] + w
check|最後にもう 1 回見て、まだ下げられる制約があれば: 矛盾 (負の閉路)
end|d[v] が x_v - x_0 の最大値 (∞ なら上限なし)

## 用語
差分制約: x_v - x_u ≤ w という形の不等式。
負の閉路: 重みの和が負の閉路。制約を足し合わせると 0 < 0 のような矛盾になる。

## 凡例
node active: 距離がわかった頂点
node cur: いま距離を下げた頂点
edge now: いま使った制約

## 問題
- [ABC404 G - Specified Range Sums](https://atcoder.jp/contests/abc404/tasks/abc404_g) 累積和を変数にする
- [ABC216 G - 01Sequence](https://atcoder.jp/contests/abc216/tasks/abc216_g) 制約が多いので、辺の重みを非負にして Dijkstra 法にする

## 実装
Input: Viz.parseGraph(text, { maxN: 8, maxM: 14, weighted: true, minW: -9, maxW: 20 }) (directed). parse returns { n, edges }. inputHelp: 1 行目に「変数の数 制約の数」、続けて制約「u v w」(x_v - x_u ≤ w) を 1 行ずつ (0-indexed、w は -9〜20)。
Presets: 基本の例 (5 7 / 0 1 4 / 0 2 6 / 1 2 1 / 2 3 3 / 1 3 7 / 3 4 2 / 4 1 -1); 負の重み (4 4 / 0 1 5 / 1 2 -3 / 0 2 4 / 2 3 2); 矛盾する (3 3 / 0 1 2 / 1 2 -4 / 2 1 3).
Random: Viz.randomGraph({ n: 5, m: 7, weighted: true, minW: -2, maxW: 9 }).
Views: graph '制約のグラフ (辺 u → v は x_v - x_u ≤ w)' (directed, edge label = w; node sub = d[v] or '∞'; 'active' if d is finite, plus 'cur' for the vertex lowered in this step; edge 'now' for the edge used in this step); table 'd (x_v - x_0 の最大値)' (head = vertices, row d, '∞' when infinite).
Steps: first at [init] `d[0] = 0、ほかは ∞ とする。`; per round at [round] `${k} 回目: 全部の制約を順に見る。`; per lowering at [relax] `x${v} - x${u} ≤ ${w}: d[${v}] を ${old} から ${new} に下げる。`; if a round changes nothing at [round] `${k} 回目は何も変わらなかったので、ここで終わり。` and go to the end; after N - 1 rounds, check: at [check] `x${v} - x${u} ≤ ${w} がまだ守れない。制約が矛盾している。` (first such edge) and stop, or at [check] `もう下げられる制約はない。`; last at [end] `x_v - x_0 の最大値は ${values joined with ', ' (∞ for infinite)}。` (not after a contradiction).
Write negative numbers in the messages as they are (no parentheses needed).
Result: null if a negative cycle reachable from 0 exists, else the array d with null for infinite.

## 愚直解
input: { n, edges: [{ u, v, w }] }. Floyd-Warshall on the matrix (dist[i][i] = 0, min over parallel edges). If some vertex k with dist[0][k] finite has dist[k][k] < 0, return null; else return dist[0][v] for every v, null if infinite.
