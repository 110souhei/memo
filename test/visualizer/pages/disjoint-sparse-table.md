title: Disjoint Sparse Table
lead: 区切りから左右へ累積した表を段ごとに作り、和のような演算でも、区間を 2 つの値だけで答える。
source: DataStructure/disjoint-sparse-table.hpp
complexity: 構築 O(N log N), 1 回の質問 O(1)

## 定義
値の変わらない数列に対して、区間をまとめた値 (和・積・行列の積など) を O(1) で答えるデータ構造。Sparse Table と違い、2 つの区間が重ならないので、同じ要素を 2 回使うと困る演算でも使える。結合法則だけが成り立てばよい。

段 k では、数列を長さ 2^(k+1) のブロックに分け、各ブロックの真ん中から左へ、また右へ累積した値を書いておく。質問の区間 [l, r] (両端を含む) について、l と r の 2 進表示が最初に違う桁を k とすると、段 k でちょうど l と r の間にブロックの真ん中が来る。だから、「l から真ん中まで」と「真ん中から r まで」の 2 つをまとめれば答えになる。

## 疑似コード
base|段 0: T[0][i] ← A[i]
build|段 k = 1, 2, ...: 長さ 2^(k+1) の各ブロックの真ん中 m について
left|    i = m-1, m-2, ... : T[k][i] ← A[i] から A[m-1] までの和
right|    i = m, m+1, ... : T[k][i] ← A[m] から A[i] までの和
|
|和(l, r):    両端を含む
one|    l = r なら: A[l] を返す
level|    k ← l XOR r のいちばん上の 1 の桁
ans|    T[k][l] + T[k][r] を返す

## 用語
XOR: 2 進数の桁ごとに、違えば 1、同じなら 0 にする演算。いちばん上の 1 が、最初に違う桁になる。

## 凡例
cell active: いま計算したマス
cell range: 聞かれている区間
cell done: 答えに使ったマス

## 問題
- [Library Checker - Static Range Sum](https://judge.yosupo.jp/problem/static_range_sum) 和の場合 (累積和でも解ける)
- [Library Checker - Static RMQ](https://judge.yosupo.jp/problem/staticrmq) 最小値の場合

## 実装
Input: parseQueries forms ['sum l r'], array { min 2, max 16, lo 0, hi 20 }, maxQ 6. Check 0 <= l <= r < N else Viz.fail(`0 ≦ l ≦ r ≦ ${N - 1} にしてください`). parse returns { a, queries }. inputHelp: 1 行目に数列 (2〜16 個、0〜20)。2 行目から「sum l r」を 1 行ずつ (A[l] から A[r] までの和。両端を含む)。
Presets: 基本の例 (3 1 4 1 5 9 2 6 / sum 1 6 / sum 2 3 / sum 4 7 / sum 5 5); 長い数列 (2 7 1 8 2 8 1 8 2 8 4 5 / sum 3 10 / sum 8 11 / sum 6 7); 短い数列 (5 2 8 / sum 0 2 / sum 0 1).
Random: 8..12 values 0..9, 3 queries.
The number of levels is the smallest L >= 1 with 2^L >= N. Level 0 is the array itself (blocks of length 2 whose halves have length 1). In level k >= 1 the blocks have length 2^(k+1), the middle m = block start + 2^k; skip a block with m >= N. Indices >= N do not exist.
Views: main table 'T[k][i]' (head = 0..N-1, one row per level with name `段 ${k}`, all rows from the beginning, not yet computed cells null; building: the cells computed in this step 'active'; query: cells l..r of level 0 'range', the one or two used cells 'done'); table '2 進表示' (head = 0..N-1, one row 2 進 with the index in binary, L digits; in a query the cells l and r 'range'); list '答え' (state done).
Steps: first at [base] `段 0 は数列そのもの。`; per block of level k two steps: at [build, left] `段 ${k}: 真ん中 ${m} から左へ、${m - 1} から ${s} まで累積する。` and at [build, right] `段 ${k}: 真ん中 ${m} から右へ、${m} から ${e} まで累積する。`; per query l = r one step at [one] `l = r = ${l} なので、答えは A[${l}] = ${x}。`, else at [level] `${l} XOR ${r} = ${l ^ r}。いちばん上の 1 は ${k} 桁目 (0 から数える) なので、段 ${k} を使う。` and at [ans] `T[${k}][${l}] + T[${k}][${r}] = ${p} + ${q} = ${s}。`; last at [] `全部の質問に答えた。`
Result: the array of the answers.

## 愚直解
input: { a: integers, queries: [{ kind: 'sum', args: [l, r] }] }. Result: the array of the sums a[l] + ... + a[r] (inclusive), by a loop.
