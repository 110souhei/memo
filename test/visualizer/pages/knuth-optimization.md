title: Knuth 最適化 (区間 DP)
lead: 区間 DP で、最適な分割点が opt[i][j-1] ≤ opt[i][j] ≤ opt[i+1][j] を満たすとき、分割点を試す範囲を絞って O(N³) を O(N²) にする。
source: Misc/knuth-optimization.hpp
category: DP
complexity: O(N^2)

## 定義
dp[i][j] = min_{i<k<j} (dp[i][k] + dp[k][j]) + w(i, j) という形の区間 DP を考える。ここでは例として、隣り合う山を 2 つずつ合わせて 1 つにするとき、合わせた山の大きさの和を費用として、全体を 1 つにする最小の費用を求める (w(i, j) = 区間の大きさの和)。

w が四角不等式と単調性を満たすと、最小を与える分割点 opt[i][j] は opt[i][j-1] ≤ opt[i][j] ≤ opt[i+1][j] を満たす。そこで k をこの範囲だけで試す。長さを固定すると、試す範囲の長さの和は O(N) なので、全体で O(N²) になる。

## 疑似コード
init|dp[i][i+1] ← 0, opt[i][i+1] ← i + 1
len|区間の長さ 2, 3, ... の順に、各区間 [i, j) について:
range|    分割点 k を opt[i][j-1] 以上 opt[i+1][j] 以下だけ試す
best|    dp[i][j] ← min(dp[i][k] + dp[k][j]) + w(i, j), opt[i][j] ← 最小になった k
end|dp[0][N] が答え

## 用語
w(i, j): 区間 [i, j) の山の大きさの和。
opt[i][j]: dp[i][j] を最小にする分割点 k (いちばん小さいもの)。

## 凡例
cell cur: いま求めた dp[i][j]
cell active: 最小になった dp[i][k] と dp[k][j]
cell range: 試した分割点 k の範囲

## 問題
- [EDPC N - Slimes](https://atcoder.jp/contests/dp/tasks/dp_n) このページと同じ問題

## 実装
Input: Viz.parseArray(text, { min: 2, max: 8, lo: 1, hi: 20 }) = a. parse returns a. inputHelp: 山の大きさを 1 行に書く (2〜8 個、1〜20)。
Presets: 基本の例 (10 20 30 40); 6 個 (3 1 4 1 5 9); 同じ大きさ (5 5 5 5 5).
Random: Viz.rand(5, 8) values 1..20.
Views: main table 'dp[i][j] (区間 [i, j) を 1 つにする費用)' (head j = 1..N, rows `i = ${i}` for i = 0..N-1; null for j <= i; the cell [i][j] of this step 'cur', the cells [i][k] and [k][j] of the best k 'active'); table 'opt[i][j]' (same shape; the cells [i][j-1] and [i+1][j] that bound the range 'range', the new cell 'cur'); list '試した回数' (one item: tries so far).
Steps: first at [init] `長さ 1 の区間は費用 0。opt[i][i+1] = i + 1。`; per interval, by length then by i, at [len, range, best] `区間 [${i}, ${j}): k を ${lo} から ${hi} まで試す (${cnt} 個)。最小は k = ${k} で、${dp[i][k]} + ${dp[k][j]} + ${w} = ${v}。`; last at [end] `答えは ${dp[0][N]}。k を試した回数は ${tries} 回 (全部試すと ${full} 回)。`
For length 2: lo = opt[i][j-1] = i + 1, hi = opt[i+1][j] = i + 1. full = Σ over intervals of (j - i - 1).
Result: dp[0][N].

## 愚直解
input: a. The plain O(N^3) interval DP over all k. Result: dp[0][N].
