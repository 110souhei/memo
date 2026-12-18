title: ラグランジュ補間
lead: 点 (x_i, y_i) を通る多項式を、「x_i で 1、ほかの点で 0」になる基底 L_i(x) を使って Σ y_i L_i(x) と表す。
source: Math/lagrange-interpolation.hpp
complexity: O(N^2) (x が 0, 1, ..., N のときは O(N))

## 定義
x 座標が相異なる N 点 (x_i, y_i) を通る N − 1 次以下の多項式 P はただ 1 つ。P の別の点 X での値を求める。

L_i(x) = Π_{j ≠ i} (x − x_j) / (x_i − x_j) とすると、L_i(x_i) = 1 で、ほかの点 x_j では 0 になる。よって P(x) = Σ y_i L_i(x) は全部の点を通る。X を代入すると、1 項あたり O(N)、全体で O(N^2)。x が 0, 1, ..., N のように並んでいれば、分母が階乗になり、分子も前後からの積で求まるので O(N)。答えが n の多項式になる数え上げで、小さい n の値から大きい n の値を求めるのに使う。

## 疑似コード
basis|各 i について L_i(X) = Π_{j ≠ i} (X − x_j) / (x_i − x_j) を求める
sum|  答えに y_i × L_i(X) を足す
end|P(X) = Σ y_i L_i(X)

## 用語
基底: L_i(x) のように、1 つの点だけで 1 になり、ほかの点で 0 になる多項式。

## 凡例
point done: 与えられた点
point cur: いまの項の点 (x_i, y_i)
point active: 求める点 (X, P(X))
edge use: 足し終えた項までの和のグラフ
edge alt: いまの項 y_i L_i(x) のグラフ
cell active: いまの項

## 問題
- [ABC208 F - Cumulative Sum](https://atcoder.jp/contests/abc208/tasks/abc208_f) 答えが n の多項式になるので、小さい n で求めて補間する
- [ARC033 D - 見たことのない多項式](https://atcoder.jp/contests/arc033/tasks/arc033_4) x = 0, 1, ..., N の値から x = T の値を求める
- [ABC137 F - Polynomial Construction](https://atcoder.jp/contests/abc137/tasks/abc137_f) 係数を求める (p で割った余り)

## 実装
Input text: the first line is X (-6..6), then 2..5 lines "x y" (-5 <= x <= 5, distinct, -9 <= y <= 9). Write the parser yourself with Viz.fail: 1 行目に X を書いてください (-6〜6) / 点は「x y」の形で 2〜5 行書いてください / x は -5〜5、y は -9〜9 にしてください / x が同じ点は 1 つにしてください. parse returns { X, points: [[x, y], ...] }. inputHelp: 1 行目に値を求める X、続けて点「x y」を 1 行ずつ (2〜5 個、x は相異なる)。
Presets: 基本の例 (4 / -2 3 / 0 -1 / 1 2 / 3 1); 直線 (5 / 0 1 / 2 5); 2 次式 (-3 / -1 1 / 0 0 / 1 1).
Random: X random -6..6, 4 points with distinct random x in -4..4 and y in -6..6.
Exact arithmetic with reduced fractions (numerator, denominator; small numbers). Show a fraction as an integer or `${p}/${q}` (sign in front).
Curves: sample x over [min(all x_i, X) - 1, max(all x_i, X) + 1] at 80 points (floating point); draw consecutive samples as line segments. Do not set fitLines (the box fits the points; curves leaving it are cut off).
Views: plane '点と多項式' (points: the given points 'done' with label `(${x}, ${y})`, the point of the current term also 'cur'; from the last step on the point (X, P(X)) 'active' with label `P(${X})`; lines: the curve of the sum of the finished terms 'use' (from the first term on, including the current term), and in a term step the curve of the current term y_i L_i(x) 'alt'); table '各項' (head = i (0..N-1); rows x_i, y_i, L_i(X) (null until computed), y_i L_i(X) (null until computed); the column of the current i 'active'); list 'P(X)' (one item: the running sum, null before the first term).
Steps: first at [] `${N} 点を通る多項式 P の、x = ${X} での値を求める。`; per i at [basis, sum] `項 ${i}: L_${i}(x) は x = ${xi} で 1、ほかの点で 0。L_${i}(${X}) = ${l}、y_${i} × L_${i}(${X}) = ${t}。和は ${s}。`; last at [end] `P(${X}) = ${s}。`
Result: P(X) as the fraction string ('3', '-7/2').

## 愚直解
input: { X, points }. Solve the Vandermonde system Σ_k c_k x_i^k = y_i for the coefficients with Gaussian elimination over exact fractions (BigInt numerators and denominators), then evaluate at X. Result: the reduced fraction string: an integer like '-3', or 'p/q' with q > 1 and the sign in front ('-7/2').
