title: 3 次スプライン補間
lead: 点を全部通る、なめらかな曲線を引く。区間ごとに 3 次式を使い、つなぎ目の傾きと曲がり方をそろえる。
source: Math/cubic-spline.hpp
complexity: 構築 O(N)、1 点の値 O(log N)

## 定義
x が小さい順に並んだ N 個の点 (x_i, y_i) を全部通る、なめらかな曲線を求める。

全部の点を 1 本の多項式で通すと次数が高くなり、端の方で大きく波打つ (ルンゲ現象)。スプライン補間では、隣り合う 2 点の間ごとに別の 3 次式を使い、つなぎ目で値、傾き (1 階微分)、曲がり方 (2 階微分) が同じになるようにする。両端の 2 階微分は 0 とする (自然スプライン)。

各点での 2 階微分を m_i とする。3 次式の 2 階微分は 1 次式なので、区間の式は、両端の y と m だけで決まる。傾きがつながるという条件から、h_{i−1} m_{i−1} + 2 (h_{i−1} + h_i) m_i + h_i m_{i+1} = 6 (次の区間の平均の傾き − 前の区間の平均の傾き) となる (h は区間の幅)。

これは隣どうしの m だけが現れる三重対角の連立方程式なので、O(N) で解ける。

## 疑似コード
slope|区間ごとに、幅 h と平均の傾きを求める
system|中の点ごとに、m についての 1 次式を立てる (両端の m は 0)
down|上から順に、1 つ前の m を消す
up|下から順に、m を決める
curve|区間ごとに、両端の y と m から 3 次式を決めて曲線を引く

## 用語
補間: 与えられた点を通る関数を決めて、間の値を求めること。
2 階微分: 傾きの変わり方。曲線の曲がり方を表す。

## 凡例
point active: いま見ている点
edge alt: 点を結んだ折れ線
edge done: できた曲線
edge now: いま引いた区間の曲線
cell active: いま求めた値

## 問題
- [Library Checker - Polynomial Interpolation](https://judge.yosupo.jp/problem/polynomial_interpolation) 1 本の多項式で全部の点を通す問題。スプラインとは違い、次数が N − 1 になる

## 実装
Input text: 3..8 lines "x y" (integers, 0 <= x, y <= 40, x strictly increasing). Write the parser yourself with Viz.fail: 点を「x y」の形で 3〜8 行書いてください (0〜40 の整数) / x は小さい順に、全部違う値にしてください. parse returns [[x, y], ...]. inputHelp: 点「x y」を x の小さい順に 1 行ずつ (3〜8 個、0〜40 の整数)。
Presets: 基本の例 (2 8 / 9 24 / 16 12 / 24 30 / 33 18 / 38 26); 山が 1 つ (2 10 / 8 10 / 14 10 / 20 32 / 26 10 / 32 10 / 38 10); 3 点 (4 6 / 20 30 / 36 10).
Random: 6 points, x = 3 + 7 i + random(0..3), y random 5..35.
For the points 0..n-1: h[i] = x[i+1] - x[i], s[i] = (y[i+1] - y[i]) / h[i] (i = 0..n-2). For i = 1..n-2: h[i-1] m[i-1] + 2 (h[i-1] + h[i]) m[i] + h[i] m[i+1] = 6 (s[i] - s[i-1]), m[0] = m[n-1] = 0. Thomas algorithm: eliminate downwards (store c' and d'), then upwards. On the interval i with a = x[i+1] - t, b = t - x[i]: S(t) = (m[i] a^3 + m[i+1] b^3) / (6 h) + (y[i] / h - m[i] h / 6) a + (y[i+1] / h - m[i+1] h / 6) b.
Number format fmt(v): at most 3 decimals without trailing zeros, never '-0'.
Views: plane '点と曲線' (fitLines: true; points: all points with label = the index, the one(s) of this step 'active'; lines: the polyline through the points 'alt' in all steps; the curve pieces drawn so far as 16 short segments per interval 'done', the new one 'now'); table '区間' (head ['h', '平均の傾き'], rows `${i}-${i+1}`, fmt; in the slope step all 'active'); table '連立方程式' (head ['前の m', '自分の m', '次の m', '右辺', "c'", "d'", 'm'], one row per point 0..n-1; the coefficients of the rows 1..n-2 from the system step on, m of both ends 0, other cells null until known; the values computed in this step 'active').
Steps: first at [slope] `区間ごとに、幅と平均の傾きを求める。`; at [system] `中の ${n - 2} 個の点で、傾きがつながる条件を式にする。両端の m は 0。`; per i = 1..n-2 at [down] `点 ${i} の式から、1 つ前の m を消す。` (for i = 1: `点 1 の式を ${fmt(diag)} で割る。`); per i = n-2..1 at [up] `点 ${i} の 2 階微分は ${fmt(m)}。`; per interval at [curve] `点 ${i} と点 ${i + 1} の間の 3 次式が決まった。`
Result: the array m of n numbers (not rounded).

## 愚直解
input: the array of points [x, y], module.exports = (input, result). Solve the full linear system for m[0..n-1] (m[0] = 0, m[n-1] = 0 and for the inner points h[i-1] m[i-1] + 2 (h[i-1] + h[i]) m[i] + h[i] m[i+1] = 6 (s[i] - s[i-1]) with h and s the widths and the mean slopes) by Gaussian elimination with partial pivoting. If every number of result differs by at most 1e-6 return result, otherwise return the solution.
