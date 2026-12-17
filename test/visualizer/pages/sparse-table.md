title: Sparse Table
lead: 長さが 2 のべき乗の区間の最小値を全部作っておき、どんな区間の最小値も 2 つを見るだけで答える。
source: DataStructure/sparse-table.hpp
complexity: 構築 O(N log N), 1 回の質問 O(1)

## 定義
値が変わらない数列に対して、区間 [l, r) の最小値を何回も聞かれる問題 (静的 RMQ) を解くデータ構造。

T[k][i] を、位置 i から始まる長さ 2^k の区間の最小値とする。長さ 2^k の区間は、長さ 2^(k-1) の区間 2 つを並べたものなので、短い方から順に作れる。質問の区間は、長さ 2^k の区間を左端と右端に合わせて 2 つ置けば、すき間なく覆える。重なっても、min は同じ値を 2 回使ってよいので正しい。

## 疑似コード
base|T[0][i] ← A[i]
build|k = 1, 2, ... の順に (2^k ≦ N):
cell|    T[k][i] ← min(T[k-1][i], T[k-1][i + 2^(k-1)])
|
|最小値([l, r)):
len|    k ← 2^k ≦ r - l となる最大の k
ans|    min(T[k][l], T[k][r - 2^k]) を返す

## 用語
冪等 (べきとう): 同じ値を 2 回まとめても変わらないこと (min(x, x) = x)。最小値・最大値・最大公約数は冪等、和は冪等ではない。
[l, r): l 以上 r 未満。右端を含まない。

## 凡例
cell cur: いま計算したマス
cell active: 計算に使った 2 つのマス
cell range: 聞かれている区間
cell done: 答えに使ったマス

## 問題
- [Library Checker - Static RMQ](https://judge.yosupo.jp/problem/staticrmq) そのまま
- [ABC189 C - Mandarin Orange](https://atcoder.jp/contests/abc189/tasks/abc189_c) 区間の最小値を使う (N が小さいので愚直でも解ける)

## 実装
Input: parseQueries forms ['min l r'], array { min 1, max 12, lo 0, hi 99 }, maxQ 8. Check 0 <= l < r <= N else Viz.fail(`0 ≦ l < r ≦ ${N} にしてください`). parse returns { a, queries }. inputHelp: 1 行目に数列 (12 個まで、0〜99)。2 行目から「min l r」を 1 行ずつ (A[l] から A[r-1] までの最小値)。
Presets: 基本の例 (5 3 8 6 2 7 4 9 1 5 / min 0 4 / min 2 9 / min 5 8 / min 3 4); 同じ値 (4 4 2 2 6 6 / min 0 6 / min 1 5 / min 4 6); 短い数列 (3 1 2 / min 0 2 / min 1 3 / min 0 3).
Random: 10 values 0..30, 4 queries.
Views: main table 'T[k][i] (位置 i から長さ 2^k の最小値)' (head = indices 0..N-1, one row per k with name `k = ${k} (長さ ${2 ** k})`, all rows exist from the beginning, not yet computed and impossible cells null; building: the new cell 'cur', its two sources 'active'; query: cells l..r-1 of row k = 0 'range', the two used cells 'done' (if it is in row 0 only 'done')); list '答え' (state done).
Steps: first at [base] `長さ 1 の区間の最小値は、数列そのもの。`; per computed cell at [build, cell] `T[k][i] = min(a, b) = c。区間 [i, j) の最小値。`; per query: at [len] `区間 [l, r) の長さは d。2^k = p が d 以下の最大なので、k = K。`; at [ans] `[l, l+p) の最小値 a と [r-p, r) の最小値 b から、答えは min(a, b) = c。`; last at [] `全部の質問に答えた。`
Result: the array of the answers.

## 愚直解
input: { a: integers, queries: [{ kind: 'min', args: [l, r] }] }. Result: the array of the minimum of a[l..r-1], by a loop.
