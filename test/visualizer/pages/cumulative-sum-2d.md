title: 2 次元累積和
lead: 左上からの和を表に作っておき、どんな長方形の和も 4 つの値の足し引きだけで答える。
source: DataStructure/cumulative-sum-2d.hpp
complexity: 構築 O(HW), 1 回の質問 O(1)

## 定義
数の書かれた H × W の表に対して、長方形の範囲の和を何回も聞かれる問題を解く。

S[i][j] を、上から i 行・左から j 列の長方形の和とする (0 行や 0 列の和は 0)。S は左上から順に、すでに作った 3 つの値から計算できる。行 x1 以上 x2 未満・列 y1 以上 y2 未満の長方形の和は、大きい長方形から上と左のはみ出しを引き、2 回引いた左上の角を足し戻すと求まる。

## 疑似コード
init|S[0][j] ← 0, S[i][0] ← 0
build|i, j を 0 から順に:
build|    S[i+1][j+1] ← S[i][j+1] + S[i+1][j] - S[i][j] + A[i][j]
|
|長方形の和(x1, y1, x2, y2):
query|    S[x2][y2] - S[x1][y2] - S[x2][y1] + S[x1][y1] を返す

## 用語
包除原理: 重ねて数えた部分を引き、引きすぎた部分を足し戻す数え方。
半開区間: 行は x1 以上 x2 未満、列は y1 以上 y2 未満。右端と下端を含まないので、足し引きに 1 のずれが出ない。

## 凡例
cell cur: いま計算したマス
cell active: 足すマス
cell alt: 引くマス
cell range: 聞かれている長方形

## 問題
- [ABC106 D - AtCoder Express 2](https://atcoder.jp/contests/abc106/tasks/abc106_d) 区間を 2 次元の点と見る
- [ABC331 D - Tile Pattern](https://atcoder.jp/contests/abc331/tasks/abc331_d) くり返し模様の長方形の和
- [AOJ DSL_5_B - The Maximum Number of Overlaps](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DSL_5_B) 逆向きに使う (2 次元のいもす法)

## 実装
Input text: first line "H W" (1..6 each), then H lines with W integers (0..99), then queries 'sum x1 y1 x2 y2' (1..6). Write the parser in algo.js: Viz.fail('1 行目は「行数 列数」を 1〜6 の整数で書いてください'), Viz.fail(`${line} 行目には 0〜99 の整数を ${W} 個書いてください`), then Viz.parseQueries(rest, { forms: ['sum x1 y1 x2 y2'], maxQ: 6 }) for the remaining lines; check 0 <= x1 < x2 <= H and 0 <= y1 < y2 <= W else Viz.fail(`0 ≦ x1 < x2 ≦ ${H}, 0 ≦ y1 < y2 ≦ ${W} にしてください`). parse returns { h, w, a, queries }. inputHelp: 1 行目に「行数 列数」(6 まで)、続けて表、そのあとに「sum x1 y1 x2 y2」を 1 行ずつ (行は x1 以上 x2 未満、列は y1 以上 y2 未満)。
Presets: 基本の例 (4 5 / 3 1 4 1 5 / 9 2 6 5 3 / 5 8 9 7 9 / 3 2 3 8 4 / sum 1 1 3 4 / sum 0 0 2 2 / sum 2 3 4 5); 全部 1 の表 (3 4 / 1 1 1 1 / 1 1 1 1 / 1 1 1 1 / sum 0 1 3 3 / sum 1 0 2 4); 1 行だけ (1 6 / 2 7 1 8 2 8 / sum 0 2 1 5 / sum 0 0 1 6).
Random: 4 x 5 values 0..9, 3 queries.
Views: main table 'S (左上からの和)' (head = 0..W, rows i = 0..H; not computed cells null; building: the new cell 'cur', S[i][j+1] and S[i+1][j] 'active', S[i][j] 'alt'; query: S[x2][y2] and S[x1][y1] 'active', S[x1][y2] and S[x2][y1] 'alt'); table 'A' (head = 0..W-1, rows 0..H-1; building: A[i][j] 'cur'; query: the rectangle 'range'); list '答え' (state done).
Steps: first at [init] `0 行目と 0 列目は 0。`; per cell at [build] `S[i+1][j+1] = a + b - c + d = e。` (the four numbers; write a negative subtraction as it is); per query at [query] `行 x1〜x2-1、列 y1〜y2-1 の和: a - b - c + d = e。` (real numbers, inclusive ends in the text); last at [] `全部の質問に答えた。`
Result: the array of the answers.

## 愚直解
input: { h, w, a: matrix, queries: [{ kind: 'sum', args: [x1, y1, x2, y2] }] }. Result: for every query the sum of a[i][j] with x1 <= i < x2, y1 <= j < y2, by two loops.
