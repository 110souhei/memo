title: 双対セグメント木 (区間に足して 1 点を取る)
lead: 区間への加算を、区間を覆う O(log N) 個の頂点にメモするだけにする。1 点の値は、葉から根までのメモの和になる。
source: DataStructure/dual-segment-tree.hpp
complexity: 区間への加算・1 点の取得とも O(log N)

## 定義
普通のセグメント木は「1 点の変更と区間の取得」をするが、その逆の「区間の変更と 1 点の取得」をするのが双対セグメント木である。区間 [l, r) に x を足すときは、区間をちょうど覆う O(log N) 個の頂点を見つけて、それぞれのメモに x を足すだけにする。

位置 i の値は、葉 i から根までに通る頂点のメモをすべて足したものになる。足す操作が可換 (順番を入れ替えても同じ) なら、メモを子に伝える必要もない。区間の頂点は、l と r を葉から半分にしながら上っていくと見つかる。

## 疑似コード
add|add(l, r, x): l と r を葉の位置にし、l < r の間、半分にしながら上る
left|    l が右の子なら: 頂点 l のメモに x を足し、l を 1 進める
right|    r が右の子なら: r を 1 戻し、頂点 r のメモに x を足す
get|get(i): 葉 i から根まで上り、通った頂点のメモを足す

## 用語
メモ: その頂点の区間全体に足された値。

## 凡例
node active: いまメモに足した頂点
node done: 値を求めるときに通った頂点
node cur: 値を求める葉
cell range: 足す区間

## 問題
- [Library Checker - Range Affine Point Get](https://judge.yosupo.jp/problem/range_affine_point_get) メモを一次関数にする (子に伝える必要がある)
- [AOJ DSL_2_E - Range Add Query (RAQ)](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DSL_2_E) このページと同じ操作
- [AOJ DSL_2_D - Range Update Query (RUQ)](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DSL_2_D) 時刻つきの代入をメモにする

## 実装
Input: Viz.parseQueries(text, { forms: ['add l r x', 'get i'], array: { min: 1, max: 8, lo: 0, hi: 9 }, maxQ: 6 }); check 0 <= l < r <= N else Viz.fail(`0 ≦ l < r ≦ ${N} にしてください`), -9 <= x <= 9 else Viz.fail('x は -9〜9 にしてください'), 0 <= i < N else Viz.fail(`i は 0 以上 ${N - 1} 以下にしてください`). parse returns { a, queries }. inputHelp: 1 行目に数列 (8 個まで、0〜9)。2 行目から「add l r x」(A[l] から A[r-1] に x を足す) か「get i」(A[i] の値) を 1 行ずつ。
Presets: 基本の例 (3 1 4 1 5 9 2 6 / add 1 7 2 / get 3 / add 0 4 -1 / get 0 / get 6); 全体に足す (5 5 5 5 / add 0 4 3 / get 2 / add 1 2 1 / get 1); 端の区間 (1 2 3 4 5 6 / add 5 6 4 / get 5 / add 0 1 4 / get 0).
Random: 8 values 0..9, 4 queries, add (x -5..5) or get at random.
size = smallest power of two >= N; memo[1..2*size-1]; the leaves start with a[i] (0 beyond N), inner memos 0.
Views: tree 'メモ (下は区間)' (nodes k = 1..2*size-1, node index k - 1, parent floor(k / 2) - 1; label = memo[k] (a leaf beyond N: '-'), sub = `[${l}, ${r})`; 'active' for nodes added to in this add, 'done' for the nodes on the path of a get, plus 'cur' for the leaf of a get); table '数列 A (実際の値)' (head 0..N-1, row A = the true values; in an add the cells l..r-1 'range'); list '答え' (state done).
Steps: per add at [add] `add ${l} ${r} ${x}: [${l}, ${r}) をちょうど覆う頂点を探す。`; per node added to at [left] or [right] `頂点 ${k} の区間 [${a}, ${b}) は全部入るので、メモに ${x} を足して ${memo}。`; per get at [get] `get ${i}: 葉から根までのメモは ${values joined with ' + '} = ${v}。`; last at [] `全部の操作が終わった。`
Result: the array of the answers of the get queries.

## 愚直解
input: { a, queries }. A plain array; add adds x to a[l..r-1]; get returns a[i]. Result: the answers.
