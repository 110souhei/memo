title: LU 分解
lead: 行列を、下三角 L と上三角 U の積に直しておくと、右辺が変わるたびに O(N^2) で連立方程式が解ける。
source: Math/lu-decomposition.hpp
complexity: 分解 O(N^3)、右辺 1 つにつき O(N^2)

## 定義
正方行列 A を、行の入れ替え P を使って P A = L U と分解する。L は対角成分が 1 の下三角行列、U は上三角行列。

ガウスの消去法で「i 行目から k 行目の何倍を引いたか」を L に書いておくと、残った行列が U になる。消去の手順を、そのまま記録したものといえる。誤差を小さくするため、各列で絶対値が一番大きい行をピボットに選ぶ (部分ピボット選択)。

A x = b を解くときは、P b を並べ替えた右辺とし、まず L y = P b を上の行から順に、次に U x = y を下の行から順に解く。三角行列なので、1 行に 1 つずつ値が決まる。行列式は、U の対角成分の積に、入れ替えの回数の符号を付けたものになる。

## 疑似コード
pivot|列 k ごとに: k 行目より下で、絶対値が一番大きい行を選び、入れ替える
elim|  下の行 i ごとに: 倍率 = a[i][k] ÷ a[k][k] を L に書き、k 行目の倍率倍を引く
forward|L y = P b を、上の行から順に解く
back|U x = y を、下の行から順に解く

## 用語
下三角行列: 対角より上が全部 0 の行列。
上三角行列: 対角より下が全部 0 の行列。

## 凡例
cell active: ピボット / いま決まった値
cell range: いま引き算した行
cell cur: いま書いた倍率
cell done: 決まった値

## 問題
- [Library Checker - System of Linear Equations](https://judge.yosupo.jp/problem/system_of_linear_equations) 素数で割った余りでの連立方程式
- [Library Checker - Determinant of Matrix](https://judge.yosupo.jp/problem/matrix_det) 行列式は、U の対角成分の積と符号で求まる

## 実装
Input text: N lines with N + 1 integers each (2 <= N <= 4, values of A -20..20, of b -99..99): a row of A and then the number of b. Write the parser yourself with Viz.fail: 各行に、A の行と右辺を続けて書いてください (N 行、N + 1 個ずつ、N は 2〜4) / A の値は -20〜20、右辺は -99〜99 の整数にしてください / 行列式が 0 でない行列にしてください (check with an exact integer determinant). parse returns { a, b }. inputHelp: 1 行に A の行と右辺を続けて書く (N は 2〜4、A の値は -20〜20、右辺は -99〜99)。行列式が 0 でないものにする。
Presets: 基本の例 (2 1 1 7 / 4 3 3 19 / 8 7 9 49); 入れ替えが要る (0 2 1 8 / 1 1 1 6 / 3 1 2 11); 4 元 (4 -2 1 3 12 / 2 5 -1 0 7 / 1 1 6 -2 11 / 3 0 2 7 23).
Random: N = 3, entries random -5..9, the right side random -9..20, retry until the determinant is not 0.
The elimination works on A only; perm[] records the rows. U overwrites the upper part, the factors go to L.
Number format fmt(v): at most 3 decimals without trailing zeros, never '-0'.
Views: table 'L' (N x N, 1 on the diagonal, 0 above it, null below until the factor is known; swapped together with the rows), table 'U (途中)' (N x N; the pivot 'active', in an elim step the rows i > k 'range', in the same step the new factors of L 'cur'), table '右辺と答え' (head ['行', 'P b', 'y', 'x'], N rows named 0..N-1: 行 = the original row number perm[i], P b = b[perm[i]]; y and x null until computed; the value computed in this step 'active', earlier y and x 'done'). In a forward step the row i of L 'range', in a back step the row i of U 'range'.
Steps: first at [] `U を A、L を単位行列から始める。`; per k = 0..N-1: at [pivot] `列 ${k}: 絶対値が一番大きいのは ${r} 行目の ${v}。` followed by `${k} 行目と入れ替える。` if r != k, or `入れ替えなくてよい。`; if k < N - 1: at [elim] `下の行から ${k} 行目の ${factors joined with ' 倍、'} 倍を引き、倍率を L に書く。`; per i = 0..N-1 at [forward] `${i} 行目: y の ${i} 番目は ${fmt(y)}。`; per i = N-1..0 at [back] `${i} 行目: x の ${i} 番目は ${fmt(x)}。`
Result: the array x of N numbers (not rounded).

## 愚直解
input: { a, b }, module.exports = (input, result). Solve with Cramer's rule: exact integer determinants (cofactor expansion) of a and of a with the column j replaced by b. If every result[j] differs from the quotient by at most 1e-6 return result, otherwise return the array of the quotients.
