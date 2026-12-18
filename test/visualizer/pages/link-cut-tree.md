title: Link-Cut 木
lead: 森の辺を足したり切ったりしながら、道の和を答える。木をいくつかの道に分け、道ごとに splay 木で持つ。
source: DataStructure/link-cut-tree.hpp
complexity: 1 操作あたり償却 O(log N)

## 定義
頂点に値がある森について、辺の追加 (link)、辺の削除 (cut)、2 頂点を結ぶ道の値の和 (sum) を、どれも償却 O(log N) で行う。

各頂点は、子のうち高々 1 つと「太い辺」で結ばれているとする。すると森は、太い辺でつながった道に分かれる。道ごとに、頂点を根に近い順に並べた splay 木で持つ。道の一番上の頂点の親は、splay 木の根から出る特別なリンク (道の親) で覚える。

中心になる操作は expose(v)。木の根から v までが 1 本の太い道になり、v がその splay 木の根になるように、道をつなぎ替える。道の向きを逆にすれば、v を木の根にできる (evert)。evert(u) のあとに expose(v) をすれば、v の splay 木がちょうど u-v の道になるので、和は根を見るだけでわかる。

## 疑似コード
expose|expose(v): v から道の親をたどり、途中の道を 1 本につなぐ
evert|evert(v): expose(v) し、道の向きを逆にする (v が木の根になる)
link|link(u, v): evert(u) し、u の道の親を v にする
cut|cut(u, v): evert(u)、expose(v) し、v の splay 木から左の子 u を切り離す
sum|sum(u, v): evert(u)、expose(v) し、v の splay 木全体の和が答え

## 用語
太い辺: 同じ splay 木に入っている、隣り合う 2 頂点の間の辺。
道の親: 道の一番上の頂点の、木の上での親。
splay 木: 使った頂点を回転で根に持ってくる二分探索木。

## 凡例
node active: いまの操作で 1 本につないだ道
node cur: いまの操作の 2 頂点
node done: 道の頂点 (答えに入る)
edge use: 太い辺 / splay 木の辺
edge alt: 道の親

## 問題
- [Library Checker - Dynamic Tree Vertex Add Path Sum](https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_path_sum) 辺の付け替えと道の和 (値の変更は、expose してから書き換える)
- [Library Checker - Dynamic Tree Vertex Set Path Composite](https://judge.yosupo.jp/problem/dynamic_tree_vertex_set_path_composite) 一次関数の合成を、道の向きに気をつけて持つ
- [Library Checker - Lowest Common Ancestor](https://judge.yosupo.jp/problem/lca) expose を 2 回すると、最後に着いた頂点が LCA になる

## 実装
Input: Viz.parseQueries(text, { forms: ['link u v', 'cut u v', 'sum u v'], array: { min: 2, max: 9, lo: 0, hi: 9 }, maxQ: 14 }). The first line = the values of the vertices 0..n-1, no edges at the start. Simulate the edges in parse with Viz.fail: 頂点は 0〜${n - 1} の違う 2 つにしてください / link: ${u} と ${v} はもうつながっています / cut: ${u} と ${v} の間に辺がありません / sum: ${u} と ${v} はつながっていません. parse returns { a, queries } unchanged. inputHelp: 1 行目に頂点の値 (2〜9 個、0〜9)、続けて「link u v」「cut u v」「sum u v」を 1 行ずつ (14 行まで)。
Presets: 基本の例 (3 1 4 1 5 9 2 / link 0 1 / link 1 2 / link 1 3 / link 3 4 / link 3 5 / link 5 6 / sum 2 6 / cut 1 3 / link 2 4 / sum 0 6); 一本道 (1 2 3 4 5 / link 0 1 / link 1 2 / link 2 3 / link 3 4 / sum 0 4 / sum 1 3 / cut 2 3 / sum 3 4); 星形 (5 1 2 3 4 / link 0 1 / link 0 2 / link 0 3 / link 0 4 / sum 1 4 / sum 2 3).
Random: n = 7 values 1..9; 9 random operations, valid for the current forest: link with probability 0.6 (two vertices in different trees), otherwise cut (a random edge) or sum (two connected vertices); start with 3 links; at least one sum at the end.
Data: splay trees with left[], right[], par[] (the parent in the splay tree, or the path parent if the vertex is the root of its splay tree), rev[] (lazy reversal), total[]. Use the textbook implementation: isRoot(x), push(x), pull(x), rotate(x), splay(x) (push from the splay root down to x first), expose(v): last = -1; for (x = v; x != -1; x = par[x]) { splay(x); right[x] = last; pull(x); last = x } splay(v). evert(v): expose(v), rev[v] toggled, push(v).
cut(u, v): evert(u); expose(v); push(v); left[v] is u: par[u] = -1, left[v] = -1, pull(v).
For the views keep the real forest as an adjacency list adj and the real root of every tree: the parent in view 1 is computed by a DFS from the real root of each tree, children in ascending order. Real roots: at the start every vertex; evert(v) makes v the root of its tree; link(u, v): the new tree keeps the root of v's tree; cut(u, v): u stays a root and v becomes a root.
The order of a splay tree: an in-order traversal that respects rev[] (swap left and right when an odd number of rev flags is on the way, including the flag of the node itself); compute it without changing the data (no push in the view functions).
Views: tree '森' (node index = vertex, label = the vertex, sub = `${a[v]}`; parent by the real root; edgeState 'use' if the vertex and its parent are in the same splay tree, otherwise ''; nodes: u and v of the operation 'cur'; in a step after expose the vertices of the splay tree of v 'active', in the answer step of sum 'done'); tree 'splay 木' (one node per vertex, listed splay tree by splay tree in in-order (the splay trees ordered by their smallest vertex), so that left children come before right children; label = the vertex, sub = `${total}` = the sum of the subtree; parent = the splay parent translated into this order, -1 for splay roots; edgeState 'use' for all edges; the same states of the nodes as in view 1; links: from the splay root to its path parent 'alt', if it has one); list '答え' (the answers of the sum operations).
Steps: first at [] `${n} 個の頂点がばらばらにある。`; link: at [link, evert] (after evert(u)) `link ${u} ${v}: evert(${u}) で ${u} を木の根にする。`, at [link] (after the link) `${u} の道の親を ${v} にする。細い辺 ${u}-${v} ができた。`; cut: at [cut, evert] `cut ${u} ${v}: evert(${u}) で ${u} を木の根にする。`, at [cut, expose] (after expose(v)) `expose(${v}): ${u} から ${v} までの道は ${path joined with ' → '}。`, at [cut] `${v} の splay 木から ${u} を切り離す。辺 ${u}-${v} がなくなった。`; sum: at [sum, evert] `sum ${u} ${v}: evert(${u}) で ${u} を木の根にする。`, at [sum, expose] `expose(${v}): ${u} から ${v} までの道は ${path joined with ' → '}。`, at [sum] `splay 木の根 ${v} の和を見て、答えは ${s}。`; last at [] `全部の操作が終わった。`
path = the in-order of the splay tree of v after expose(v).
Result: the answers.

## 愚直解
input: { a, queries: [{ kind, args: [u, v] }] }. Keep an adjacency list. link adds the edge, cut removes it, sum finds the path from u to v by DFS and adds the values a on it (both ends included). Result: the array of the answers of the sum queries.
