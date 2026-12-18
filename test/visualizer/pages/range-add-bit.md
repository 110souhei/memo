title: 区間に足せる BIT
lead: 区間に足す操作と区間の和を、ふつうの BIT を 2 本使うだけで、どちらも O(log N) にする。
source: DataStructure/range-add-bit.hpp
complexity: 更新も質問も O(log N)

## 定義
数列について、区間 [l, r) の全部に x を足す操作と、区間の和を求める質問をくり返す。

BIT (Fenwick 木) は、1 か所に足す操作と、先頭からの和だけができる。そこで、区間に足す操作を「先頭から i 個の和が、どう変わるか」で考える。[l, r) に x を足すと、先頭 i 個の和は、i ≤ l なら変わらず、l < i ≤ r なら x (i − l) = x i − x l、i > r なら x (r − l) だけ増える。

どの場合も「(定数) + (係数) × i」の形なので、定数の和を持つ BIT b0 と、係数の和を持つ BIT b1 を用意し、l で b1 に x、b0 に −x l を、r で b1 に −x、b0 に x r を足す。先頭 i 個の和は b0 の和 + b1 の和 × i で求まる。

## 疑似コード
add|[l, r) に x を足す: 場所 l について、b0 に −x l、b1 に x を足す
addr|  場所 r について、b0 に x r、b1 に −x を足す
sum|[l, r) の和: 先頭 r 個の和 − 先頭 l 個の和
prefix|  先頭 i 個の和 = (b0 の先頭 i 個の和) + (b1 の先頭 i 個の和) × i

## 用語
BIT: Fenwick 木。i 番目 (1 から数える) の箱が、i の一番下の 1 のビットの長さの区間の和を持つ。

## 凡例
cell active: いま足した箱
cell range: いま読む箱
cell cur: 操作や質問の区間

## 問題
- [AOJ DSL_2_G - RSQ and RAQ](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DSL_2_G) そのまま解ける
- [ABC253 F - Operations on a Matrix](https://atcoder.jp/contests/abc253/tasks/abc253_f) 列への加算をこの形で持ち、行の代入はオフラインで直す

## 実装
Input text: the first line is N (1 <= N <= 12), then 1..7 lines "add l r x" (0 <= l < r <= N, -9 <= x <= 9) or "sum l r" (0 <= l < r <= N). All values are 0 at first. Write the parser yourself with Viz.fail: 1 行目に N を書いてください (1〜12) / 操作は「add l r x」か「sum l r」の形で 1〜7 行書いてください / 0 ≦ l < r ≦ ${N} にしてください / x は -9〜9 の整数にしてください. parse returns { N, ops: [{ kind, l, r, x }] }. inputHelp: 1 行目に N (12 まで)、続けて「add l r x」([l, r) に x を足す)「sum l r」([l, r) の和) を 1 行ずつ (7 行まで)。最初は全部 0。
Presets: 基本の例 (10 / add 2 7 3 / sum 0 5 / add 4 10 2 / sum 3 8); 引き算もある (8 / add 0 8 5 / add 2 4 -3 / sum 1 5 / sum 2 4); 1 か所ずつ (6 / add 0 1 4 / add 5 6 7 / sum 0 6 / sum 1 5).
Random: N random 8..12, 5 random operations, the last one a sum, about 3 of them adds, x random -5..9.
Internally both Fenwick trees are 1-indexed: adding at the place i (0-indexed) touches the boxes i+1, i+1 + lowbit, ... while <= N (nothing happens for i = N); the prefix of i elements reads the boxes i, i - lowbit, ... while > 0.
Views: table '2 本の BIT' (head 1..N, rows b0 and b1 with the values of the boxes; boxes changed in this step 'active', boxes read in this step 'range'); table '数列 (確かめ用)' (head 0..N-1, one row with the real values; the cells l..r-1 of the current operation 'cur'); list '答え' (vertical, items `[${l}, ${r}) の和 = ${value}`).
Steps: first at [] `数列は全部 0。`; per add at [add] `[${l}, ${r}) に ${x} を足す。場所 ${l}: b0 に ${-x * l}、b1 に ${x} を足す。` then at [addr] `場所 ${r}: b0 に ${x * r}、b1 に ${-x} を足す。` (if r = N: `右端が列の終わりなので、場所 ${r} には何も足さなくてよい。`; the real values change in the [add] step); per sum at [sum, prefix] `先頭 ${r} 個の和 = ${c0} + ${c1} × ${r} = ${P}。` then, if l > 0, at [prefix] `先頭 ${l} 個の和 = ${c0} + ${c1} × ${l} = ${Q}。`, then at [sum] `[${l}, ${r}) の和は ${P} − ${Q} = ${value}。` (for l = 0: Q = 0).
Write negative numbers after a minus sign or a plus sign in brackets like `(-3)`; never write -0 (use 0).
Result: the array of the answers of the sum operations.

## 愚直解
input: { N, ops: [{ kind, l, r, x }] }. Keep a plain array; "add" adds x to every element l..r-1, "sum" adds up the elements l..r-1 in a loop. Result: the array of the sums.
