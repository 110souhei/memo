title: 三角形の列挙
lead: 辺を次数の小さい方から大きい方へ向けると、どの頂点からも出る辺が O(√M) 本になり、三角形を O(M√M) で全部見つけられる。
source: Graph/enumerate-triangles.hpp
complexity: O(M √M)

## 定義
無向グラフで、3 頂点が互いに辺でつながっている組を三角形という。全部の三角形を列挙したい。

各辺を、(次数, 番号) が小さい方の端から大きい方の端へ向ける。すると閉路のない有向グラフになり、どの三角形もちょうど 1 通りの向き v → u → w (かつ v → w) で現れる。各頂点 v について、v から出る辺の先に印をつけ、その先 u から出る辺の先 w に印があれば三角形 (v, u, w) である。次数の大きい頂点からは辺が出にくいので、出る辺は O(√M) 本しかない。

## 疑似コード
orient|各辺を、(次数, 番号) が小さい方から大きい方へ向ける
loop|各頂点 v について:
mark|    v から出る辺の先 u に印をつける
scan|    各 u から出る辺の先 w に印があれば: 三角形 (v, u, w)
unmark|    印を消す
end|見つけた三角形の個数

## 用語
次数: 頂点につながっている辺の本数。

## 凡例
node active: 印のついた頂点
node cur: いまの v と u
edge use: v から出る辺
edge now: いま調べている u から出る辺
edge done: 見つけた三角形の辺

## 問題
- [Library Checker - Enumerate Triangles](https://judge.yosupo.jp/problem/enumerate_triangles) 三角形ごとの値の積の和
- [ABC262 B - Triangle (Easier)](https://atcoder.jp/contests/abc262/tasks/abc262_b) 三角形の個数

## 実装
Input: Viz.parseGraph(text, { maxN: 10, maxM: 20 }) (undirected); Viz.fail('同じ 2 頂点を結ぶ辺は 1 本にしてください') for duplicate edges. parse returns { n, edges }. inputHelp: 1 行目に「頂点数 辺数」、続けて辺「u v」を 1 行ずつ (0-indexed、無向)。
Presets: 基本の例 (6 9 / 0 1 / 0 2 / 1 2 / 1 3 / 2 3 / 3 4 / 2 4 / 4 5 / 0 5); 完全グラフ (4 6 / 0 1 / 0 2 / 0 3 / 1 2 / 1 3 / 2 3); 三角形がない (6 6 / 0 1 / 1 2 / 2 3 / 3 4 / 4 5 / 5 0).
Random: Viz.randomGraph({ n: 7, m: 11 }).
Views: graph 'グラフ (向きは次数の小さい方から)' (directed: every edge drawn in its oriented direction from the first step; node sub = degree; 'active' for the marked vertices, plus 'cur' for v and u; edge 'use' for the edges out of v, 'now' for the edges out of u in this step, 'done' (group = index of the triangle % 8) for the edges of the triangles found in this step); list '三角形' (each found triangle as `${v}-${u}-${w}` with the vertices in the order found).
Steps: first at [orient] `各辺を、次数が小さい方から大きい方へ向ける (同じなら番号の小さい方から)。`; per v with outgoing edges at [loop, mark] `頂点 ${v}: 出る辺の先 ${list joined with ', '} に印をつける。` (v without outgoing edges: no step); per pair (v, u) at [scan] `${v} → ${u}: ${u} から出る辺の先で印があるのは ${list or 'ない'}。` followed, if any, by `三角形 ${triangles joined with '、'} が見つかった。`; after the last u of v at [unmark] `頂点 ${v} の印を消す。`; last at [end] `三角形は ${count} 個。`
Out-neighbours in increasing order of the vertex number.
Result: the number of triangles.

## 愚直解
input: { n, edges }. Adjacency matrix; count the triples i < j < k with all three edges. Result: the count.
