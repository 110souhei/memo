title: F2 の連立方程式 (ビット行列の掃き出し)
lead: 0 と 1 だけの世界 (足し算が XOR) の連立方程式を、行どうしの XOR で解く。64 列をまとめて 1 回で計算できる。
source: Math/bit-matrix.hpp
complexity: O(N M^2 / 64)

## 定義
F2 は 0 と 1 だけの数の世界で、足し算は XOR、掛け算は AND になる。F2 の連立方程式 A x = b を解く。スイッチを押すと決まったランプが反転するパズル (ライツアウト) は、この形になる。

解き方はガウスの消去法と同じ。列ごとに、その列が 1 の行 (ピボット) を選び、ほかの行のうちその列が 1 のもの全部に、ピボットの行を XOR する。F2 では 1 + 1 = 0 なので、割り算も符号も要らない。

行を 64 ビットの整数に詰めておけば、行どうしの XOR が 64 列分まとめて 1 回の命令で済む。終わったとき、左側が全部 0 なのに右辺が 1 の行があれば解はない。ピボットのない列の変数は自由に決めてよい (ここでは 0 とする)。

## 疑似コード
find|列 c ごとに: まだ使っていない行から、列 c が 1 の行を探す
none|  なければ、変数 c は自由 (次の列へ)
swap|  見つけた行を、使っていない行の一番上に入れ替える
xor|  ほかの行で列 c が 1 のもの全部に、その行を XOR する
check|左側が全部 0 で、右辺が 1 の行があれば解なし
end|ピボットの行の右辺が、その変数の値になる

## 用語
XOR: 2 つのビットが違えば 1、同じなら 0。
ピボット: 列を消すのに使う行。

## 凡例
cell active: ピボットの行
cell cur: いま調べる列
cell done: 決まったピボットの 1
cell range: いま XOR した行

## 問題
- [Library Checker - System of Linear Equations (Mod 2)](https://judge.yosupo.jp/problem/system_of_linear_equations_mod_2) そのまま解ける
- [ABC366 G - XOR Neighbors](https://atcoder.jp/contests/abc366/tasks/abc366_g) 頂点の値をビットごとに、F2 の連立方程式で求める
- [ABC276 Ex - Construct a Matrix](https://atcoder.jp/contests/abc276/tasks/abc276_h) 条件を F2 の連立方程式に直す

## 実装
Input text: 1..7 lines, each "row rhs": a string of M characters 0/1 (1 <= M <= 8, the same M in every line), a space, then 0 or 1. Write the parser yourself with Viz.fail: 各行に、0 と 1 の列 (1〜8 文字) と右辺 (0 か 1) を空白で区切って書いてください / 行は 1〜7 行にしてください / どの行も同じ長さにしてください. parse returns { a: [[0, 1, ...], ...], b: [0, 1, ...] }. inputHelp: 1 行に 1 つの式を、係数 (0 と 1 の列、8 文字まで) と右辺 (0 か 1) で書く (7 行まで)。
Presets: 基本の例 (1100 1 / 1110 0 / 0111 1 / 0011 0); 解がない (110 1 / 011 0 / 101 0); 自由な変数がある (11010 1 / 01101 0 / 10111 1); ライツアウト (11010 1 / 11101 0 / 01110 1 / 10111 0 / 01011 1).
Random: 5 rows, 5 columns, random bits; rhs random.
Elimination: top = 0; for every column c: r = the first row >= top with a 1 in column c; if none, continue; swap rows r and top; XOR the row top into every other row (above and below) with a 1 in column c; pivot[top] = c; top++.
Views: table '行列' (head 0..M-1 and '右辺'; rows `${i} 行目`; in a find / none / swap / xor step all cells of column c 'cur' (added); after the swap until the end of the column the row top 'active'; in the xor step the changed rows 'range'; the pivot 1 of every finished column 'done'); list '解' (empty until the last step, then the items `x${c} = ${value}`, free variables 0; `解なし` if there is none).
Steps: per column: if there is no row: at [find, none] `列 ${c}: 使っていない行に 1 がない。x${c} は自由に決めてよい。`; otherwise at [find, swap] `列 ${c}: ${r} 行目が 1。` followed by `${top} 行目と入れ替える。` if r != top, or `入れ替えなくてよい。`, then at [xor] `${top} 行目を ${changed rows joined with ', '} 行目に XOR する。` (no changed rows: `ほかの行の列 ${c} は全部 0 なので、何もしない。`); last at [check, end] `左側が全部 0 で右辺が 1 の行がある。解はない。` or `解は ${x values joined with ', '}。` followed by `自由な変数は 0 にした。` if there is one.
Result: the array x of 0/1 values, or null if there is no solution.

## 愚直解
input: { a, b }, module.exports = (input, result). Try all 2^M vectors x. If no x satisfies all the equations, the result must be null; otherwise result must be an array of length M of 0/1 values that satisfies every equation (XOR of a[i][j] & x[j] = b[i]). Return result if it is right, otherwise a string with the reason.
