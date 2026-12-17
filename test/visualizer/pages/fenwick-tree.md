title: BIT (Fenwick 木)
lead: 添字の 2 進表示を使って、1 点への加算と先頭からの和を O(log N) で処理する、短くて速いデータ構造。
source: BIT.cpp
category: DataStructure
complexity: 加算・和 O(log N)

## 定義
数列 A (1 から数える) に対して、1 点への加算と、先頭から i 番目までの和の取得をくり返し行うデータ構造。Binary Indexed Tree (BIT) や Fenwick 木という。

i を 2 進数で書いたときの、いちばん下の 1 の位の値を lsb(i) とする。BIT[i] には、i で終わる長さ lsb(i) の区間の和を持たせる。先頭から i までの和は、i から lsb(i) を引いていくと、すき間なく区間に分けられる。A[i] を含む区間は、i に lsb(i) を足していくとたどれる。どちらも 2 進数の桁数の回数で終わる。

区間 [l, r] の和は、r までの和から l - 1 までの和を引けばよい。

## 疑似コード
init|全部の BIT[i] ← 0
|
|加算(i, x):
aloop|    i ≦ N の間:
add|        BIT[i] ← BIT[i] + x
anext|        i ← i + lsb(i)
|
|和(i):    A[1] + ... + A[i]
sinit|    s ← 0
sloop|    i > 0 の間:
sum|        s ← s + BIT[i]
snext|        i ← i - lsb(i)
ret|    s を返す

## 用語
lsb(i): i の 2 進表示で、いちばん下にある 1 の位の値。プログラムでは i & -i と書ける。
担当の区間: BIT[i] が和を持っている区間。i - lsb(i) + 1 から i まで。

## 凡例
cell cur: いま見ているマス
cell active: この操作で変えたマス
cell done: 和に使ったマス
cell range: 担当の区間

## 問題
- [ALPC B - Fenwick Tree](https://atcoder.jp/contests/practice2/tasks/practice2_b) そのまま
- [AOJ DSL_2_B - Range Sum Query](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DSL_2_B) そのまま
- [Library Checker - Point Add Range Sum](https://judge.yosupo.jp/problem/point_add_range_sum) 大きい入力

## 実装
Input text: first line N (1..16), then operations 'add i x' and 'sum i' (1-indexed). Split off the first non-blank line and parse it yourself (Viz.fail('1 行目に数列の長さ N (1〜16) を書いてください')), then Viz.parseQueries(rest, { forms: ['add i x', 'sum i'], maxQ: 10 }). Check 1 <= i <= N else Viz.fail(`i は 1 以上 ${N} 以下にしてください`), -99 <= x <= 99 else Viz.fail('x は -99〜99 にしてください'). parse returns { n, queries }. inputHelp: 1 行目に数列の長さ N (16 まで)。2 行目から操作を 1 行ずつ: 「add i x」は A[i] に x を足す、「sum i」は A[1] から A[i] までの和 (1 から数える)。
Presets: 基本の例 (12 / add 3 5 / add 5 2 / add 8 4 / sum 7 / sum 12 / add 1 3 / sum 6); 2 のべき乗まで (16 / add 1 1 / add 7 2 / add 13 3 / sum 16 / sum 15); 引き算にも使う (10 / add 4 7 / add 6 5 / add 4 -3 / sum 4 / sum 9).
Random: N = 12, 6 operations (first three add with x 1..9, then any).
Views: main table 'BIT' with head = 1..N and rows 'A' (the real values; the cells of the interval in charge of the current i are 'range'), '2 進' (i in binary), 'lsb' (lsb(i)), 'BIT' (states per operation: 'active' for cells changed by this add, 'done' for cells used by this sum, plus 'cur' for the current i); list 's' (one item while a sum runs, otherwise empty); list '答え' (state done).
Steps: first at [init] `A も BIT もすべて 0。`; add: per visited i at [aloop, add, anext] after the change `i = I: BIT[I] に x を足して y。I は区間 [a, b] の担当。次は I + lsb = J。` (for the first step of an operation start with `add p x。`; when J > N write `次は J で、N を超えるので終わり。`); sum: first at [sinit] `sum p: A[1] から A[p] までの和を求める。`; per visited i at [sloop, sum, snext] `i = I: 区間 [a, b] の和 BIT[I] = v を足して s = y。次は I - lsb = J。` (J = 0: `次は 0 なので終わり。`); at [ret] `A[1] から A[p] までの和は y。`; last at [] `全部の操作が終わった。`
Result: the array of the answers of the sum operations.

## 愚直解
input: { n, queries: [{ kind: 'add', args: [i, x] } or { kind: 'sum', args: [i] }] } (1-indexed). Keep the plain array, add directly, sum by a loop; result: the array of the answers of the sum operations.
