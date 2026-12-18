title: Block-Cut 木 (二重頂点連結成分)
lead: 1 頂点を消しても切れないまとまり (ブロック) を DFS とスタックで取り出す。ブロックと関節点をつなぐと木になる。
source: Graph/block-cut-tree.hpp
complexity: O(N + M)

## 定義
無向グラフで、どの 1 頂点を消してもつながったままの、極大な部分グラフをブロック (二重頂点連結成分) という。橋はそれだけで 1 つのブロックになり、孤立点も 1 つのブロックとする。2 つ以上のブロックに入る頂点が関節点である。ブロックを表す頂点と、元の頂点を「含む」関係でつなぐと木 (Block-Cut 木) になる。

DFS で頂点に訪れた順の番号 ord をつけ、low[v] を「v の子孫から、後退辺を 1 本まで使って行ける頂点の ord の最小値」とする。訪れた頂点をスタックに積んでおき、子 u から戻ったときに low[u] ≥ ord[v] なら、u より上 (v は含まない) に積まれた頂点と v で 1 つのブロックになる。

## 疑似コード
init|全頂点が未訪問, スタックは空
visit|DFS(v): ord[v] ← low[v] ← 番号, v をスタックに積む
child|    未訪問の隣 u: DFS(u), low[v] ← min(low[v], low[u])
block|        low[u] ≥ ord[v] なら: u までをスタックから取り出し、v と合わせて 1 つのブロックにする
back|    訪問済みの隣 u (親への辺以外): low[v] ← min(low[v], ord[u])
tree|ブロックと、そこに入る頂点を辺でつなぐと Block-Cut 木

## 用語
ord[v]: DFS で v に訪れた順の番号。
low[v]: v の子孫から、後退辺を 1 本まで使って行ける頂点の ord の最小値。
関節点: 消すとグラフが切れる頂点。2 つ以上のブロックに入る。

## 凡例
node active: スタックに積まれている頂点
node done: ブロックが決まった頂点 (色はブロックごと)
node cur: いまの頂点
edge use: DFS 木の辺
edge now: いま見ている辺

## 問題
- [Library Checker - Biconnected Components](https://judge.yosupo.jp/problem/biconnected_components) ブロックの頂点をそのまま出力する
- [ABC318 G - Typical Path Problem](https://atcoder.jp/contests/abc318/tasks/abc318_g) Block-Cut 木の A から C への道の上のブロックのどれかが B を含むか
- [ARC062 F - Painting Graphs with AtCoDeer](https://atcoder.jp/contests/arc062/tasks/arc062_d) ブロックごとに頂点数と辺数を比べる
- [ABC334 G - Christmas Color Grid 2](https://atcoder.jp/contests/abc334/tasks/abc334_g) 頂点を消したときに増える連結成分の数

## 実装
Input: Viz.parseGraph(text, { maxN: 10, maxM: 14 }) (undirected); Viz.fail('同じ 2 頂点を結ぶ辺は 1 本にしてください') for duplicate edges. parse returns { n, edges }. inputHelp: 1 行目に「頂点数 辺数」、続けて辺「u v」を 1 行ずつ (0-indexed、無向)。
Presets: 基本の例 (7 8 / 0 1 / 1 2 / 2 0 / 1 3 / 3 4 / 4 5 / 5 3 / 4 6); 一本道 (4 3 / 0 1 / 1 2 / 2 3); 関節点がない (5 6 / 0 1 / 1 2 / 2 3 / 3 4 / 4 0 / 1 3).
Random: Viz.randomGraph({ n: 7, m: 8 }).
DFS from every unvisited vertex in order 0, 1, ...; neighbours in input order of the edges; skip only the edge by which v was entered (by edge index). After the DFS of a root, if the root is still on the stack alone (isolated vertex), pop it as its own block.
Views: graph 'グラフ' (undirected; node sub = `${ord},${low}` after the visit; 'active' while on the stack and not yet in a block, 'done' with group = (index of its last block) % 8 once it is in a block, plus 'cur' for v; edge 'use' for tree edges, 'now' for the edge looked at in this step); list 'スタック' (bottom first); list 'ブロック' (one item per block, the vertices sorted and joined with ' ', state done with group = index % 8).
Steps: first at [init] `全頂点が未訪問。`; at [visit] `頂点 ${v} を訪れる。ord = low = ${k}。スタックに積む。`; at [back] `辺 ${v} - ${u}: ${u} は訪問済み。low[${v}] = min(${old}, ${ord[u]}) = ${low}。`; after returning from a child at [child] `${u} から戻る。low[${v}] = min(${old}, ${low[u]}) = ${low[v]}。` or at [child, block] `${u} から戻る。low[${u}] = ${a} ≥ ord[${v}] = ${b} なので、${popped joined with ', '} と ${v} で 1 つのブロック。`; for an isolated vertex at [visit] `頂点 ${v} には辺がないので、それだけで 1 つのブロック。`; last at [tree] `ブロックは ${k} 個。関節点は ${list joined with ', ' or 'ない'}。`
Result: the array of the blocks, each block the sorted array of its vertices, the blocks sorted lexicographically.

## 愚直解
input: { n, edges }. For every vertex subset S of size >= 2 check whether the induced subgraph is biconnected: it is connected, and if |S| >= 3 it stays connected after removing any one vertex of S. The blocks are the inclusion-maximal such subsets, plus { v } for every vertex without edges. Result: blocks as sorted arrays, sorted lexicographically.
