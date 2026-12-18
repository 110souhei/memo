title: HL 分解 (重軽分解)
lead: 木を「重い道」に分けると、どんなパスも O(log N) 個の連続した区間に分かれる。
source: Graph/hld.hpp
category: Tree
complexity: 前計算 O(N), 1 本のパスは O(log N) 個の区間

## 定義
根つき木の各頂点について、部分木がいちばん大きい子を重い子、その子への辺を重い辺という。重い辺だけをつなぐと、木は縦の道 (重い道) に分かれる。これが Heavy-Light Decomposition (重軽分解) である。

重い道の頂点が続き番号になるように番号をつけると、道の一部は番号の区間になる。軽い辺を 1 本下ると部分木の大きさが半分以下になるので、どの頂点から根へ上っても、軽い辺は log N 本しか通らない。だから、どんなパスも O(log N) 個の区間に分けられ、セグメント木などで処理できる。

## 疑似コード
size|葉から根へ: size[v] を求め、いちばん大きい子を重い子にする
number|根から、重い子を先にたどって番号 in[v] をつける
head|    重い子は head[v] を受け継ぎ、ほかの子は自分が head になる
|
|パス(u, v):
climb|    head[u] ≠ head[v] の間: head が深い方の頂点を x とする
part|        区間 [in[head[x]], in[x]] を使い、x ← head[x] の親
last|    同じ道にのったら: 2 つの間の区間を使って終わり

## 用語
head[v]: v がのっている重い道の、いちばん上の頂点。
軽い辺: 重い子でない子への辺。

## 凡例
node done: 頂点 (色は重い道ごと)
node cur: いまの u と v
edge use: 重い辺
edge alt: 軽い辺
cell done: 使った区間

## 問題
- [Library Checker - Vertex Add Path Sum](https://judge.yosupo.jp/problem/vertex_add_path_sum) BIT と組み合わせる
- [Library Checker - Vertex Add Subtree Sum](https://judge.yosupo.jp/problem/vertex_add_subtree_sum) 部分木も 1 つの区間になる
- [ABC294 G - Distance Queries on a Tree](https://atcoder.jp/contests/abc294/tasks/abc294_g) 辺の重みの変更と 2 頂点の距離

## 実装
Input: parseQueries forms ['path u v'], array { min 1, max 14, lo 0, hi 13 } (the parents of the vertices 1, 2, ..., so n = a.length + 1 and vertex 0 is the root), maxQ 5. Check a[i] <= i for every i, else Viz.fail('頂点 i の親は i より小さい番号にしてください'); u, v < n else Viz.fail(`頂点の番号は 0 以上 ${n - 1} 以下にしてください`). parse returns { parent: [-1, ...a], queries }. inputHelp: 1 行目に頂点 1, 2, 3, ... の親を順に書く (根は 0、親は自分より小さい番号、15 頂点まで)。2 行目から「path u v」を 1 行ずつ。
Presets: 基本の例 (0 0 1 1 2 3 3 4 6 6 5 / path 9 8 / path 10 11); 一本道 (0 1 2 3 4 5 / path 1 5); 二分木 (0 0 1 1 2 2 3 3 4 4 5 5 / path 8 12 / path 7 3).
Random: 11 parents, parent of vertex i random in max(0, i - 4)..i - 1, 2 queries.
On equal sizes the smallest child is the heavy child. Numbers: DFS from the root, heavy child first, then the other children in index order. Colour of a chain: group = (index of the chain in the order of numbering) % 8.
Views: tree '木 (根は頂点 0)' (before numbering: node sub = size when known, state ''; after its numbering a vertex is 'done' with the group of its chain and sub = in; plus 'cur' for the vertex being processed or for the current u and v; edgeState of a vertex: 'use' if it is the heavy child of its parent, 'alt' otherwise, '' until the sizes are known); table '番号の順' (head = 0..n-1, rows 頂点 and head, null if unknown; in a query the cells of the row 頂点 of all parts used so far for this query 'done'); list '区間' (parts of the current query as `[${l}, ${r}]`, inclusive); list '答え' (number of vertices on the path, state done).
Steps: first at [] `各頂点の部分木の大きさを、葉から順に求める。`; one step at [size] `部分木の大きさがわかった。いちばん大きい子への辺を重い辺にする。` (all sizes and edge states appear); per vertex in the order of numbering at [number, head] `頂点 ${v}: 番号は ${in}。重い道の先頭は ${head}。`; per query: at [climb, part] `${u} と ${v} は別の道。先頭が深い ${x} の道で区間 [${l}, ${r}] を使い、${p} へ上る。` (after the move: the new current vertex is p); at [last] `${u} と ${v} は同じ道の上。区間 [${l}, ${r}] を使って終わり。頂点は全部で ${count} 個。`; last at [] `全部のパスを区間に分けた。`
If the heads have the same depth take u.
Result: the array of the numbers of vertices on the paths.

## 愚直解
input: { parent: array (parent[0] = -1), queries: [{ kind: 'path', args: [u, v] }] }. Result: for every query the number of vertices on the path between u and v, by collecting the ancestors of u with their distance and walking up from v to the first common one.
