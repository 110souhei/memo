title: 線形計画法 (単体法)
lead: 1 次式の条件の中で、1 次式を最大にする。条件が作る多角形の頂点を、値がよくなる方へたどっていく。
source: Math/simplex.hpp
complexity: 1 回の移動が O(N M) (移動の回数は、最悪では指数的だが、実際には少ない)

## 定義
線形計画問題は、A x ≤ b と x ≥ 0 を満たす x の中で、c1 x1 + c2 x2 + … を最大にする問題である。条件を満たす範囲は凸多角形 (変数が多ければ凸多面体) になり、最大値があるなら、必ずどれかの頂点で取れる。

条件ごとに余り (スラック変数) s ≥ 0 を足して、等式 A x + s = b に直す。変数を「基底」(値を持てる変数) と「非基底」(0 に固定する変数) に分けると、分け方 1 つが頂点 1 つに対応する。

単体法は、頂点から隣の頂点へ移る。0 から増やすと目的の値がよくなる非基底の変数を 1 つ選び、どれかの基底の変数が 0 になるまで増やす。この 2 つを入れ替える操作をピボットと呼ぶ。よくなる変数がなくなれば最大で、いくら増やしても止まらなければ、最大値はない (非有界)。

ここでは b ≥ 0 で、原点から始められるものだけを扱う。ライブラリは b が負のときも、補助の変数を使って最初の頂点を見つけてから同じことをする。

## 疑似コード
init|全部の x を 0 とし、スラック変数を基底にする (原点から始める)
enter|目的の行の係数が負の列があれば、一番小さい列の変数を増やす
leave|  (右辺) ÷ (その列の正の係数) が一番小さい行の変数が、先に 0 になる
unbounded|  正の係数がなければ、いくらでも大きくできる (非有界)
pivot|  その 2 つの変数を入れ替え、表を掃き出す
end|負の列がなければ、いまの頂点が最大

## 用語
スラック変数: 不等式の両辺の差。0 なら、条件の境界の上にいる。
ピボット: 基底の変数と非基底の変数を 1 つずつ入れ替える操作。

## 凡例
point active: いまの頂点
point done: 通った頂点
polygon range: 条件を満たす範囲
edge alt: 条件の境界
edge now: いまの移動
cell cur: 増やす変数の列
cell range: 先に 0 になる行
cell active: ピボットの成分

## 問題
- [ABC224 H - Security Camera 2](https://atcoder.jp/contests/abc224/tasks/abc224_h) 最小化の問題を、双対をとって最大化に直すと、原点から始められる

## 実装
Only two variables x and y. Input text: the first line "c1 c2" (integers -9..9), then 1..5 lines "a1 a2 b" (a1, a2 integers -9..9, not both 0, b an integer 0..90): a1 x + a2 y <= b; x >= 0 and y >= 0 always hold. Write the parser yourself with Viz.fail: 1 行目に「c1 c2」を書いてください (-9〜9 の整数) / 条件は「a1 a2 b」の形で 1〜5 行書いてください / a1 と a2 は -9〜9 で、どちらかは 0 以外にしてください / b は 0〜90 にしてください. parse returns { c: [c1, c2], rows: [[a1, a2, b], ...] }. inputHelp: 1 行目に最大にする式の係数「c1 c2」、続けて条件 a1 x + a2 y ≤ b を「a1 a2 b」で 1 行ずつ (5 行まで)。x ≥ 0、y ≥ 0 はいつも付く。
Presets: 基本の例 (3 2 / 1 1 8 / 2 1 12 / 1 3 18); 頂点を何回も通る (2 5 / 1 0 8 / 1 1 11 / 1 3 25 / -1 2 12); 非有界 (1 1 / -1 1 4 / 1 -2 6); 原点が最大 (-1 -2 / 1 1 9 / 2 1 14).
Random: c random 1..6 each, 4 rows with a1, a2 random 1..6 and b random 12..60.
Tableau in the standard dense form with all columns: columns x, y, s1..sm, 右辺; rows = basis variables (at first s1..sm with the coefficients and b) and the last row '目的' with -c1, -c2, 0, ..., 0 (it holds the value in 右辺). Entering = the column with the smallest (most negative) value in the 目的 row, ties: the smaller index; stop if the smallest is >= -1e-9. Leaving = the smallest ratio among the rows with a coefficient > 1e-9, ties: the smaller variable index. Pivot = divide the row by the pivot, subtract multiples from all other rows; clean |v| < 1e-9 to 0.
Number format fmt(v): at most 2 decimals without trailing zeros, never '-0'.
Feasible region: clip the square [0, L] x [0, L] with all half planes a1 x + a2 y <= b (Sutherland-Hodgman), L = 1.15 * the largest coordinate among all feasible intersection points of two boundary lines (including the axes), at least 4.
Views: plane '条件を満たす範囲' (polygons: the region 'range'; lines: the boundary line of every condition as 'alt', from border to border of the square; the last move from the old vertex to the new one as 'now' in the pivot step; points: the visited vertices 'done' and the current one 'active' with label `(${x}, ${y})`); table '単体表' (head ['x', 'y', 's1', ..., '右辺'], rows named by the basis variables and '目的', cells fmt; in enter / leave steps the entering column 'cur', in the leave step the leaving row 'range' and the pivot cell 'active'); list '目的の値' (fmt of the value at every visited vertex).
Steps: first at [init] `原点から始める。目的の値は 0。`; per round: at [enter] `目的の行で一番小さいのは ${name} の列の ${v}。${name} を増やすと値がよくなる。`; then at [leave] `比が一番小さいのは ${row name} の行で ${ratio}。${row name} が先に 0 になる。` then at [pivot] `${name} と ${row name} を入れ替えた。(${x}, ${y}) に移り、目的の値は ${value}。`; if there is no positive coefficient: at [unbounded] `${name} の列に正の係数がない。いくらでも大きくできるので、最大値はない。` (stop); last at [end] `目的の行に負の数がない。最大値は ${value}。`
Result: the maximum as a number, or null if it is unbounded.

## 愚直解
input: { c: [c1, c2], rows: [[a1, a2, b], ...] }, module.exports = (input, result). Take all conditions with x >= 0 (as -x <= 0) and y >= 0 (as -y <= 0). Candidates: all intersection points of two boundary lines that satisfy all conditions with tolerance 1e-7; best = the maximum of c·p. Unbounded test: add the condition x + y <= 100000 and compute the best again in the same way; if it is larger than best + 1e-3 the problem is unbounded. If unbounded the expected value is null, otherwise best. If result and the expected value agree (both null, or the difference at most 1e-6) return result, otherwise return the expected value.
