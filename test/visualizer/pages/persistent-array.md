title: 永続配列 (経路のコピー)
lead: 1 点を変えるたびに、根から葉までの O(log N) 個の頂点だけを作り直す。ほかの頂点は前の版と共有するので、どの版も残る。
source: DataStructure/persistent-array.hpp
complexity: 更新・取得とも O(log N)

## 定義
配列のどの版にも戻れる (完全永続な) 配列を作る。版 v を 1 点変えて新しい版を作り、どの版の値も取り出せるようにする。

配列を葉に持つ二分木で表す。版 v の位置 i を変えるときは、版 v の根から葉 i までの道にある頂点だけを新しく作り、道から外れた子は版 v の頂点をそのまま指す。新しい根が新しい版になる。1 回に作る頂点は木の高さ分だけなので、O(log N) の時間とメモリで済む。

## 疑似コード
init|版 0: 配列を葉に持つ二分木を作る
set|set(v, i, x): 版 v の根から葉 i まで下り、通る頂点をコピーして作り直す (葉の値は x)
share|  道から外れた子は、版 v の頂点をそのまま指す
get|get(v, i): 版 v の根から葉 i まで下りて値を読む

## 用語
完全永続: どの版からでも新しい版を作れて、古い版も読めること。

## 凡例
node done: set で作った頂点 (色は版)
node range: 下りた道
node active: 書いた葉 / 読んだ葉
edge alt: 共有している子への矢印
cell active: 新しい版で変わった値

## 問題
- [Library Checker - Persistent Unionfind](https://judge.yosupo.jp/problem/persistent_unionfind) 永続配列で Union-Find の親の配列を持つ

## 実装
Input: Viz.parseQueries(text, { forms: ['set v i x', 'get v i'], array: { min: 2, max: 8, lo: 0, hi: 9 }, maxQ: 7 }); N must be 2, 4 or 8 (Viz.fail('長さは 2, 4, 8 のどれかにしてください')); v must be an existing version, 0 ≦ v ≦ (the number of sets before this query) (`版 ${v} はまだありません`); 0 ≦ i < N (`i は 0 以上 ${N - 1} 以下にしてください`); 0 ≦ x ≦ 9 ('x は 0〜9 にしてください'); at most 5 sets ('set は 5 回まで'). parse returns { a, queries }. inputHelp: 1 行目に版 0 の配列 (長さ 2, 4, 8、0〜9)。2 行目から「set v i x」(版 v の A[i] を x にした新しい版を作る) か「get v i」(版 v の A[i]) を 1 行ずつ。
Presets: 基本の例 (3 1 4 1 / set 0 1 5 / set 1 2 9 / get 0 1 / get 2 1 / set 0 3 7 / get 3 2); 同じ版から 2 回 (5 6 7 8 / set 0 0 1 / set 0 0 2 / get 1 0 / get 2 0 / get 0 0); 長さ 8 (1 2 3 4 5 6 7 8 / set 0 5 0 / set 1 2 0 / get 2 5 / get 0 5).
Random: N = 4, values 0..9, 6 queries: set (v a random existing version, at most 4 sets) or get (a random existing version).
Nodes are stored in creation order: { left, right, value (leaves only), version }. Version 0 builds the full tree (2N - 1 nodes) in preorder (root, left subtree, right subtree). A set creates its new nodes from the root downward.
Views: tree '全部の版の頂点' (one node per created node in creation order; parent = the node that created it: in version 0 the tree parent, for a node created by a set its new parent; -1 for every root; label = the leaf value, '' for inner nodes; sub = `版${v}` for roots, `[${i}]` for leaves, null otherwise; nodes created by a set 'done' with group = version % 8 (version 0 plain); in a step: the nodes on the path walked 'range', the written or read leaf 'active'; links: for every node created by a set, an arrow from it to its shared child (the child that it did not create), state 'alt'); table '版ごとの配列' (head 0..N-1, one row per version named `版 ${v}` with its values; in a set step the changed cell of the new row 'active'); list '答え'.
Steps: first at [init] `版 0 の木を作る。葉が配列 ${a joined with ' '}。`; per set at [set, share] `set ${v} ${i} ${x}: 版 ${v} の根から葉 ${i} までの ${k} 個の頂点だけを作り直して、版 ${w} にする。ほかの子は版 ${v} のものを指す。`; per get at [get] `get ${v} ${i}: 版 ${v} の根から下りると、葉の値は ${x}。`; last at [] `全部の操作が終わった。`
Result: the answers of the get queries.

## 愚直解
input: { a, queries }. versions = [a copy of a]; set v i x pushes a copy of versions[v] with [i] = x; get v i returns versions[v][i]. Result: the answers.
