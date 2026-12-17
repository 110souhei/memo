title: 最短経路 (Bellman-Ford 法)
lead: 負のコストの辺があっても使える最短経路。全部の辺を見ることを、高々 N 回くり返す。
source: Graph/bellman_ford.hpp
complexity: O(N × M)

## 定義
辺に負のコストもあるグラフで、出発点 s から各頂点への最短距離を求める。コストの合計が負の閉路 (負閉路) に s から届くときは、何周もするといくらでも短くなるので、最短距離が決まらない。

辺 u → v を見て、dist[u] + w の方が小さければ dist[v] を更新することを緩和という。全部の辺を 1 回ずつ緩和することを k 回くり返すと、辺を k 本まで使う最短経路は必ず求まっている。負閉路がなければ最短経路の辺は N - 1 本以下なので、N 回目にまだ更新があれば負閉路がある。

## 疑似コード
init|dist[v] ← ∞, dist[s] ← 0
round|1 回目から N 回目まで:
edge|    全部の辺 u → v (コスト w) について:
relax|        dist[u] + w < dist[v] なら dist[v] ← dist[u] + w
stop|    1 度も更新がなければ: dist が答え。終わる
neg|N 回目にも更新があれば: 負閉路がある

## 用語
緩和: 辺を 1 本使って、距離を短くできるかを調べて更新すること。
負閉路: 1 周したときのコストの合計が負になる閉路。

## 凡例
node: まだ届いていない
node active: 距離がわかっている頂点
node done: 最短距離が確定
edge now: いま見ている辺
edge use: 最短経路の辺 (いまの時点)

## 問題
- [AOJ GRL_1_B - Single Source Shortest Path (Negative Edges)](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_1_B) そのまま
- [ABC061 D - Score Attack](https://atcoder.jp/contests/abc061/tasks/abc061_d) 符号を反転して最長経路を求める

## 実装
Input: parseGraph weighted, maxN 7, maxM 12, minW -20, maxW 99 (directed, start 0). inputHelp: 1 行目に「頂点数 辺数」、続けて辺「u v コスト」を 1 行ずつ (0-indexed、有向、7 頂点・12 辺まで、コストは -20〜99)。出発点は頂点 0。
Presets: 基本の例 (5 7 / 3 4 2 / 2 3 -3 / 1 3 4 / 1 2 -2 / 0 2 6 / 0 1 5 / 4 1 8, pos 0(90,220) 1(260,90) 2(260,350) 3(450,220) 4(620,220)); 負閉路がある (4 5 / 0 1 2 / 1 2 3 / 2 3 -4 / 3 1 -1 / 0 3 10); 1 回で終わる順番 (5 4 / 0 1 3 / 1 2 -1 / 2 3 4 / 3 4 -2).
Random: n 5, m 7, weights -3..12.
Views: graph 'グラフ' (directed, edge label = w, node sub = dist or '∞'; before the end: 'active' if dist is finite, after a successful end 'done' for the vertices with finite dist; 'cur' for the end vertex v of the edge being looked at; edge state 'use' if it is the last edge that updated its end vertex, plus 'now' for the edge being looked at); table '距離' (head = vertices, one row 'dist' (number or '∞')); table '更新の回数' (head = 1..N, row 更新 = number of updates in each round, null for rounds that have not started).
Steps: first at [init] `出発点 0 の距離を 0、ほかは ∞ とする。`; for each round k and each edge: at [round, edge, relax] after the update `k 回目、辺 u → v (コスト w): dist[v] を old から new に更新する。`, or at [round, edge] `k 回目、辺 u → v (コスト w): u にまだ届いていないので、何もしない。` or `k 回目、辺 u → v (コスト w): dist[u] + w = x は dist[v] = y 以上なので、更新しない。`; after a round without an update at [stop] `k 回目は 1 度も更新がなかった。最短距離は 0, 3, ∞, ... 。` and finish; if round N had an update at [neg] `N 回目にも更新があったので、出発点から届く負閉路がある。最短距離は決まらない。` and finish.
Result: the array dist (null for unreachable), or the string 'negative cycle'.

## 愚直解
input: { n, edges: [{ u, v, w }] } (directed, w may be negative). Result: if a cycle with negative total weight is reachable from vertex 0, the string 'negative cycle', otherwise the array of shortest distances from vertex 0 (null if unreachable). Use Floyd-Warshall with Infinity for missing pairs (d[i][i] starts as min(0, self-loops)), skip pairs with Infinity; a vertex v with d[v][v] < 0 and d[0][v] finite (or v = 0) means a reachable negative cycle.
