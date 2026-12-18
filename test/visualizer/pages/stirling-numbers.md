title: スターリング数
lead: N 個のものを K 組に分ける方法の数。最後の 1 個をどこに入れるかで、表が 1 行ずつ埋まる。
source: Math/stirling-numbers.hpp
complexity: 表は O(N K)、1 行だけなら FFT で O(N log N)

## 定義
第二種スターリング数 S(n, k) は、区別できる n 個のものを、区別しない k 個の空でない組に分ける方法の数。第一種スターリング数 c(n, k) は、n 個のものを k 個の輪 (巡回する並び) に分ける方法の数で、ちょうど k 個のサイクルを持つ順列の個数になる。

n 番目のものを最後に入れると考える。1 個だけで新しい組を作るなら、残りの分け方は S(n − 1, k − 1) 通り。すでにある組に入れるなら、S(n − 1, k) 通りの分け方のそれぞれで、入れる組が k 通りある。第一種では、すでにある輪のどのものの直後に入れるかで n − 1 通りになる。

よって S(n, k) = S(n − 1, k − 1) + k S(n − 1, k)、c(n, k) = c(n − 1, k − 1) + (n − 1) c(n − 1, k) となる。x の n 乗や、x (x + 1) … (x + n − 1) を別の形に直す係数でもある。

## 疑似コード
init|S(0, 0) = 1、c(0, 0) = 1。ほかの k では 0
row|n = 1, ..., N の順に、k = 0, ..., n について:
second|  S(n, k) = S(n − 1, k − 1) + k × S(n − 1, k)
first|  c(n, k) = c(n − 1, k − 1) + (n − 1) × c(n − 1, k)

## 用語
組: 並びを区別しないかたまり。
輪: 回して同じになる並びを区別しないかたまり。

## 凡例
cell active: いま求めた値
cell range: 使う 1 つ上の行の値
cell done: 答え

## 問題
- [ABC217 G - Groups](https://atcoder.jp/contests/abc217/tasks/abc217_g) 同じ漸化式で、入れられない組の数だけ引く
- [Library Checker - Stirling Number of the Second Kind](https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind) 1 行をまとめて求める (FFT を使う)
- [Library Checker - Stirling Number of the First Kind](https://judge.yosupo.jp/problem/stirling_number_of_the_first_kind) 符号の付いた第一種の 1 行

## 実装
Input text: one line "N K" (1 <= N <= 8, 0 <= K <= N). Write the parser yourself with Viz.fail: 「N K」を 1 行に書いてください (N は 1〜8) / K は 0〜${N} にしてください. parse returns { N, K }. inputHelp: 「N K」を 1 行に (N は 1〜8、K は 0〜N)。
Presets: 基本の例 (5 3); 2 組に分ける (6 2); 大きめ (8 4).
Random: N random 4..8, K random 1..N.
Views: table '第二種 S(n, k)' and table '第一種 c(n, k)' (both with head k = 0..N and rows n = 0..N named by n; cells with k > n are null, cells not computed yet null; the cell computed in this step 'active', the cells (n-1, k-1) and (n-1, k) 'range' if they exist; in the last step the cell (N, K) of both tables 'done').
Steps: first at [init] `0 個のものを 0 組に分ける方法は 1 通り。`; per n = 1..N and per k = 1..n: at [row, second] `S(${n}, ${k}) = S(${n - 1}, ${k - 1}) + ${k} × S(${n - 1}, ${k}) = ${x} + ${k} × ${y} = ${value}。` and then at [row, first] `c(${n}, ${k}) = c(${n - 1}, ${k - 1}) + ${n - 1} × c(${n - 1}, ${k}) = ${x} + ${n - 1} × ${y} = ${value}。` (for k = n the value S(n-1, k) is 0; the cell (n, 0) = 0 is filled without a step of its own together with k = 1). For N > 5 use one step per row and table instead: at [row, second] `n = ${n} の行: S = ${values for k = 1..n joined with ', '}。` with the whole new row 'active' and the row above 'range', and the same for c at [row, first] `n = ${n} の行: c = ${values}。`; last at [] `${N} 個を ${K} 組に分ける方法は ${S} 通り、${K} 個の輪に分ける方法は ${c} 通り。`
Result: [S(N, K), c(N, K)].

## 愚直解
input: { N, K }. Second kind: enumerate all set partitions of N items recursively (put item i into one of the existing groups or into a new one) and count those with exactly K groups. First kind: enumerate all N! permutations (N <= 8) and count those with exactly K cycles. Result: [second, first].
