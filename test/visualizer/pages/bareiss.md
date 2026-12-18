title: 整数だけで求める行列式 (Bareiss)
lead: 掃き出しで分数を出さず、最後まで整数のまま行列式を求める。割り算は、必ず割り切れる。
source: Math/bareiss.hpp
complexity: O(N^3)

## 定義
整数の N × N 行列の行列式を、余りではなく、整数の値そのものとして求める。

ふつうのガウスの消去法は、行を割るので分数か小数が出る。分母を払いながら消すと、今度は数の桁が 1 段ごとに 2 倍になってしまう。

Bareiss の方法は、k 段目の更新を (a[i][j] × a[k][k] − a[i][k] × a[k][j]) ÷ (1 つ前のピボット) とする。実は、k 段目の a[i][j] は、左上の k 行 k 列に i 行と j 列を加えた小さい行列の行列式 (小行列式) になっていて、この割り算はいつも割り切れる。値が小行列式のままなので、桁も増えすぎない。最後に右下に残った数が行列式になる。

ピボットが 0 のときは下の行と入れ替え、符号を反転する。

## 疑似コード
init|prev = 1、符号 = 1
pivot|k = 0, ..., N − 2 の順に: a[k][k] をピボットにする
swap|  0 なら下の行と入れ替え、符号を反転する。全部 0 なら行列式は 0
update|  右下の a[i][j] ← (a[i][j] × a[k][k] − a[i][k] × a[k][j]) ÷ prev
next|  prev = a[k][k] とする
end|符号 × a[N − 1][N − 1] が行列式

## 用語
小行列式: 行列から同じ本数の行と列を選んで作る、小さい行列の行列式。

## 凡例
cell active: いまのピボット
cell range: いま更新した成分
cell done: もう変わらない行
cell off: もう使わない成分

## 問題
- [Library Checker - Determinant of Matrix (Arbitrary Mod)](https://judge.yosupo.jp/problem/matrix_det_arbitrary_mod) 割り算を避けて行列式を求める、同じ目的の問題
- [Library Checker - Determinant of Matrix](https://judge.yosupo.jp/problem/matrix_det) 素数で割った余りなら、ふつうの消去法で解ける

## 実装
Input text: N lines with N integers each (2 <= N <= 5, values -9..9). Write the parser yourself with Viz.fail: 行列を N 行 N 列で書いてください (N は 2〜5) / 値は -9〜9 の整数にしてください. parse returns the array of rows. inputHelp: N × N の行列 (N は 2〜5、値は -9〜9 の整数)。
Presets: 基本の例 (2 3 1 / 4 1 5 / 3 2 6); 入れ替えが要る (0 2 1 3 / 1 0 4 2 / 3 1 0 5 / 2 2 1 1); 行列式が 0 (1 2 3 / 4 5 6 / 7 8 9); 大きめ (3 1 4 1 5 / 9 2 6 5 3 / 5 8 9 7 9 / 3 2 3 8 4 / 6 2 6 4 3).
Random: N random 3..4, values random -5..9.
Views: table '行列' (N x N, head 0..N-1; the pivot 'active'; in an update step the cells with i > k and j > k 'range'; rows above k 'done'; the cells below the pivots in the finished columns 'off'); list '1 つ前のピボット' (one item, prev); list '計算の例' (in an update step one line for the cell (N-1, N-1): `(${a} × ${p} − ${b} × ${c}) ÷ ${prev} = ${value}`, with negative numbers in round brackets; empty otherwise).
Steps: first at [init] `prev = 1 から始める。`; per k = 0..N-2: if the pivot is 0 and a row below has a nonzero number: at [pivot, swap] `${k} 行目のピボットが 0 なので、${r} 行目と入れ替える。符号が変わる。`; if the whole rest of the column is 0: at [pivot, swap] `列 ${k} の残りが全部 0。行列式は 0。` (stop, result 0); otherwise at [pivot] `${k} 行目のピボットは ${p}。`; then at [update] `右下の ${m * m} 個を更新した。どれも ${prev} でちょうど割り切れる。` (m = N - 1 - k) and at [next] `次は ${p} で割る。`; last at [end] `右下の数は ${v}、符号は ${正 or 負}。行列式は ${det}。`
The swap step replaces the pivot step (after the swap the message of the pivot step is not needed).
Result: the determinant (never -0).

## 愚直解
input: the array of rows. Compute the determinant with the sum over all permutations (sign times product). Result: the number (never -0).
