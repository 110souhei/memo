title: シュトラッセンの行列積
lead: 2 × 2 のブロックの掛け算を、8 回ではなく 7 回で済ませる。再帰すると、3 乗より速い行列積になる。
source: Math/strassen.hpp
complexity: O(N^2.81)

## 定義
N × N の行列の積 C = A B を求める。定義どおりに計算すると O(N^3) かかる。

A と B を縦横半分に分け、4 つのブロック A11, A12, A21, A22 とする。C の各ブロックを素直に計算すると、半分の大きさの積が 8 回要る。シュトラッセンは、ブロックの和と差をうまく作れば、7 回の積 M1〜M7 の足し引きだけで C の 4 ブロックが全部求まることを見つけた。

足し算は O(N^2) で済むので、掛け算が 1 回減る方が得になる。再帰すると、掛け算の回数は N が 2 倍になるごとに 7 倍で、O(N^(log2 7)) ≒ O(N^2.81) になる。小さい行列では素直な方法の方が速いので、ある大きさからは普通に掛ける。

## 疑似コード
split|A と B を 2 × 2 のブロックに分ける
m1|M1 = (A11 + A22)(B11 + B22)
m2|M2 = (A21 + A22) B11
m3|M3 = A11 (B12 − B22)
m4|M4 = A22 (B21 − B11)
m5|M5 = (A11 + A12) B22
m6|M6 = (A21 − A11)(B11 + B12)
m7|M7 = (A12 − A22)(B21 + B22)
c11|C11 = M1 + M4 − M5 + M7
c12|C12 = M3 + M5
c21|C21 = M2 + M4
c22|C22 = M1 − M2 + M3 + M6

## 用語
ブロック: 行列を長方形に区切った一部分。行列を 1 つの数のように扱える。

## 凡例
cell range: いま使うブロック
cell active: いま求めた値
cell done: 求まった C

## 問題
- [Library Checker - Matrix Product](https://judge.yosupo.jp/problem/matrix_product) そのまま解ける (N ≦ 1024)

## 実装
Input text: 2n lines with n integers each (n = 2 or 4, values -9..9): first the n rows of A, then the n rows of B. Write the parser yourself with Viz.fail: A と B を、どちらも 2 × 2 か 4 × 4 で書いてください (A の行、続けて B の行) / 値は -9〜9 の整数にしてください. parse returns { a, b } (arrays of rows). inputHelp: A の行に続けて B の行を書く。大きさは 2 × 2 か 4 × 4 (値は -9〜9)。
Presets: 2 × 2 (1 2 / 3 4 / 5 6 / 7 8); 4 × 4 (1 2 0 1 / 3 1 2 0 / 0 1 1 2 / 2 0 1 1 / 1 0 2 1 / 0 1 1 3 / 2 1 0 1 / 1 2 1 0); 負の数 (2 -1 / 0 3 / -4 1 / 5 -2).
Random: n = 4 with probability 1/2, else 2; values random -3..5.
h = n / 2. Only the first level of the recursion is shown; the products of the h x h blocks are computed directly.
Views: table 'A', table 'B' (n x n, head 0..n-1; the blocks used for the M of this step 'range'); table 'M1〜M7' (head M1..M7, h * h rows named `(${i}, ${j})`, null until computed; the column computed in this step 'active'; in the steps for C the columns used 'range'); table 'C' (n x n, null until computed; the block computed in this step 'active', earlier blocks 'done'; in the last step all 'done').
Steps: first at [split] `${n} × ${n} の行列を、${h} × ${h} のブロック 4 つに分ける。`; for M1..M7 at [m1] ... [m7] `M1 = (A11 + A22)(B11 + B22) を求める。${k} 回目の掛け算。` (with the formula of each M; k = 1..7); for the four blocks of C at [c11] ... [c22] `C11 = M1 + M4 − M5 + M7。足し引きだけで求まる。` (with the formula of each block); last at [] `掛け算 7 回で、積が求まった。素直な方法なら 8 回かかる。`
Never write -0 (use 0).
Result: the matrix C.

## 愚直解
input: { a, b }. Multiply the two matrices with the definition (three loops). Result: the product as an array of rows (no -0).
