title: 区間の種類数 (オフライン、BIT)
lead: p[i] を「同じ値が前に出た位置 + 1」とすると、[l, r) の種類数は「i < r で p[i] ≤ l の個数 − l」。質問を右端の順に並べ、BIT で数える。
source: DataStructure/range-count-distinct.hpp
complexity: O((N + Q) log N)

## 定義
変化しない数列について、区間 [l, r) に現れる値の種類数を答える。

p[i] を、a[i] と同じ値が i より前に最後に現れた位置 + 1 (なければ 0) とする。i がその値の区間 [l, r) での最初の出現であることは、l ≤ i < r かつ p[i] ≤ l と同じ。i < l のものは p[i] ≤ i < l なので必ず p[i] ≤ l を満たす。よって種類数は「i < r で p[i] ≤ l の個数」から l を引いたものになる。質問を右端 r の順に並べ、i を増やしながら BIT の位置 p[i] に 1 を足すと、「p[i] ≤ l の個数」は BIT の接頭辞和で求まる。

## 疑似コード
prev|p[i] = (a[i] と同じ値が前に出た最後の位置) + 1、なければ 0
sort|質問を右端 r の小さい順に並べる
add|i = 0, 1, ...: BIT の位置 p[i] に 1 を足す
answer|  右端が i + 1 の質問 [l, r) に答える: (p[j] ≤ l の個数) − l

## 用語
BIT (Fenwick 木): 1 点への加算と接頭辞和を O(log N) で行う木。

## 凡例
cell active: いま足した位置
cell range: 質問の区間 / 数えた位置
cell done: BIT に足し終えた i

## 問題
- [Library Checker - Static Range Count Distinct](https://judge.yosupo.jp/problem/static_range_count_distinct) このページと同じ問題
- [ABC174 F - Range Set Query](https://atcoder.jp/contests/abc174/tasks/abc174_f) このページと同じ問題

## 実装
Input: Viz.parseQueries(text, { forms: ['count l r'], array: { min: 1, max: 10, lo: 1, hi: 5 }, maxQ: 5 }); check 0 ≦ l < r ≦ N (`0 ≦ l < r ≦ ${N} にしてください`). parse returns { a, queries }. inputHelp: 1 行目に数列 (10 個まで、1〜5)。2 行目から「count l r」(A[l]〜A[r-1] の値の種類数) を 1 行ずつ。
Presets: 基本の例 (1 2 1 3 2 2 4 1 / count 0 4 / count 2 6 / count 1 8 / count 5 6); 全部同じ (3 3 3 3 3 / count 0 5 / count 1 3); 全部違う (1 2 3 4 5 / count 0 5 / count 2 4).
Random: 9 values 1..4, 3 queries with random 0 ≤ l < r ≤ 9.
Views: table '数列' (head 0..N-1; rows a, p (null before the prev step), 足した ('✓' for i already added, else null; those cells 'done'); in an add step the cell of row p at i 'active'; in an answer step the cells l..r-1 of row a 'range'); table 'BIT が数える個数 (位置 k に足した数)' (head 0..N, one row 個数 = how many added i have p[i] = k; the cell added in this step 'active'; in an answer step the cells 0..l 'range'); list '答え' (vertical; `[${l}, ${r}): ${ans}` for every answered query, in the original query order).
Steps: first at [prev] `各位置の p を求める: ${p joined with ' '}。`; at [sort] `質問を右端の小さい順に並べる: ${queries as '[l, r)' joined with ', '}。`; per i at [add] `i = ${i}: a[${i}] = ${v}。位置 p[${i}] = ${p} に 1 を足す。`; per query with r = i + 1, right after that add step, at [answer] `[${l}, ${r}): p が ${l} 以下の位置は ${c} 個。${l} を引いて ${c - l} 種類。`; last at [] `全部の質問に答えた。` (the add steps stop after the largest r)
Result: the answers in the original query order.

## 愚直解
input: { a, queries }. For count l r: the number of distinct values in a[l..r-1]. Result: the answers.
