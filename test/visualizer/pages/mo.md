title: Mo のアルゴリズム
lead: 区間の質問をうまい順番に並べ替え、区間の端を 1 つずつ動かして、前の答えを使い回す。
source: Misc/mo.hpp
complexity: O(N √Q) 回の追加・削除

## 定義
変わらない数列に対して、区間 [l, r) についての質問がたくさんあり、全部を先に読んでおけるとする。区間に要素を 1 つ足したり引いたりしたときの答えの変化が速く計算できるなら、Mo のアルゴリズムが使える。ここでは、区間の中の違う値の個数を求める。

いまの区間の端を 1 つずつ動かして、次の質問の区間に変えていく。順番が悪いと端が行ったり来たりするので、左端を幅 N / √Q ほどのブロックに分け、同じブロックの中では右端の小さい順に並べる。すると、左端の動きは 1 回につきブロックの幅くらい、右端の動きは 1 ブロックにつき N くらいで済み、合計が O(N √Q) になる。

## 疑似コード
sort|質問を (l のブロック, r) の順に並べる
init|L ← R ← 0, count は全部 0, 答え ← 0
query|並べた順に、質問 [l, r) について:
add|    区間を広げる: 入った値の count を増やす。0 から 1 になれば答え + 1
del|    区間を縮める: 出た値の count を減らす。1 から 0 になれば答え - 1
ans|    区間が [l, r) になったら、答えを記録する

## 用語
オフライン: 質問を全部読んでから、都合のよい順番で答えること。
ブロック: 左端を、決まった幅ごとに区切ったもの。

## 凡例
cell range: いまの区間
cell cur: いま出入りした要素
cell active: いまの質問
cell done: 答えた質問

## 問題
- [ABC174 F - Range Set Query](https://atcoder.jp/contests/abc174/tasks/abc174_f) このページと同じ質問
- [ABC242 G - Range Pairing Query](https://atcoder.jp/contests/abc242/tasks/abc242_g) 同じ色の組の数
- [ABC293 G - Triple Index](https://atcoder.jp/contests/abc293/tasks/abc293_g) 同じ値 3 つの組の数
- [Library Checker - Static Range Count Distinct](https://judge.yosupo.jp/problem/static_range_count_distinct) このページと同じ質問

## 実装
Input: parseQueries forms ['count l r'], array { min 1, max 12, lo 1, hi 9 }, maxQ 8. Check 0 <= l < r <= N else Viz.fail(`0 ≦ l < r ≦ ${N} にしてください`). parse returns { a, queries }. inputHelp: 1 行目に数列 (12 個まで、1〜9)。2 行目から「count l r」を 1 行ずつ (A[l] から A[r-1] の中の違う値の個数)。
Presets: 基本の例 (1 2 1 3 2 4 1 3 5 2 / count 6 10 / count 0 4 / count 3 9 / count 1 6 / count 5 8); 短い区間 (3 3 1 2 2 1 4 / count 4 6 / count 0 2 / count 2 5 / count 5 7); 同じ左端 (5 1 5 2 5 3 5 4 / count 0 8 / count 0 3 / count 0 5).
Random: 10 values 1..5, 4 queries.
Block width = max(1, ceil(N / sqrt(Q))). Sort by (floor(l / width), r, index).
Move the ends in this order: while L > l add A[--L]; while R < r add A[R++]; while L < l delete A[L++]; while R > r delete A[--R].
Views: main table '数列 A' (head = 0..N-1, one row A: cells L..R-1 'range', plus 'cur' for the element that was added or deleted in this step); table '質問 (並べた順)' (head = ['l', 'r', 'ブロック', '答え'], one row per query in sorted order with name = `質問 ${original index + 1}`: all cells 'done' when answered, 'active' for the current one, 答え null until known); table 'count' (head = the distinct values of A in increasing order, one row 個数); list '違う値の個数' (one item).
Steps: first at [sort, init] `質問を、l のブロック (幅 ${width}) と r の順に並べる。区間は空から始める。`; per query first at [query] `質問 ${index + 1}: 区間 [${l}, ${r}) へ動かす。`; per moved element at [add] `A[${i}] = ${x} を入れる。count は ${c} になり、` or at [del] `A[${i}] = ${x} を出す。count は ${c} になり、` followed by `違う値は ${d} 個。`; at [ans] `区間が [${l}, ${r}) になった。答えは ${d}。`; last at [] `全部の質問に答えた。端を動かした回数は ${moves} 回。`
Result: the array of the answers in the original order of the queries.

## 愚直解
input: { a: integers, queries: [{ kind: 'count', args: [l, r] }] }. Result: for every query the number of different values among a[l..r-1], with a Set.
