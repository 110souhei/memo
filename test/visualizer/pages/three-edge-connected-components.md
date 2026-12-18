title: 三重辺連結成分分解
lead: 辺をどの 2 本消しても行き来できる頂点どうしをまとめる。後退辺の印を木の辺に付けると、一緒に消すと切れる辺の組がわかる。
source: Graph/three-edge-connected-components.hpp
complexity: O(N + M)

## 定義
無向グラフで、辺をどの 2 本以下取り除いても u と v が行き来できるとき、u と v は三重辺連結であるという。これは「u と v を結ぶ、辺を共有しない道が 3 本以上ある」ことと同じ。三重辺連結な頂点どうしをまとめたものを、三重辺連結成分という。

DFS 木を作り、木にない辺 (後退辺) に 1 つずつ違う印を付ける。木の辺には、その辺をまたぐ後退辺 (両端を木の道で結ぶと、その辺を通るもの) の印を全部付ける。印がない木の辺は橋で、1 本消すだけで切れる。印の集合が同じ 2 本の辺は、一緒に消すとグラフが切れる。逆に、一緒に消すと切れる 2 本 (どちらも橋でないもの) は、印の集合が同じになる。

そこで、橋は 1 本ずつ、印が同じ辺は組ごとにまとめて消してみて、離れる頂点どうしを別の成分に分けていけばよい。

ライブラリは、同じ分け方を、DFS 1 回の中で塊を吸収しながら O(N + M) で求める (Tsin の方法)。このページでは、考え方が見えやすい印の方法を使う。

## 疑似コード
dfs|DFS 木を作り、木にない辺 (後退辺) に印 a, b, c, ... を付ける
cover|後退辺 u-v ごとに: 木の u-v の道にある辺全部に、その印を付ける
bridge|印がない木の辺は橋: 消して、離れる頂点を別の成分にする
pair|印の集合が同じ辺の組 (2 本以上) ごとに: 全部消して、離れる頂点を別の成分にする
end|最後まで同じ成分に残った頂点どうしが、三重辺連結

## 用語
後退辺: DFS 木にない辺。無向グラフでは、必ず先祖と子孫を結ぶ。
橋: 消すとグラフが切れる辺。

## 凡例
edge use: DFS 木の辺
edge alt: 後退辺
edge now: いま印を付けた辺 / いま消した辺
node done: 成分 (色は成分ごと)
cell active: いま変わった値

## 問題
- [Library Checker - Three-Edge-Connected Components](https://judge.yosupo.jp/problem/three_edge_connected_components) そのまま解ける

## 実装
Input: Viz.parseGraph(text, { maxN: 9, maxM: 16 }) (undirected, parallel edges allowed, no self-loops). parse returns { n, edges }. inputHelp: 1 行目に「頂点数 辺数」、続けて無向辺「u v」を 1 行ずつ (0-indexed、9 頂点、16 辺まで、多重辺も可)。
Presets: 基本の例 (8 13 / 0 1 / 0 2 / 0 3 / 1 2 / 1 3 / 2 3 / 3 4 / 2 5 / 4 5 / 4 6 / 5 6 / 4 7 / 5 7, pos [[60,250],[200,80],[200,350],[330,250],[470,130],[470,320],[640,375],[640,60]]); 閉路 (5 5 / 0 1 / 1 2 / 2 3 / 3 4 / 4 0); 橋がある (6 8 / 0 1 / 0 1 / 0 1 / 1 2 / 2 3 / 3 4 / 4 2 / 4 5, pos [[80,220],[220,220],[360,220],[500,90],[500,330],[640,330]]).
Random: Viz.randomGraph({ n: 7, m: 12, connected: true, simple: true }).
DFS from every unvisited vertex in ascending order, neighbors in the order of the edge indices; the edge used to enter a vertex is skipped by its index (parallel edges are back edges). Back edges get the letters a, b, c, ... in the order in which the DFS finds them (each edge once). cover: the letter is added to every tree edge on the tree path between the two ends of the back edge (climb from the descendant to the ancestor). The label of a back edge = its own letter.
Classes: all edges with the same non-empty label; a class matters if it has at least 2 edges. For a bridge or a class: remove its edges from the whole graph, compute the connected components, and split comp: two vertices stay together only if they were together before and are still connected. Afterwards comp[v] = the smallest vertex that is together with v.
comp at the start: the smallest vertex of the connected component of v in the whole graph.
Views: graph 'グラフ' (undirected; edges: label = the label letters joined without separator (null while empty), tree edges 'use', back edges 'alt' from the dfs step on; in a cover step the back edge and the tree edges of its path also 'now'; in a bridge or pair step the removed edges also 'now'; nodes: state '' before the first bridge, pair or end step, from then on 'done' with group = the rank of comp[v] among the sorted distinct comp values); table '成分の代表' (head 0..n-1, row 代表 = comp[v]; cells changed in this step 'active'); list '一緒に消した辺' (vertical; from the first bridge or pair step on: every bridge and class handled so far as `${letters}: ${edges as `${u}-${v}` joined with ', '}`, for a bridge `橋: ${u}-${v}`; the current one 'active').
Steps: at [dfs] `DFS 木を作る。木にない辺 ${k} 本に、違う印を付ける。` (k = 0: `DFS 木を作る。木にない辺はない。`); per back edge in letter order at [cover] `印 ${letter} (辺 ${u}-${v}): 木の道にある ${c} 本の辺に付ける。`; per bridge in the order of the edge index at [bridge] `辺 ${u}-${v} には印がないので橋。消して、離れる頂点を分ける。`; per class, ordered by its smallest edge index, at [pair] `印が ${letters} の辺は ${edges joined with ', '}。全部消して、離れる頂点を分ける。`; last at [end] `三重辺連結成分は ${count} 個: ${components as `{${vertices joined with ', '}}` joined with ' '}。`
Result: the array comp (the smallest vertex of the component for every vertex).

## 愚直解
input: { n, edges: [{ u, v }] } (undirected multigraph). Two vertices are equivalent if they are connected after the removal of every set of at most 2 edges (the empty set, every single edge, every pair). Keep an n × n boolean matrix same = true; for every such set compute the connected components without these edges and set same[u][v] = false where the components differ. Result: for every v the smallest u with same[u][v] (u = v counts).
