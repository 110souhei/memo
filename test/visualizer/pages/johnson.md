title: Johnson 法 (負の辺がある全点対最短路)
lead: Bellman–Ford 法で頂点ごとのポテンシャル h を求め、辺の重みを w + h(u) − h(v) ≥ 0 に付け替える。あとは各頂点から Dijkstra 法を回す。
source: Graph/johnson.hpp
complexity: O(NM log N)

## 定義
有向グラフの辺に負の重みがあっても、負の閉路がなければ、全頂点対の最短距離が定まる。Dijkstra 法は負の辺に使えないので、重みを付け替える。

新しい頂点 q から全頂点へ重み 0 の辺を張り、q からの最短距離を h(v) とする (Bellman–Ford 法。負の閉路があればここで見つかる)。最短距離の性質 h(v) ≤ h(u) + w(u, v) から、w'(u, v) = w(u, v) + h(u) − h(v) は 0 以上になる。どの道でも w' の和は w の和に h(始点) − h(終点) を足しただけなので、w' での最短路は w での最短路と同じ。各頂点から w' で Dijkstra 法を回し、d(s, t) = d'(s, t) − h(s) + h(t) で戻す。

## 疑似コード
super|全頂点に h = 0 を置く (新しい頂点 q から重み 0 の辺を張ったのと同じ)
bf|Bellman–Ford 法: 辺 u → v で h(v) > h(u) + w なら h(v) を更新する。変わらなくなるまでくり返す
neg|N 回目でも変わるなら、負の閉路がある
reweight|辺の重みを w' = w + h(u) − h(v) (≥ 0) に付け替える
dijkstra|各頂点 s から w' で Dijkstra 法を回し、d(s, t) = d'(s, t) − h(s) + h(t) とする
end|全点対の最短距離が求まった

## 用語
ポテンシャル: 各頂点に置く値 h。辺の重みを w + h(u) − h(v) に付け替えても、最短路は変わらない。

## 凡例
node cur: Dijkstra 法の始点
node done: その始点から行ける頂点
edge use: その始点からの最短路の木
cell active: いま求めた行

## 問題
- [AOJ GRL_1_C - All Pairs Shortest Path](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_1_C) 負の辺がある全点対最短路と、負の閉路の判定

## 実装
Input: Viz.parseGraph(text, { maxN: 7, maxM: 14, weighted: true, minW: -9, maxW: 9 }) (directed). parse returns { n, edges }. inputHelp: 1 行目に「頂点数 辺数」、続けて有向辺「u v 重み」を 1 行ずつ (0-indexed、重みは -9〜9)。
Presets: 基本の例 (5 7 / 0 1 4 / 0 2 2 / 1 3 -3 / 2 1 1 / 2 4 6 / 3 4 2 / 4 0 3); 負の辺が多い (4 5 / 0 1 -2 / 1 2 -1 / 0 2 2 / 2 3 -4 / 3 1 6); 負の閉路 (3 3 / 0 1 1 / 1 2 -3 / 2 0 1).
Random: Viz.randomGraph({ n: 5, m: 7, weighted: true, minW: -2, maxW: 9 }) (directed).
Bellman–Ford: rounds 1, 2, ...; in each round go through the edges in input order and set h(v) = h(u) + w when smaller (h starts at 0 for every vertex); stop after a round that changes nothing; if round n still changes something, there is a negative cycle. Dijkstra with the reweighted edges from s = 0, 1, ..., n - 1; record the parent edge of each reached vertex.
Views: graph 'グラフ' (directed; edge label = `${w}` before the reweight step, `${w} → ${w2}` from it on; node sub = `h=${h}`; in a dijkstra step: s 'cur', the other vertices reached from s 'done', the edges of its shortest path tree 'use'); table '最短距離 d(行 → 列)' (head = 0..n-1, one row per s named `${s}` with the distances, null until computed, '∞' if unreachable; the row of the current dijkstra step 'active').
Steps: first at [super] `すべての頂点に h = 0 を置く。`; per Bellman–Ford round that changes something at [bf] `${k} 回目: ${changes like 'h(3) = -1' joined with ', '} に更新する。`; with a negative cycle at [neg] `${n} 回目でも更新が起きるので、負の閉路がある。最短距離は決まらない。` and stop (this is the last step); otherwise at [reweight] `更新が止まった。辺の重みを w + h(u) − h(v) に付け替える。どれも 0 以上になる。`; per s at [dijkstra] `頂点 ${s} から Dijkstra 法。付け替えた重みでの距離を、d = d' − h(${s}) + h(t) で元に戻す。`; last at [end] `全点対の最短距離が求まった。`
Result: the n × n matrix of distances (null for unreachable pairs, 0 on the diagonal), or the string 'negative cycle'.

## 愚直解
input: { n, edges } (directed, weighted). Floyd–Warshall: d[i][i] = 0, d[u][v] = the smallest weight among the parallel edges; if some d[i][i] < 0 at the end, return 'negative cycle'. Otherwise return the matrix with null for unreachable pairs.
