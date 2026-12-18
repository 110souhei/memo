title: Berlekamp–Massey 法 (最短の線形漸化式)
lead: 先頭から 1 項ずつ見て、今の漸化式の予想とのずれ d を計算する。ずれがあれば、前にずれが出たときの漸化式を d に合わせて引いて直す。
source: Math/berlekamp-massey.hpp
complexity: O(N^2)

## 定義
数列 a_0, ..., a_{N−1} を満たす、長さ L が最小の線形漸化式 a_n = c_1 a_{n−1} + ... + c_L a_{n−L} (n ≥ L) を求める。DP の値を何項か計算して漸化式を見つけ、遠くの項を求めるのに使う。

項を先頭から見て、今の漸化式 C で a_n を予想し、ずれ d = a_n − (予想) を求める。d = 0 ならそのまま。d ≠ 0 なら、最後にずれが出たときの漸化式 B とそのずれ b を使い、C から (d / b) x^m B を引く (m はそのときからの距離)。これで a_n でのずれが消え、それより前の項は崩れない。2L ≤ n なら長さを n + 1 − L に伸ばし、B を元の C にする。漸化式の長さが L なら、2L 項あれば一意に決まる。割り算をするので素数で割った余りで計算する。このページは 7 で割った余り (実際は 998244353 など)。

## 疑似コード
init|C = 1 (長さ L = 0)、B = 1、b = 1、m = 1
disc|n = 0, 1, ...: ずれ d = a_n − (C による予想) を求める
ok|  d = 0 なら m を 1 増やすだけ
fix|  d ≠ 0: C ← C − (d / b) x^m B
grow|  さらに 2L ≤ n なら、L ← n + 1 − L、B ← 元の C、b ← d、m ← 1 (そうでなければ m を 1 増やす)
end|C が最短の漸化式

## 用語
線形漸化式: 各項が、直前の L 項の定数倍の和になっていること。L を漸化式の長さという。

## 凡例
cell cur: いま見ている項
cell active: ずれがあった項 / 書き換えた係数

## 問題
- [Library Checker - Find Linear Recurrence](https://judge.yosupo.jp/problem/find_linear_recurrence) このページと同じ問題 (998244353 で割った余り)
- [TDPC T - フィボナッチ](https://atcoder.jp/contests/tdpc/tasks/tdpc_fibonacci) 長さ K の漸化式の第 N 項を求める

## 実装
Input: Viz.parseArray(text, { min: 1, max: 8, lo: 0, hi: 6 }). parse returns the array. inputHelp: 数列を空白区切りで (8 項まで、7 で割った余りなので 0〜6)。
Presets: 基本の例 (1 1 2 3 5 1 6 0); 等比数列 (1 3 2 6 4 5 1 3); 長い漸化式 (0 0 0 1 0 0 0 1).
Random: 7 values: with probability 1/2 a random recurrence of length 2 (c1, c2, a0, a1 random 0..6) continued to 7 terms, otherwise 7 random values 0..6.
Arithmetic mod 7 (inverse by x^5). C(x) = 1 + C_1 x + ... + C_L x^L means a_n + C_1 a_{n-1} + ... + C_L a_{n-L} = 0, so c_j = -C_j. d = a_n + Σ_{j=1..L} C_j a_{n-j} (terms with n - j < 0 are skipped); the prediction is a_n - d. Show values in messages and tables as -3..3 (a value v > 3 is shown as v - 7); the result uses 0..6.
Views: table '数列 (7 で割った余り)' (head 0..N-1; rows a, 予想, ずれ d (null until computed); the current n 'cur' in row a; the cells of row ずれ d with d ≠ 0 'active'); table '漸化式' (head `c${j}` for j = 1..N; rows 'C (今)' = c_1..c_L of the current C (null beyond L) and 'B (前)' = the same form for B; the cells changed in this step 'active'); list '状態' (items `L = ${L}`, `m = ${m}`, `b = ${b}`).
Steps: first at [init] `C = 1 (漸化式の長さ 0) から始める。`; per n: d = 0 at [disc, ok] `n = ${n}: 予想 ${p}、実際 ${a}。ずれはない。`; d ≠ 0 and 2L > n at [disc, fix] `n = ${n}: 予想 ${p}、実際 ${a}。ずれ d = ${d}。C から (${d} / ${b}) x^${m} B を引く。長さは ${L} のまま。`; d ≠ 0 and 2L ≤ n at [disc, fix, grow] `n = ${n}: 予想 ${p}、実際 ${a}。ずれ d = ${d}。C から (${d} / ${b}) x^${m} B を引き、長さを ${newL} にする。`; last at [end] `最短の漸化式は ${expr} (長さ ${L})。` where expr is `a[n] = ` followed by the terms `${c}·a[n−${j}]` for the nonzero c_j (c shown as -3..3), joined with ' + ' (a negative term written as ` − ${-c}·a[n−${j}]`), or `a[n] = 0` when there is none.
Result: [c_1, ..., c_L] with values 0..6 (length L, zeros included).

## 愚直解
`(input, result)`: input is the array a (values mod 7). For L = 0, 1, 2, ...: enumerate every vector c in {0..6}^L and check a_i ≡ Σ_{j=1..L} c_j a_{i−j} (mod 7) for all L <= i < N; the first L that has a solution is the minimum length. result is valid when it is an array of integers 0..6 of exactly that minimum length that satisfies the recurrence. Return result if valid, else a string with the reason.
