title: 支配木 (Lengauer–Tarjan 法)
lead: DFS の番号を使って「準支配点」を番号の大きい頂点から求め、そこから直接支配点 (支配木の親) を決める。
source: Graph/dominator-tree.hpp
complexity: O(M log N)

## 定義
有向グラフと始点 r があるとき、r から v へのどの道も通る頂点を v の支配点という。v 以外の支配点のうち、v に一番近いもの (直接支配点 idom(v)) を親にすると、r を根とする木 (支配木) になる。

DFS で行きがけ順の番号をつけ、番号で頂点を比べる。w の準支配点 sdom(w) は、「途中の頂点がすべて w より大きい道で w に来られる頂点」のうち一番小さいもの。w に入る辺 v → w について、v < w なら v が候補、v > w なら v の DFS 木での祖先 u (u > w) の sdom(u) が候補になる。sdom を番号の大きい順に求めたあと、木の道 sdom(w) → w の上 (sdom(w) を除く) で sdom が最小の頂点 u をとると、sdom(u) = sdom(w) なら idom(w) = sdom(w)、そうでなければ idom(w) = idom(u) になる。ライブラリは祖先の最小値を経路圧縮つきの森で求めて O(M log N) にする。

## 疑似コード
dfs|始点から DFS し、行きがけ順の番号と DFS 木の親を決める
semi|番号の大きい頂点 w から順に: 入る辺 v → w ごとに候補を出し、最小を sdom(w) にする
idom|番号の小さい頂点 w から順に: 木の道 sdom(w) → w (sdom(w) を除く) で sdom が最小の u をとる
same|  sdom(u) = sdom(w) なら idom(w) = sdom(w)
other|  そうでなければ idom(w) = idom(u)
end|idom を親にすると支配木

## 用語
準支配点 sdom(w): w より大きい頂点だけを通って w に来られる頂点のうち、番号が最小のもの (頂点は DFS の番号で比べる)。
行きがけ順: DFS で初めて訪れた順。

## 凡例
node done: idom が決まった頂点
node cur: いま調べている頂点 w
node range: 候補の頂点 / 木の道の頂点
node off: 始点から行けない頂点
edge use: DFS 木の辺
edge now: w に入る辺

## 問題
- [Library Checker - Dominator Tree](https://judge.yosupo.jp/problem/dominatortree) このページと同じ問題

## 実装
Input: Viz.parseGraph(text, { maxN: 10, maxM: 18 }) (directed); root = 0. parse returns { n, edges }. inputHelp: 1 行目に「頂点数 辺数」、続けて有向辺「u v」を 1 行ずつ (0-indexed)。始点は 0。
Presets: 基本の例 (7 8 / 0 1 / 1 2 / 2 3 / 1 4 / 4 3 / 0 5 / 5 2 / 3 6); 行けない頂点がある (5 5 / 0 1 / 1 2 / 0 2 / 2 3 / 4 3); ループ (6 7 / 0 1 / 1 2 / 2 3 / 3 1 / 2 4 / 4 5 / 5 2).
Random: Viz.randomGraph({ n: 7, m: 10 }) (directed).
DFS from 0 (recursive is fine), neighbours in input order of the edges. Vertices are compared by their preorder number pre[v]; messages show vertex numbers except where written.
sdom(w) for every reached w != 0 in decreasing preorder: candidates for every edge v -> w with v reached: if pre[v] < pre[w], v itself; otherwise sdom(u) for every u on the DFS tree path from v up to the root with pre[u] > pre[w]. sdom(w) = the candidate with the smallest preorder number.
idom in increasing preorder: path = the DFS tree path from w up to, but not including, sdom(w); u = the vertex on it with the smallest pre[sdom(u)] (ties: the one nearest to w).
Views: graph 'グラフ' (directed; node sub = `#${pre}` once visited; node state: 'off' for unreachable vertices (from the dfs step on), 'done' once idom is known (the root from the dfs step on), 'range' for the candidate vertices (semi step) or the vertices of the path (idom step), plus 'cur' for w; edge state: tree edges 'use', the edges into w 'now' in a semi step); tree '支配木' (one node per vertex, label = the vertex; parent = idom when known, else -1; unreachable vertices 'off', vertices with known idom and the root 'done'); table '番号と準支配点' (head = vertices 0..n-1; rows 番号 (preorder number), 親 (DFS parent), sdom, idom; null while unknown and for the root's 親, sdom and idom).
Steps: first at [dfs] `始点 0 から DFS する。訪れた順は ${vertices in preorder joined with ' → '}。` (append `${list joined with ', '} には行けない。` if some vertices are unreachable); per w at [semi] `頂点 ${w} (番号 ${pre}): 候補 ${candidate vertices joined with ', '} のうち番号が一番小さい ${s} が sdom(${w})。`; per w at [idom, same] `頂点 ${w}: 木の道 ${path vertices from the sdom side to w joined with ' → '} で sdom が最小なのは ${u}。sdom(${u}) = sdom(${w}) なので idom(${w}) = ${s}。` or at [idom, other] `頂点 ${w}: 木の道 ${...} で sdom が最小なのは ${u}。sdom(${u}) は sdom(${w}) より小さいので idom(${w}) = idom(${u}) = ${d}。`; last at [end] `支配木ができた。`
Result: the array idom of length n: idom[0] = 0, -1 for unreachable vertices.

## 愚直解
input: { n, edges } (directed), root 0. For every vertex x != 0, reach(x) = the vertices reachable from 0 when x is deleted. For a reachable v != 0, its dominators are 0 and every x != v with v not in reach(x). idom(v) = the dominator of v that has the most dominators itself (counting with the same rule; 0 has none). Result: idom array, idom[0] = 0, -1 for unreachable vertices.
