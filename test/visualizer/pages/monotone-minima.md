title: Monotone Minima
lead: 各行の最小値の位置が、下の行ほど右にある行列では、真ん中の行の最小値を求めて上下に分けると、全部の行の最小値が O((N + M) log N) で求まる。
source: Misc/monotone-minima.hpp
category: DP
complexity: O((N + M) log N)

## 定義
N × M の行列 A で、各行の最小値の位置 (同じ値ならいちばん左) を argmin(i) とする。argmin(0) ≤ argmin(1) ≤ ... が成り立つ行列を monotone という。A[i][j] = (p_i - q_j)² + w_j (p と q は小さい順) のように、Monge な行列は monotone になる。

真ん中の行 m の最小値の位置 k を、列を全部見て求める。すると上の行の最小値は列 k より左、下の行は列 k より右にしかない。上下を同じように分けていくと、各段で見るマスは合わせて O(N + M) 個、段の数は O(log N) なので、全部で O((N + M) log N) になる。

## 疑似コード
solve|solve(行 [t, b), 列 [l, r]): 行が空なら終わり
mid|    真ん中の行 m の最小値の位置 k を、列 l〜r だけ調べて求める (同じ値なら左)
up|    上の行は solve(行 [t, m), 列 [l, k])
down|    下の行は solve(行 [m + 1, b), 列 [k, r])

## 用語
argmin(i): 行 i の最小値の位置 (同じ値ならいちばん左)。

## 凡例
cell range: いま調べている列
cell cur: いま見つけた最小値
cell done: 最小値が決まった行のその位置

## 問題
- [Library Checker - Min Plus Convolution (Convex and Arbitrary)](https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary) 行 k・列 j の要素を a[k - j] + b[j] にする
- [EDPC Z - Frog 3](https://atcoder.jp/contests/dp/tasks/dp_z) Monge な DP を monotone minima で速くする
- [ABC355 G - Baseball](https://atcoder.jp/contests/abc355/tasks/abc355_g) Monge な費用で K 本の辺の最短路

## 実装
Input text: three non-blank lines: p (1..8 integers 0..20, non-decreasing), q (1..10 integers 0..20, non-decreasing), w (the same length as q, integers 0..30). Write the parser yourself with Viz.fail: 3 行 (p、q、w) を書いてください / p と q は小さい順に並べてください / w は q と同じ個数にしてください / p と q は 0〜20、w は 0〜30 にしてください. A[i][j] = (p_i - q_j)^2 + w_j. parse returns { p, q, w }. inputHelp: 1 行目に p (行、8 個まで)、2 行目に q (列、10 個まで)、3 行目に w (列ごとの重み)。A[i][j] = (p_i - q_j)² + w_j。p と q は小さい順。
Presets: 基本の例 (1 4 6 9 12 15 / 0 3 5 8 10 13 16 / 4 1 6 0 5 2 7); 全部同じ重み (0 2 4 6 8 / 1 3 5 7 9 / 0 0 0 0 0); 重みが偏る (2 5 8 11 / 0 4 8 12 16 / 30 0 30 0 30).
Random: p = 6 sorted values 0..20, q = 8 sorted values 0..20, w = 8 values 0..15.
Views: main table 'A[i][j] = (p_i - q_j)² + w_j' (head `q = ${q_j}`, rows `p = ${p_i}`; in the step of a call the cells l..r of row m 'range' and the minimum 'cur'; the argmin cells of finished rows 'done'); list '各行の最小値の位置' (argmin per row, null if unknown); list '調べたマス' (one item: count so far).
Steps: first at [] `行 0〜${N - 1} の最小値の位置を求める。`; per call (recursive: the call itself, then the upper half, then the lower half) at [solve, mid, up, down] `行 ${t}〜${b - 1} を列 ${l}〜${r} で調べる。真ん中の行 ${m} の最小は列 ${k} (${v})。上は列 ${l}〜${k}、下は列 ${k}〜${r} だけ調べればよい。`; last at [] `調べたマスは ${cnt} 個 (全部なら ${N * M} 個)。`
Result: the array of argmin per row.

## 愚直解
input: { p, q, w }. For each row the leftmost j with the minimum (p_i - q_j)^2 + w_j. Result: the array.
