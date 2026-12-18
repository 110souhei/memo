title: 全域最小カット (Stoer-Wagner 法)
lead: グラフを 2 つに切り離すのに必要な、辺の重みの合計の最小値を、つながりの強い順に頂点を加えて求める。
source: Graph/global-min-cut.hpp
complexity: O(N^3)

## 定義
重みつきの無向グラフで、頂点を空でない 2 つの組に分けたとき、組の間にある辺の重みの合計をカットの重みという。すべての分け方の中での最小値が全域最小カットである。始点と終点を決めないところが、最大流で求める最小カットと違う。

1 つの頂点から始めて、いまの集合といちばん強くつながっている頂点を順に加えていく。最後に加えた頂点を t、その 1 つ前を s とすると、「t だけを切り離すカット」は、s と t を分けるカットの中で最小になる。s と t を分けないカットについては、s と t を 1 つの頂点にまとめて、同じことをくり返せばよい。

## 疑似コード
init|答え ← ∞
phase|頂点が 2 個以上ある間:
start|    A ← {最初の頂点}, w[v] ← A と v の間の重み
add|    w がいちばん大きい頂点を A に加え、w を更新する (全部入るまで)
cut|    最後に加えた頂点 t の w がこの回のカット。答え ← min(答え, w[t])
merge|    最後の 2 つ s, t を 1 つにまとめる
end|答えが全域最小カット

## 用語
w[v]: 頂点 v と、いまの集合 A との間の辺の重みの合計。
まとめる: t の辺を全部 s につなぎ直す。s と t の間の辺は消える。

## 凡例
node active: 集合 A の中
node cur: いま加えた頂点
node off: ほかの頂点にまとめられた
node done: 最小カットの片側
edge skip: まとめた頂点の間の辺
edge done: 最小カットの辺

## 問題
- [Library Checker - Global Minimum Cut of Dynamic Star Augmented Graph](https://judge.yosupo.jp/problem/global_minimum_cut_of_dynamic_star_augmented_graph) 発展問題

## 実装
Input: parseGraph weighted, maxN 8, maxM 20, minW 1, maxW 20 (undirected); Viz.fail('頂点は 2 個以上にしてください') if n < 2. inputHelp: 1 行目に「頂点数 辺数」、続けて辺「u v 重み」を 1 行ずつ (0-indexed、無向、8 頂点まで)。
Presets: 基本の例 (6 8 / 0 1 3 / 0 2 4 / 1 2 5 / 2 3 2 / 1 4 1 / 3 4 6 / 3 5 4 / 4 5 3, pos 0(90,220) 1(230,90) 2(230,350) 3(490,350) 4(490,90) 5(630,220)); つながっていない (5 4 / 0 1 3 / 1 2 2 / 0 2 1 / 3 4 5); 端の頂点を切る (5 6 / 0 1 5 / 1 2 5 / 2 3 5 / 3 0 5 / 0 2 4 / 3 4 2).
Random: n 5..6, m n+1..n+2, weights 1..9, connected, simple.
Keep a weight matrix W between the remaining representatives, group[r] = list of the original vertices merged into representative r, removed[]. The first vertex of every phase is 0 (s always absorbs t, and if t is 0 swap the roles so that 0 stays). On ties add the smallest vertex.
Views: graph 'グラフ' (undirected, edge label = w; a vertex is 'active' if its representative is in A, 'off' if it was merged into another vertex and its representative is not in A, plus 'cur' for the representative just added; node sub = its representative when it was merged, as `→${r}`; edges inside one group 'skip'; in the last step the vertices of the best side are 'done' (group 0), the other vertices '', and the edges between the sides 'done'); table 'w (A とのつながり)' (head = vertices, row w; null for merged vertices and for vertices in A); list '答え' (one item, number or '∞').
Steps: first at [init] `答えを ∞ とする。`; per phase at [phase, start] `残りは ${count} 個。頂点 0 から始める。`; per added vertex at [add] `w が最大の頂点 ${v} (w = ${x}) を加える。`; at [cut] `最後に加えた ${t} だけを切り離すカットの重みは ${x}。答えは ${best}。`; at [merge] `${s} と ${t} を 1 つにまとめる。`; last at [end] `全域最小カットは ${best}。片側は ${vertices joined with ', '}。`
Result: best.

## 愚直解
input: { n, edges: [{ u, v, w }] } (undirected, n >= 2). Result: the minimum over all splits of the vertices into two non-empty sets of the sum of w over the edges between them (enumerate bitmasks).
