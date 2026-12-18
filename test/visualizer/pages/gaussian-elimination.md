title: ガウスの消去法 (連立一次方程式)
lead: 1 つの式を何倍かしてほかの式から引くことをくり返し、変数を 1 つずつ消して連立一次方程式を解く。
source: Math/gaussian-elimination.hpp
complexity: O(N^3)

## 定義
変数 x1, ..., xN についての一次方程式 N 個を並べた連立一次方程式を解く。係数と右辺を並べた表 (拡大係数行列) に対して、次の操作をしても解は変わらない。

行を入れ替える。1 つの行を 0 でない数で割る。1 つの行の何倍かを、ほかの行から引く。

列を左から順に見て、0 でないマス (ピボット) のある行を選び、ピボットが 1 になるように割る。そして、ほかの行からその列を消す。最後に各変数の値がそのまま右辺に残る。ピボットが見つからない列の変数は、自由に決められる。左辺が全部 0 なのに右辺が 0 でない行が残ったら、解はない。

## 疑似コード
start|row ← 0
col|列 c を左から順に:
find|    row 行目から下で、列 c が 0 でない行を探す
free|        なければ: 変数 x(c) は自由。次の列へ
swap|        あれば: row 行目と入れ替える
scale|    row 行目を、列 c のマスが 1 になるように割る
elim|    ほかの各行から、列 c が 0 になるように引く
next|    row ← row + 1
end|残った行を見て、解が 1 つか、ないか、無数にあるかを決める

## 用語
ピボット: その列の変数を消すために選んだ、0 でないマス。
ランク: ピボットの個数。意味のある式の本数を表す。
競プロでは: 分数の代わりに、素数で割った余りで計算することが多い。

## 凡例
cell cur: ピボット
cell active: ピボットの行
cell range: いま見ている列
cell done: 解

## 問題
- [Library Checker - System of Linear Equations](https://judge.yosupo.jp/problem/system_of_linear_equations) そのまま (余りで計算する)
- [Library Checker - Determinant of Matrix](https://judge.yosupo.jp/problem/matrix_det) 行列式も同じ方法で求まる
- [Library Checker - Rank of Matrix](https://judge.yosupo.jp/problem/matrix_rank) ランク

## 実装
Input text: first line N (1..4), then N lines with N + 1 integers -9..9 (coefficients and the right side). Write the parser in algo.js with Viz.fail: 1 行目に式の数 N (1〜4) を書いてください / ${line} 行目には -9〜9 の整数を ${N + 1} 個書いてください / 式は ${N} 行書いてください. parse returns { n, a } (a = matrix of n rows with n + 1 integers). inputHelp: 1 行目に式と変数の数 N (4 まで)、続けて 1 行に 1 つの式の係数と右辺を書く (-9〜9 の整数)。
Presets: 解が 1 つ (3 / 2 1 -1 8 / -3 -1 2 -9 / -2 1 2 -3); 入れ替えが要る (3 / 0 2 1 7 / 1 1 1 6 / 2 1 3 13); 解が無数 (3 / 1 2 1 4 / 2 4 3 9 / 3 6 4 13); 解がない (2 / 1 -2 3 / 2 -4 5).
Random: N = 3, all numbers -5..5.
Exact fractions: write helpers at the top of algo.js: a fraction is [p, q] with q > 0 and gcd 1; make(p, q), sub, mul, div, str (`3`, `-1/2`). The numbers stay below 2^53.
Views: main table '拡大係数行列' (head = x1..xN, '右辺'; rows named `式 ${i + 1}`, cells = str of the fraction; in the steps of column c: the cells of column c 'range', the pivot row 'active', the pivot cell 'active cur'); list '解' (empty until the end; for a unique solution items `x${i} = ${value}`, state done).
Steps: first at [start] `${n} 個の式を表にする。`; per column c (variable name x = `x${c + 1}`): if there is no pivot at [col, find, free] `${x} の列には、${row + 1} 行目から下に 0 でないマスがない。${x} は自由に決められる。`; else take the first row with a non-zero value; if it is not the row itself at [col, find, swap] `${x} の列で 0 でない式 ${r + 1} を選び、式 ${row + 1} と入れ替える。` (after the swap), else at [col, find] `${x} の列で、式 ${row + 1} のマス ${value} をピボットにする。`; if the pivot is not 1 at [scale] `式 ${row + 1} を ${value} で割り、ピボットを 1 にする。` (after it); at [elim, next] `ほかの式から ${x} を消す。` (after it, all rows at once; if all other cells of the column were already 0: `ほかの式には ${x} がないので、そのまま。`); if row = n stop the loop over the columns. Last at [end] `解は 1 つ: ${x1 = ... joined with ', '}。` or `左辺が 0 で右辺が 0 でない式が残ったので、解はない。` or `自由な変数があるので、解は無数にある。`
Result: { rank: number of pivots, kind: 'one' | 'none' | 'many', x: array of the strings str(value) if kind is 'one', else null }.

## 愚直解
input: { n, a } (n x (n + 1) integer matrix: coefficients and right side). Result: { rank, kind, x }. rank = rank of the n x n coefficient matrix = the largest k such that some k x k minor (choose k rows and k columns, determinant by Laplace expansion) is non-zero, 0 if all are 0; rankAll = the same for the n x (n + 1) matrix. kind = 'none' if rankAll > rank, 'one' if rank = n, else 'many'. x: only for 'one', by Cramer's rule x_i = det_i / det, as a reduced fraction string: `p` if the denominator is 1, else `p/q` with q > 0 (0 is written `0`, never `-0`); otherwise null.
