title: 最短経路 (Dijkstra 法)
lead: 辺のコストが 0 以上のグラフで、出発点から全頂点への最短距離を、近い頂点から順に確定させる。
source: Graph/dijkstar.hpp
complexity: O((N + M) log N)

## 定義
辺にコストがついたグラフで、出発点 s から各頂点までの経路のうち、コストの合計が最小のものを最短経路、その合計を最短距離という。Dijkstra 法は、すべてのコストが 0 以上のときに使える。

まだ確定していない頂点のうち、いまわかっている距離が最小のものは、それ以上短くならない。ほかの頂点を経由すると、必ずそれ以上の距離になるからである。そこで、距離の小さい頂点から順に確定させ、そこから出る辺で隣の距離を更新していく。

## 疑似コード
init|dist[v] ← ∞, dist[s] ← 0, Q に (0, s) を入れる
pop|Q が空でない間:
pop|    Q から距離 d が最小の (d, v) を取り出す
old|    d > dist[v] なら: 古い情報なので捨てる
edge|    v から出る各辺 v → u (コスト w) について:
relax|        dist[v] + w < dist[u] なら:
relax|            dist[u] ← dist[v] + w, Q に (dist[u], u) を入れる
end|dist が最短距離になる

## 用語
dist[v]: いままでに見つかった、s から v への経路の最小コスト。
Q (優先度付きキュー): いちばん小さいものをすぐに取り出せる入れ物。同じ頂点が何回も入ることがあり、古いものは取り出したときに捨てる。
負のコストがあるとき: 確定した距離があとから短くなることがあるので使えない。Bellman-Ford 法を使う。

## 凡例
node: まだ届いていない
node active: Q に入っている
node done: 最短距離が確定
edge use: 最短経路の辺 (いまの時点)
edge now: いま見ている辺

## 問題
- [AOJ GRL_1_A - Single Source Shortest Path](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_1_A) そのまま
- [Library Checker - Shortest Path](https://judge.yosupo.jp/problem/shortest_path) 経路の復元まで必要
- [ABC192 E - Train](https://atcoder.jp/contests/abc192/tasks/abc192_e) 待ち時間のある最短経路

## 実装
Input: parseGraph weighted, maxN 12, maxM 30, minW 0, maxW 99 (directed, the start is vertex 0). inputHelp: 1 行目に「頂点数 辺数」、続けて辺「u v コスト」を 1 行ずつ (0-indexed、有向)。出発点は頂点 0。
Presets: 基本の例 (7 11 / 0 1 4 / 0 2 1 / 2 1 2 / 1 3 5 / 2 3 8 / 2 4 10 / 3 4 2 / 3 5 6 / 4 5 1 / 4 6 5 / 5 6 2, pos 0(80,220) 1(220,90) 2(220,350) 3(370,220) 4(500,350) 5(500,90) 6(640,220)); 何度も更新される (5 7 / 0 4 20 / 0 1 1 / 1 4 15 / 1 2 1 / 2 4 10 / 2 3 1 / 3 4 1); 届かない頂点がある (6 6 / 0 1 2 / 1 2 3 / 2 0 1 / 3 4 1 / 4 5 2 / 3 1 4).
Random: n 6..8, m n+3..n+6, weighted 1..20.
Keep dist (Infinity at the start), prevEdge (index of the edge that gave dist, -1), fixed (boolean), and Q as an array of [d, v] sorted by d, then v.
Views: graph 'グラフ' (directed, edge label = w, node sub = dist or '∞'; state 'done' if fixed, else 'active' if it is in Q, else ''; plus 'cur' for v; edge state 'use' if it is prevEdge of some vertex, plus 'now' while it is looked at); table '距離' (head = vertices, rows 'dist' (number or '∞') and '前の頂点' (null if none)); list 'Q (左が最小)' with items `(d, v)`.
Steps: first at [init], `出発点 0 の距離を 0、ほかは ∞ とする。Q に (0, 0) を入れる。`; at [pop] `(d, v) を取り出す。頂点 v の最短距離は d に確定する。` (v becomes fixed); if d > dist[v] instead at [pop, old] `(d, v) を取り出す。dist[v] は dist なので、古い情報として捨てる。`; for every edge of v at [edge, relax] `辺 v → u (コスト w): dist[v] + w = x < dist[u] (old) なので、dist[u] を x に更新する。` (after the update; old may be ∞) or at [edge] `辺 v → u (コスト w): dist[v] + w = x は dist[u] = y 以上なので、更新しない。`; last at [end] `Q が空になった。最短距離は 0, 4, ∞, ... 。` (all values of dist).
Result: dist as an array, null for unreachable vertices.

## 愚直解
input: { n, edges: [{ u, v, w }] } (directed, w >= 0). Result: array of the shortest distances from vertex 0, null if unreachable. Use Bellman-Ford: repeat n times over all edges.
