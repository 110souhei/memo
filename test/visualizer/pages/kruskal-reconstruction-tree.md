title: Kruskal 再構築木
lead: Kruskal 法で成分をまとめるたびに親の頂点を作ると、「2 頂点を結ぶ道の最大の辺の最小値」が LCA で求まる木になる。
source: Graph/kruskal-reconstruction-tree.hpp
category: Tree
complexity: O(M log M)

## 定義
重みつきの無向グラフの辺を、重みの小さい順に見る。辺の両端が別の成分なら、新しい頂点を作り、2 つの成分の根をその子にする。新しい頂点には辺の重みを書く。こうしてできる二分木を Kruskal 再構築木という。葉がグラフの頂点、葉でない頂点が最小全域木の辺になる。

2 頂点 u, v がはじめて同じ成分になるのは、木の上での LCA を作ったときである。だから、LCA に書かれた重みは、「u から v への道で通る辺の重みの最大値」をできるだけ小さくしたときの値になる。また、重み x 以下の辺だけで u から行ける頂点は、木のある頂点の部分木の葉全体になる。

## 疑似コード
init|グラフの各頂点を、1 頂点だけの木にする
sort|辺を重みの小さい順に見る: 辺 (u, v, w) について
same|    u と v が同じ木にあれば: 使わない
join|    別の木なら: 重み w の頂点を作り、2 つの木の根をその子にする
end|できた木の LCA(u, v) の重みが、最大の辺の最小値

## 用語
最小全域木: 全部の頂点をつなぐ木のうち、重みの和が最小のもの。
ボトルネック: 道で通る辺の重みの最大値。

## 凡例
node: グラフの頂点 (葉)
node active: 辺を表す頂点
node cur: いま作った頂点
edge now: いま見ている辺
edge use: 使った辺
edge skip: 使わなかった辺

## 問題
- [AGC002 D - Stamp Rally](https://atcoder.jp/contests/agc002/tasks/agc002_d) 2 点から合わせて Z 個の頂点へ行けるまで
- [ABC394 G - Dense Buildings](https://atcoder.jp/contests/abc394/tasks/abc394_g) 道の途中の高さの最小値を最大にする

## 実装
Input: parseGraph weighted, maxN 9, maxM 18, minW 1, maxW 50 (undirected). inputHelp: 1 行目に「頂点数 辺数」、続けて辺「u v 重み」を 1 行ずつ (0-indexed、無向、9 頂点まで)。
Presets: 基本の例 (7 9 / 0 1 4 / 1 2 8 / 0 2 6 / 2 3 10 / 3 4 3 / 4 5 5 / 3 5 7 / 5 6 2 / 2 4 12); つながっていない (6 5 / 0 1 3 / 1 2 1 / 0 2 5 / 3 4 2 / 4 5 4); 一本道 (5 4 / 0 1 4 / 1 2 3 / 2 3 2 / 3 4 1).
Random: n 6..7, m n+1..n+3, weights 1..20, connected, simple.
Sort by weight, then by edge index. New vertices get the indices n, n+1, ...; the children are the root of u's tree and the root of v's tree.
Views: tree '再構築木' (first n nodes: leaves with label = vertex, state ''; then the new nodes with label = weight, state 'active', plus 'cur' for the node just made); graph 'グラフ' (undirected, edge label = w; edge 'use' / 'skip' when decided, plus 'now' for the edge looked at); list '残りの辺 (小さい順)' (weights of the edges not looked at yet).
Steps: first at [init] `各頂点が、1 頂点だけの木。`; per edge at [sort, join] `辺 ${u} - ${v} (重み ${w}): 別の木なので、重み ${w} の頂点を作って 2 つの根をつなぐ。` or at [sort, same] `辺 ${u} - ${v} (重み ${w}): すでに同じ木にあるので使わない。`; last at [end] `再構築木ができた。` followed, if 0 and n - 1 are connected and n > 1, by ` 0 から ${n - 1} への道は、最大の辺が ${x} になるように選べる。`
Result: the matrix b (n x n): b[i][j] = weight of the LCA of the leaves i and j, 0 if i = j, null if they are in different trees.

## 愚直解
input: { n, edges: [{ u, v, w }] } (undirected). Result: the n x n matrix of the smallest possible value of the largest edge weight on a path from i to j; 0 on the diagonal, null if not connected. Use Floyd-Warshall with min and max.
