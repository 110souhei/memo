title: Auxiliary Tree (補助木)
lead: 木の頂点をいくつか選んだとき、それらと LCA だけを残した小さな木を、行きがけ順に並べて作る。
source: Graph/auxiliary-tree.hpp
complexity: O(K log K) (K は選んだ頂点の数、LCA は前計算済み)

## 定義
根付き木と、頂点の部分集合 S がある。S の頂点と、S の 2 頂点の LCA をすべて残し、残した頂点どうしを「いちばん近い残した祖先」とつないだ木を Auxiliary Tree (補助木、虚树) という。頂点は 2|S| - 1 個以下で、元の木の形 (どこで枝分かれするか) が保たれる。S ごとに木 DP をしたいとき、元の木全体を見ずに済む。

S を行きがけ順 (DFS で入った順の番号 in) に並べると、2 頂点の LCA はすべて「となり合う 2 頂点の LCA」のどれかになる。そこで、となり合う組の LCA を加えて並べ直し、重複を除く。並べた順の各頂点 v について、1 つ前の頂点との LCA が v の親になる。

## 疑似コード
sort|選んだ頂点を行きがけ順 (in の小さい順) に並べる
lca|となり合う 2 頂点の LCA を加える
uniq|もう一度行きがけ順に並べ、重複を除く
link|2 番目からの各頂点 v: 親 ← LCA(1 つ前の頂点, v)
end|残した頂点と、親への辺が Auxiliary Tree

## 用語
in[v]: DFS (根から、子は番号の小さい順) で v に入った順の番号。
LCA(u, v): u と v の共通の祖先のうち、いちばん深いもの。

## 凡例
node active: 選んだ頂点
node done: 残す頂点
node cur: いま見ている頂点

## 問題
- [ABC340 G - Leaf Color](https://atcoder.jp/contests/abc340/tasks/abc340_g) 色ごとに Auxiliary Tree を作って木 DP
- [典型 90 問 035 - Preserve Connectivity (★7)](https://atcoder.jp/contests/typical90/tasks/typical90_ai) Auxiliary Tree の辺の長さの和
- [ABC359 G - Sum of Tree Distance](https://atcoder.jp/contests/abc359/tasks/abc359_g) 色ごとに Auxiliary Tree を作り、辺ごとに両側の個数を数える

## 実装
Input text: line 1 = the parents of the vertices 1, 2, ..., (n = count + 1, 2 <= n <= 14, parent of i must be < i, else Viz.fail('頂点 i の親は i より小さい番号にしてください')); line 2 = the chosen vertices (1..n distinct integers in 0..n-1, else Viz.fail(`選ぶ頂点は 0 以上 ${n - 1} 以下の、違う番号にしてください`)). Write the parser yourself (two non-blank lines, else Viz.fail('1 行目に親、2 行目に選ぶ頂点を書いてください')). parse returns { parent: [-1, ...], chosen }. inputHelp: 1 行目に頂点 1, 2, 3, ... の親を順に書く (根は 0、親は自分より小さい番号、14 頂点まで)。2 行目に選ぶ頂点を書く。
Presets: 基本の例 (0 0 1 1 2 2 3 4 4 6 6 / 7 9 10 5); 一本道に近い (0 1 2 3 3 5 / 4 6); 葉を全部 (0 0 1 1 2 2 / 3 4 5 6).
Random: 11 parents, parent of i random in max(0, i - 4)..i - 1, 4 distinct chosen vertices.
in[]: DFS from 0, children in increasing order. LCA by walking up with depths.
Views: tree '元の木 (下の数字は in)' (node v: parent, label v, sub = in[v]; 'done' if v is in the current kept list, 'active' if v is chosen (both may hold: write 'active done'), plus 'cur' for the vertices of this step); list '並べた順' (the current sequence of vertices); list 'Auxiliary Tree の辺' (items `${p}-${v}`, in the order made).
Steps: first at [sort] `選んだ頂点を in の小さい順に並べる: ${list joined with ', '}。`; per adjacent pair at [lca] `LCA(${a}, ${b}) = ${l} を加える。`; at [uniq] `並べ直して重複を除く: ${list joined with ', '}。`; per vertex from the second at [link] `LCA(${prev}, ${v}) = ${p} なので、${v} の親は ${p}。`; last at [end] `頂点 ${k} 個の Auxiliary Tree ができた。`
Result: the array of the edges [p, v] sorted by v.

## 愚直解
input: { parent, chosen }. kept = chosen plus LCA(a, b) for all pairs a, b of chosen (LCA by comparing ancestor lists). The root of the result is the kept vertex of minimum depth; for every other kept vertex v its parent is the nearest proper ancestor of v that is kept. Result: the pairs [p, v] sorted by v.
