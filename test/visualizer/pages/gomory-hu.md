title: Gomory–Hu 木 (Gusfield の方法)
lead: 最大流を N − 1 回流して木を作る。どの 2 頂点の最小カットも、木の道にある辺の重みの最小値になる。
source: Graph/gomory-hu.hpp
complexity: O(N × 最大流)

## 定義
重みつき無向グラフの、すべての 2 頂点 u, v の最小カット (u と v を分けるのに切る辺の重みの和の最小値 = u から v への最大流) を、N − 1 本の辺の木 1 つで表せる。木の u-v の道にある辺の重みの最小値が、元のグラフの u-v 最小カットになる。

Gusfield の方法では、最初に全頂点の親を 0 にする。s = 1, 2, ..., N − 1 の順に、s と親 t = par[s] の最小カットを最大流で求め、木の辺 (s, t) の重みにする。s より後の頂点 v で、親が t で、カットの s の側にあるものは、親を s に付け替える。グラフを縮めずに済むので、実装が簡単になる。

## 疑似コード
init|全頂点の親を 0 にする
flow|s = 1..N−1: s と t = par[s] の最小カット (最大流) を求め、木の辺 (s, t) の重みにする
side|  カットで s の側にある頂点の集合 X を求める (残余グラフで s から行ける頂点)
move|  v > s で par[v] = t かつ v ∈ X なら、par[v] = s にする
end|できた木の道の最小値が、各 2 頂点の最小カット

## 用語
最小カット: 頂点を 2 つに分けて u と v を別々にするとき、間にある辺の重みの和の最小値。最大流の値に等しい。

## 凡例
node active: カットで s の側にある頂点
node cur: s
node range: t
edge now: カットで切られる辺
node done: 木の辺が決まった頂点
edge done: 決まった木の辺

## 問題
- [AWTF 2026 A - Min Cut of Graph of Min Weight](https://atcoder.jp/contests/awtf2026algo/tasks/awtf2026algo_a) 木の道の最小値を容量にした完全グラフで、全頂点対の最小カットの和を求める
- [AOJ GRL_6_A - Maximum Flow](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_6_A) 1 組の最大流 (このページで N − 1 回求めるもの)

## 実装
Input: Viz.parseGraph(text, { maxN: 7, maxM: 12, weighted: true, minW: 1, maxW: 9 }) (undirected). parse returns { n, edges }. inputHelp: 1 行目に「頂点数 辺数」、続けて無向辺「u v 重み」を 1 行ずつ (0-indexed、重みは 1〜9)。
Presets: 基本の例 (6 8 / 0 1 3 / 0 2 2 / 1 2 1 / 1 3 4 / 2 4 3 / 3 4 1 / 3 5 2 / 4 5 5); 一本道 (4 3 / 0 1 5 / 1 2 2 / 2 3 7); 2 つに分かれている (4 2 / 0 1 3 / 2 3 4).
Random: Viz.randomGraph({ n: 6, m: 8, weighted: true, minW: 1, maxW: 9, connected: true }) (undirected).
Max flow: Edmonds–Karp (BFS augmenting paths) where every undirected edge is a pair of arcs with capacity w in both directions; X = the vertices reachable from s in the residual graph after the flow.
Views: graph 'グラフ' (undirected, edge label = w; in a flow step: the vertices of X 'active', s 'active cur', t 'range', the edges between X and the rest 'now'); tree 'Gomory–Hu 木' (one node per vertex with label = the vertex; parent = par[v] (the root 0 has -1); edgeLabel = the weight of the tree edge (v, par[v]) once computed, null before; nodes whose tree edge is decided 'done'); table '最小カット' (head 0..n-1, one row per vertex named `${u}`; filled only in the last step with the min cut of every pair computed from the tree (null before), the diagonal null).
Steps: first at [init] `全頂点の親を 0 にする。`; per s at [flow, side] `頂点 ${s} と ${t} の最小カットは ${f}。${s} の側は ${X sorted, joined with ', '}。木の辺 (${s}, ${t}) の重みを ${f} にする。`; if some vertices move, then at [move] `${moved joined with ', '} は ${s} の側にあるので、親を ${t} から ${s} に付け替える。`; last at [end] `木ができた。2 頂点の最小カットは、木の道にある辺の重みの最小値。`
Result: the n × n matrix of the min cut values of all pairs, computed from the tree (diagonal 0).

## 愚直解
input: { n, edges } (undirected). For every pair u < v, enumerate every vertex subset S with u in S and v not in S; the cut weight is the sum of w over the edges with exactly one end in S; take the minimum. Result: the symmetric n × n matrix with 0 on the diagonal.
