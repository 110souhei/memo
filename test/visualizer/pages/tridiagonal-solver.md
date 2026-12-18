title: 三重対角の連立方程式 (トーマス法)
lead: 隣どうしの変数だけがつながる連立方程式を、行って戻るだけの O(N) で解く。
source: Math/tridiagonal-solver.hpp
complexity: O(N)

## 定義
i 行目が a_i x_{i−1} + b_i x_i + c_i x_{i+1} = d_i という形の連立方程式を解く。係数の行列は、対角線とその両隣だけに 0 でない数がある。

ふつうのガウスの消去法は O(N^3) かかるが、この形では、1 行につき真下の 1 行だけから変数を消せばよく、新しい 0 でない成分もできない。

上から順に消していくと、どの行も x_i + c'_i x_{i+1} = d'_i という形になる。1 つ上の行の x_{i−1} = d'_{i−1} − c'_{i−1} x_i を代入すると、c'_i と d'_i が、1 つ上の行の値だけで求まる。最後の行では x_N がそのまま決まり、あとは下から順に代入していく。

すごろくの期待値のように、隣のマスとだけ関係する式や、スプライン曲線、熱の伝わり方の計算に現れる。途中で割る数が 0 になると使えないが、対角成分の絶対値が両隣の絶対値の和より大きければ、必ずうまくいく。

## 疑似コード
first|c'_1 = c_1 / b_1、d'_1 = d_1 / b_1
down|i = 2, ..., N の順に: w = b_i − a_i c'_{i−1}
ratio|  c'_i = c_i / w、d'_i = (d_i − a_i d'_{i−1}) / w
last|x_N = d'_N
up|i = N − 1, ..., 1 の順に: x_i = d'_i − c'_i x_{i+1}

## 用語
三重対角行列: 対角線と、その 1 つ上と 1 つ下だけに 0 でない数がある行列。

## 凡例
cell active: いま求めた値
cell range: 計算に使う値
cell done: 決まった答え

## 問題
- [Library Checker - System of Linear Equations](https://judge.yosupo.jp/problem/system_of_linear_equations) 一般の形の連立方程式。こちらは O(N^3) の消去法で解く

## 実装
Input text: N lines "a b c d" (2 <= N <= 8, integers -20..20); a of the first line and c of the last line must be 0. Write the parser yourself with Viz.fail: 1 行に「a b c d」を書いてください (2〜8 行、-20〜20 の整数) / 最初の行の a と最後の行の c は 0 にしてください / どの行も |b| が |a| + |c| より大きくなるようにしてください. parse returns [[a, b, c, d], ...]. inputHelp: 1 行に 1 つの式を「a b c d」で書く (2〜8 行)。a は 1 つ前、b は自分、c は 1 つ後の変数の係数、d は右辺。|b| は |a| + |c| より大きくする。
Presets: 基本の例 (0 4 1 6 / 1 4 1 12 / 1 4 1 18 / 1 4 0 19); 負の係数 (0 3 -1 2 / -1 3 -1 1 / -1 3 -1 1 / -1 3 -1 1 / -1 3 0 2); 長い (0 5 2 7 / 1 6 -2 3 / 2 7 3 -4 / -1 4 1 9 / 3 8 2 0 / 1 5 -3 12 / 2 6 1 5 / -2 7 0 8).
Random: N random 4..7, a and c random -3..3, b random |a| + |c| + 1..4 (with a random sign), d random -15..15.
Number format fmt(v): at most 3 decimals without trailing zeros, never '-0'.
Views: table '係数' (head 1..N, rows a, b, c, d; in a down step the column i 'range'); table '計算した値' (head 1..N, rows "c'", "d'" and 'x', null until computed; the values computed in this step 'active', the values of the column i-1 (down) or i+1 (up: x, together with c' and d' of the column i) 'range', finished x 'done'); list '残った式' (in the down steps the equation of the current row: `x${i} + ${c'} x${i + 1} = ${d'}`, for the last row `x${N} = ${d'}`; vertical, all the rows so far; write + (−0.5) for negative numbers).
Steps: at [first] `1 行目を ${b} で割る。`; per i = 2..N at [down, ratio] `${i} 行目から x${i - 1} を消す。w = ${fmt(w)} で割る。`; at [last] `x${N} = ${fmt(x)} が決まった。`; per i = N-1..1 at [up] `x${i} = ${fmt(d')} − ${fmt(c')} × ${fmt(x)} = ${fmt(value)}。` (negative numbers after − or × in round brackets).
Result: the array x of N numbers (not rounded).

## 愚直解
input: the array of rows [a, b, c, d], module.exports = (input, result). Check the result by substitution: result must be an array of N finite numbers and for every row |a x_{i-1} + b x_i + c x_{i+1} - d| <= 1e-6. Return result if this holds, otherwise solve the system with Gaussian elimination with partial pivoting on the full matrix and return that solution.
