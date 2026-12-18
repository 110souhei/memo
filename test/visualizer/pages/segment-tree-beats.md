title: Segment Tree Beats (区間 chmin と区間和)
lead: 各頂点に最大値・2 番目に大きい値・最大値の個数を持つ。chmin で変わるのが最大値だけなら、その頂点で止められる。
source: DataStructure/segment-tree-beats.hpp
complexity: 更新はならし O(log^2 N)、取得 O(log N)

## 定義
数列に「区間 [l, r) の値を x 以下に切り詰める (a_i ← min(a_i, x))」と「区間の和」をくり返す。chmin は普通の遅延評価セグメント木に載らない (和がどれだけ減るかが、区間の中身によるため)。

各頂点に、和・最大値 max1・2 番目に大きい値 max2 (最大値より真に小さいもののうち最大)・最大値の個数 cnt を持つ。区間を覆う頂点で、max1 ≤ x なら何もしない。max2 < x < max1 なら、変わるのは最大値の cnt 個だけなので、和を (max1 − x) × cnt 減らし max1 = x として止める。max2 ≥ x のときだけ子に進む。子に進むたびに値の種類が減るので、全体でならし O(log^2 N) (chmin だけなら O(log N)) になる。ライブラリは chmax と区間加算も扱う。

## 疑似コード
chmin|chmin(l, r, x): 根から下りる。区間の外の頂点は見ない
break|  区間に入る頂点で max1 ≤ x: 何もしない
tag|  max2 < x < max1: 和 −= (max1 − x) × cnt、max1 = x として止める
down|  それ以外 (max2 ≥ x、または区間の一部だけ): 子に進み、戻ったら値を集め直す
sum|sum(l, r): 区間をちょうど覆う頂点の和を足す

## 用語
chmin: a ← min(a, x) とする操作。

## 凡例
node cur: いま見ている頂点
node active: 最大値だけを書き換えて止めた頂点
node range: 子に進んだ頂点 / 和に使った頂点
cell range: 操作の区間

## 問題
- [Library Checker - Range Chmin Chmax Add Range Sum](https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum) chmax と区間加算も混ざる
- [ABC382 F - Falling Bars](https://atcoder.jp/contests/abc382/tasks/abc382_f) 区間の最大値を求めて区間に書き込む

## 実装
Input: Viz.parseQueries(text, { forms: ['chmin l r x', 'sum l r'], array: { min: 1, max: 8, lo: 0, hi: 9 }, maxQ: 6 }); check 0 ≦ l < r ≦ N (`0 ≦ l < r ≦ ${N} にしてください`) and 0 ≦ x ≦ 9 ('x は 0〜9 にしてください'). parse returns { a, queries }. inputHelp: 1 行目に数列 (8 個まで、0〜9)。2 行目から「chmin l r x」(A[l]〜A[r-1] を x 以下にする) か「sum l r」(A[l]〜A[r-1] の和) を 1 行ずつ。
Presets: 基本の例 (5 2 8 8 3 9 1 7 / chmin 0 8 6 / sum 0 8 / chmin 2 6 2 / sum 1 5 / chmin 0 4 4 / sum 0 8); 何もしない chmin (3 1 4 1 5 / chmin 0 5 9 / sum 0 5 / chmin 1 4 0 / sum 0 3); 同じ値が多い (7 7 7 2 7 7 / chmin 0 6 5 / sum 0 6 / chmin 0 6 1 / sum 2 5).
Random: 8 values 0..9, 4 queries: chmin (x 0..9) or sum, with random 0 ≤ l < r ≤ 8.
size = the smallest power of two >= N; leaves beyond N are empty (sum 0, max1 = max2 = -Infinity, cnt 0). Lazy: when going down, a child whose max1 is greater than the parent's max1 gets the tag (its sum -= (child max1 - parent max1) × child cnt; child max1 = parent max1).
Views: tree 'セグメント木 (和、下は max1,max2)' (nodes k = 1..2*size-1, node index k - 1, parent floor(k / 2) - 1; label = sum; sub = `${max1},${max2}` with -∞ shown as '-' ('-' for an empty leaf); marks of the current operation: 'cur' for the node of this step, 'active' for the nodes stopped with a tag, 'range' for the nodes the chmin went down through and for the nodes summed); table '数列 A' (head 0..N-1, row A = the true values; the cells l..r-1 'range' during an operation); list '答え' (state done).
Steps: per chmin at [chmin] `chmin ${l} ${r} ${x}: [${l}, ${r}) の値を ${x} 以下にする。`; per node completely inside the range that the descent reaches: at [break] `頂点 [${a}, ${b}): max1 = ${m1} ≤ ${x} なので何もしない。`; at [tag] `頂点 [${a}, ${b}): max2 = ${m2} < ${x} < max1 = ${m1}。最大値の ${c} 個を ${x} にして、和は ${s}。` (m2 shown as '-∞' when there is none); at [down] `頂点 [${a}, ${b}): max2 = ${m2} ≥ ${x} なので子に進む。` (no step for nodes that are only partly inside the range); per sum at [sum] `sum ${l} ${r}: ${sums of the covering nodes joined with ' + '} = ${s}。`; last at [] `全部の操作が終わった。`
Result: the array of the answers of the sum queries.

## 愚直解
input: { a, queries }. A plain array; chmin sets a[i] = min(a[i], x) for l <= i < r; sum returns the sum of a[l..r-1]. Result: the answers.
