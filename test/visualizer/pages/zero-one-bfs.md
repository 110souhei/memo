title: 0-1 BFS
lead: 辺のコストが 0 か 1 だけのグラフの最短距離を、両端キューを使って、優先度付きキューなしで求める。
source: Graph/zero-one-bfs.hpp
complexity: O(N + M)

## 定義
すべての辺のコストが 0 か 1 のグラフで、出発点から各頂点への最短距離を求める。迷路で「壁を壊す回数」を最小にする問題などがこの形になる。

両端キュー (前にも後ろにも入れられるキュー) に、距離の小さい順に頂点を並べておく。先頭の頂点 (距離 d) から、コスト 0 の辺で行ける頂点は距離が d のままなので前に、コスト 1 の辺で行ける頂点は距離が d + 1 なので後ろに入れる。こうすると、キューの中の距離はいつも d か d + 1 だけで、小さい順に並んだままになる。

## 疑似コード
init|dist[v] ← ∞, dist[s] ← 0, D に s を入れる
pop|D が空でない間: D の先頭から v を取り出す
old|    v がすでに確定していれば: 捨てる
edge|    v から出る各辺 v → u (コスト w) について:
front|        dist[v] + w < dist[u] で w = 0 なら: 更新し、u を D の前に入れる
back|        dist[v] + w < dist[u] で w = 1 なら: 更新し、u を D の後ろに入れる
end|dist が最短距離になる

## 用語
両端キュー (deque): 前と後ろの両方で、出し入れが O(1) でできる入れ物。
Dijkstra 法との関係: 優先度付きキューの代わりに両端キューを使った Dijkstra 法とみなせる。log N がつかない。

## 凡例
node: まだ届いていない
node active: D に入っている
node done: 最短距離が確定
edge use: 最短経路の辺 (いまの時点)
edge now: いま見ている辺

## 問題
- [ABC176 D - Wizard in Maze](https://atcoder.jp/contests/abc176/tasks/abc176_d) 歩くのがコスト 0、ワープがコスト 1
- [ABC213 E - Stronger Takahashi](https://atcoder.jp/contests/abc213/tasks/abc213_e) 壁を壊す回数を最小にする

## 実装
Input: parseGraph weighted, maxN 12, maxM 30, minW 0, maxW 1 (directed, start 0). inputHelp: 1 行目に「頂点数 辺数」、続けて辺「u v コスト」を 1 行ずつ (0-indexed、有向、コストは 0 か 1)。出発点は頂点 0。
Presets: 基本の例 (7 11 / 0 1 1 / 0 2 0 / 2 1 0 / 1 3 1 / 2 4 1 / 3 5 0 / 4 3 0 / 4 6 1 / 5 6 0 / 3 4 0 / 2 3 1, pos 0(80,220) 1(220,90) 2(220,350) 3(370,150) 4(450,350) 5(530,90) 6(640,220)); 全部コスト 1 (6 7 / 0 1 1 / 0 2 1 / 1 3 1 / 2 3 1 / 3 4 1 / 2 4 1 / 4 5 1); 届かない頂点がある (6 6 / 0 1 1 / 1 2 0 / 2 0 0 / 3 4 1 / 4 5 0 / 0 2 1).
Random: n 7..8, m n+3..n+5, weights 0..1.
Keep dist, prevEdge (edge index or -1), fixed, and D as an array of vertices (index 0 is the front).
Views: graph 'グラフ' (directed, edge label = w, node sub = dist or '∞'; 'done' if fixed, else 'active' if in D, else ''; plus 'cur' for v; edge 'use' if it is prevEdge of its end, plus 'now' while looked at); table '距離' (head = vertices, row dist, number or '∞'); list 'D (左が前)' with items `${v}`.
Steps: first at [init] `出発点 0 の距離を 0、ほかは ∞ とする。D に 0 を入れる。`; at [pop] `D の先頭から ${v} を取り出す。最短距離は ${dist[v]} に確定する。` (v becomes fixed) or at [pop, old] `D の先頭から ${v} を取り出す。もう確定しているので捨てる。`; per edge of v after the update at [edge, front] `辺 ${v} → ${u} (コスト 0): dist[${u}] を ${old} から ${dist[u]} に更新し、D の前に入れる。` or at [edge, back] `辺 ${v} → ${u} (コスト 1): dist[${u}] を ${old} から ${dist[u]} に更新し、D の後ろに入れる。` (${old} is the previous number or ∞) or at [edge] `辺 ${v} → ${u} (コスト ${w}): dist[${u}] = ${dist[u]} より短くならない。`; last at [end] `D が空になった。最短距離は ${list} 。` where list = all dist joined with ', ' (no space before 。).
Result: dist as an array, null for unreachable vertices.

## 愚直解
input: { n, edges: [{ u, v, w }] } (directed, w is 0 or 1). Result: array of the shortest distances from vertex 0, null if unreachable. Use Bellman-Ford: repeat n times over all edges.
