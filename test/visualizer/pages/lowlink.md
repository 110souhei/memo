title: 橋と関節点 (lowlink)
lead: 取り除くとグラフが切れてしまう辺 (橋) と頂点 (関節点) を、1 回の DFS で全部見つける。
source: Graph/lowlink.hpp
complexity: O(N + M)

## 定義
無向グラフで、取り除くと連結成分の個数が増える辺を橋、取り除くと連結成分の個数が増える頂点を関節点という。

DFS で訪れた順番を ord[v] とする。low[v] は、v から DFS の木を下り、木にない辺 (後退辺) を高々 1 本使って届く頂点の ord の最小値とする。木の辺 v → u について、low[u] > ord[v] なら、u より下から v 以前へ戻る道がほかにないので、この辺は橋である。

## 疑似コード
root|各頂点 s について: s が未訪問なら DFS(s)
|
|DFS(v):
enter|    ord[v] ← low[v] ← 訪れた順番
|    v から出る各辺 v - u について (来た辺は除く):
tree|        u が未訪問なら: DFS(u)
back|            low[v] ← min(low[v], low[u])
bridge|            low[u] > ord[v] なら: 辺 v - u は橋
art|            v が根でなく low[u] ≧ ord[v] なら: v は関節点
low|        訪問済みなら: low[v] ← min(low[v], ord[u])
rootart|    v が根で、DFS の木の子が 2 個以上なら: v は関節点

## 用語
DFS の木: DFS で新しい頂点へ進むのに使った辺からなる木。
後退辺: DFS の木に入らなかった辺。無向グラフでは、必ず木の先祖と子孫を結ぶ。
根の扱い: 根より前の頂点はないので low では判定できない。子が 2 個以上あれば、根を除くと子どうしが切れる。

## 凡例
node: 未訪問
node active: 訪問済み
node done: 関節点
edge use: DFS の木の辺
edge alt: 後退辺
edge done: 橋

## 問題
- [ABC075 C - Bridge](https://atcoder.jp/contests/abc075/tasks/abc075_c) 橋の本数
- [AOJ GRL_3_B - Bridges](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_3_B) 橋を全部出力する
- [AOJ GRL_3_A - Articulation Points](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_3_A) 関節点を全部出力する
- [Library Checker - Two-Edge-Connected Components](https://judge.yosupo.jp/problem/two_edge_connected_components) 橋で切った成分

## 実装
Input: parseGraph maxN 14, maxM 30 (undirected, multi-edges allowed). inputHelp: 1 行目に「頂点数 辺数」、続けて辺「u v」を 1 行ずつ (0-indexed、無向)。
Presets: 基本の例 (8 9 / 0 1 / 1 2 / 2 0 / 2 3 / 3 4 / 4 5 / 5 3 / 4 6 / 6 7, pos 0(80,120) 1(80,320) 2(220,220) 3(360,220) 4(480,120) 5(480,330) 6(600,120) 7(650,300)); 木 (7 6 / 0 1 / 0 2 / 1 3 / 1 4 / 2 5 / 5 6); 橋がない (6 8 / 0 1 / 1 2 / 2 3 / 3 4 / 4 5 / 5 0 / 1 4 / 2 5).
Random: n 8, m 9..10, connected, simple.
Recursive dfs(v, parentEdge); the adjacency lists contain edge ids; skip only the edge with id = parentEdge (so a second parallel edge counts as a back edge). An edge that was already looked at from its other end (edgeState is not '') is skipped without a step.
Views: graph 'グラフ' (undirected; node sub `${ord}/${low}` when visited; state 'done' for found articulation points, else 'active' when visited; plus 'cur' for the vertex being processed; edge state 'use' tree edge, 'alt' back edge, 'done' bridge; plus 'now' in the step that looks at it); table '配列' (head = vertices, rows ord and low, null when unvisited); list '橋' (items `v-u`, state done); list '関節点' (state done).
Steps: first at [] `全頂点が未訪問。`; at [root, enter] `頂点 s から DFS を始める。ord = low = x。`; at [tree, enter] `辺 v - u: u は未訪問なので進む。ord = low = x。`; at [low] `辺 v - u: u は訪問済み。low[v] = min(old, ord[u] = x) = new。`; after returning from u at [back] plus 'bridge' and/or 'art' when they apply: `u から v に戻る。low[v] = min(old, low[u] = x) = new。` then, if a bridge, ` low[u] = x > ord[v] = y なので、辺 v - u は橋。` and, if v is not a root and low[u] >= ord[v], ` low[u] = x ≧ ord[v] = y なので、v は関節点。`; after the edges of a root with >= 2 tree children at [rootart] `根 s の子は c 個あるので、s は関節点。`; last at [] `橋は a 本、関節点は b 個。`
Result: { bridges: edge indices in increasing order, articulation: vertices in increasing order }.

## 愚直解
input: { n, edges: [{ u, v }] } (undirected, parallel edges possible). Result: { bridges: [indices of the edges whose removal increases the number of connected components, increasing], articulation: [vertices whose removal (with their edges) increases the number of connected components of the remaining vertices compared to the original number, increasing] }. An isolated vertex is not an articulation point. Try every edge and vertex and count components with DFS.
