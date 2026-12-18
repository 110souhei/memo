title: オイラーツアー (部分木を区間にする)
lead: DFS で入った順に番号をつけると、どの部分木も番号の連続した区間になる。
source: Graph/euler-tour.hpp
category: Tree
complexity: 前計算 O(N), 部分木を区間に直すのは O(1)

## 定義
根つき木を DFS でたどり、頂点に入ったときの番号を in[v]、v の部分木を全部たどり終えたときの次の番号を out[v] とする。v の部分木の頂点は、ちょうど番号が in[v] 以上 out[v] 未満のものになる。

頂点を番号の順に並べておけば、「部分木の和」「部分木に足す」といった操作が、数列の区間の操作になる。BIT やセグメント木をそのまま使える。

## 疑似コード
start|番号 t ← 0, DFS(根)
|
|DFS(v):
enter|    in[v] ← t, order[t] ← v, t ← t + 1
child|    v の各子 u について: DFS(u)
leave|    out[v] ← t
|
|部分木(v):
query|    区間 [in[v], out[v]) が v の部分木

## 用語
in[v], out[v]: v の部分木が占める番号の区間 [in[v], out[v])。
order: 番号の順に並べた頂点の列。
祖先の判定: in[u] ≦ in[v] < out[u] なら、u は v の祖先 (または同じ頂点)。

## 凡例
node: まだ入っていない
node active: 入ったが、まだ出ていない
node off: 出た頂点
node cur: いまいる頂点
node done: 聞かれた部分木
cell done: 聞かれた部分木の区間

## 問題
- [ABC202 E - Count Descendants](https://atcoder.jp/contests/abc202/tasks/abc202_e) 部分木の中の、深さが D の頂点を数える
- [ABC294 G - Distance Queries on a Tree](https://atcoder.jp/contests/abc294/tasks/abc294_g) 辺の重みの変更と 2 頂点の距離

## 実装
Input: parseQueries forms ['sub v'], array { min 1, max 13, lo 0, hi 12 } (the parents of the vertices 1, 2, ..., so n = a.length + 1 and vertex 0 is the root), maxQ 5. Check a[i] <= i for every i, else Viz.fail('頂点 i の親は i より小さい番号にしてください'); v < n else Viz.fail(`頂点の番号は 0 以上 ${n - 1} 以下にしてください`). parse returns { parent: [-1, ...a], queries }. inputHelp: 1 行目に頂点 1, 2, 3, ... の親を順に書く (根は 0、親は自分より小さい番号、14 頂点まで)。2 行目から「sub v」を 1 行ずつ (v の部分木の頂点の個数)。
Presets: 基本の例 (0 0 0 1 1 2 3 3 5 7 / sub 1 / sub 3 / sub 0); 一本道 (0 1 2 3 4 5 / sub 2 / sub 5); 星形 (0 0 0 0 0 / sub 0 / sub 3).
Random: 9 parents, parent of vertex i random in max(0, i - 4)..i - 1, 2 queries.
Views: tree '木 (根は頂点 0)' (node sub = `${in}` after entering, `${in},${out}` after leaving; 'active' entered, 'off' left, plus 'cur' for the current vertex; in the query and last steps: vertices of the subtree 'done', all others ''); table '番号の順' (head = 0..n-1, row order (the vertex with this number, null if unknown); in a query the cells in[v]..out[v]-1 'done'); table '区間' (head = vertices, rows in and out); list '答え' (state done).
Steps: first at [start] `根 0 から DFS を始める。`; at [enter] `頂点 ${v} に入る。in[${v}] = ${t}。` (with the key child too when v is not the root); at [leave] `頂点 ${v} の部分木が終わった。out[${v}] = ${t}。`; per query at [query] `${v} の部分木は番号 ${in} 以上 ${out} 未満の区間。頂点は ${size} 個。`; last at [] `全部の質問に答えた。`
Result: the array of the subtree sizes out[v] - in[v] for the queries.

## 愚直解
input: { parent: array (parent[0] = -1), queries: [{ kind: 'sub', args: [v] }] }. Result: for every query the number of vertices u such that walking up from u (including u) reaches v.
