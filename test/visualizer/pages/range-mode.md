title: 区間の最頻値
lead: 配列を √N 個ずつのブロックに分け、ブロックの区間ごとの最大の個数を先に求める。端の要素は「位置の一覧」で 1 つずつ確かめる。
source: DataStructure/range-mode.hpp
complexity: 前計算 O(N√N)、質問 O(√N)

## 定義
変化しない配列 a について、区間 [l, r) に最も多く現れる値と、その個数を答える。

配列を長さ B ≒ √N のブロックに分ける。ブロック i から j までの最頻値の個数 f[i][j] を全部の組について先に求めておく。ブロックの先頭から右へ数えていけば、1 つの i につき O(N) で済む。また、値ごとに現れる位置を小さい順に並べた一覧 pos[v] と、a[p] が一覧の何番目かを表す rank[p] を持つ。

質問では、区間にすっぽり入るブロックの答え f から始めて、残った端の要素を 1 つずつ見る。左端の要素 p では、一覧で c 個先の位置 pos[a[p]][rank[p] + c] が r より小さければ、この値は区間に c + 1 個以上あるので、c を増やす。右端では逆向きに見る。c は、端の要素の数の分しか増えないので、合計 O(√N) になる。

## 疑似コード
pre|ブロック i ごとに、i の先頭から右へ個数を数え、f[i][j] を求める
base|質問 [l, r): すっぽり入るブロックの f を c の初期値にする
left|  左端の要素 p ごとに: pos[a[p]][rank[p] + c] < r の間、c を 1 増やす
right|  右端の要素 p ごとに: pos[a[p]][rank[p] − c] ≥ l の間、c を 1 増やす
ans|  c と、そのときの値が答え

## 用語
最頻値: 最も多く現れる値。
ブロック: 配列を決まった長さずつに区切ったもの。

## 凡例
cell range: 質問の区間
cell cur: いま見ている端の要素
cell active: 使った f / 確かめた位置
cell done: 見終わった要素

## 問題
- [Library Checker - Static Range Mode Query](https://judge.yosupo.jp/problem/static_range_mode_query) そのまま解ける

## 実装
Input: Viz.parseQueries(text, { forms: ['mode l r'], array: { min: 1, max: 16, lo: 0, hi: 9 }, maxQ: 5 }); Viz.fail(`0 ≦ l < r ≦ ${n} にしてください`) for a bad range. parse returns { a, queries: [[l, r], ...] }. inputHelp: 1 行目に数列 (16 個まで、0〜9)、続けて「mode l r」(l 番目から r-1 番目まで、0-indexed) を 1 行ずつ (5 個まで)。
Presets: 基本の例 (3 1 3 2 1 1 3 2 3 3 1 2 / mode 1 11 / mode 0 6 / mode 4 8); 全部同じ (7 7 7 7 7 7 7 / mode 0 7 / mode 2 3); ブロックが入らない (1 2 2 1 3 3 3 2 5 / mode 2 4 / mode 1 5).
Random: 12 values 0..4, 3 queries with r - l >= 3.
B = Math.max(1, Math.floor(Math.sqrt(n))); blocks k = 0..K-1 with K = ceil(n / B), block k = [kB, min(n, (k+1)B)). f[i][j] for i <= j = the maximal count of a value in blocks i..j, with val[i][j] the value that reaches it first.
Query: the first full block bl = ceil(l / B); the number of full blocks: br = floor(r / B) (exclusive); if bl < br: c = f[bl][br - 1], value = val[bl][br - 1], the left part = positions l..bl*B-1 in descending order, the right part = br*B..r-1 in ascending order; otherwise c = 0, value = null, no left part, the right part = l..r-1 ascending. For every p of the left part: while rank[p] + c < pos[a[p]].length and pos[a[p]][rank[p] + c] < r: c++, value = a[p]. For every p of the right part: while rank[p] - c >= 0 and pos[a[p]][rank[p] - c] >= l: c++, value = a[p].
Views: table '配列' (head 0..n-1, rows a and ブロック (the block number); in a query the cells of a in [l, r) 'range', the positions inside the used full blocks and the end elements already looked at 'done', the current end element p 'cur' (added)); table 'f (ブロック i〜j の最大の個数)' (head 0..K-1 = j, rows `i = ${i}`; null until the pre step of row i, null for j < i; the row computed in this step 'active', in a base step the used cell 'active'); table '値の位置' (one row per distinct value ascending, named by the value, cells = the positions, filled up with null to the same length; head = 0, 1, 2, ...; in a left / right step the positions of a[p] that were successfully tested in this step 'active'); list 'いまの c' (empty outside of queries; one item `${value}: ${c} 個`, or '0 個' while c = 0); list '答え' (items `${value} (${c} 個)`).
Steps: per i at [pre] `ブロック ${i} の先頭から右へ数える。f[${i}][${i}]〜f[${i}][${K - 1}] は ${values joined with ', '}。`; per query at [base] `mode ${l} ${r}: ブロック ${bl}〜${br - 1} がすっぽり入る。c = ${c} から始める。` or `mode ${l} ${r}: すっぽり入るブロックはない。c = 0 から始める。`; per end element at [left] or [right] `${p} 番目の値 ${a[p]}: ` followed by `区間に ${c} 個あるとわかったので、c = ${c}。` if c was increased (c after the loop), otherwise `${c + 1} 個はないので、c = ${c} のまま。`; per query at [ans] `mode ${l} ${r} の答えは ${value} で、${c} 個。`; last at [] `全部の質問に答えた。`
Result: the array of [value, count].

## 愚直解
input: { a, queries: [[l, r], ...] }, module.exports = (input, result). For every query count the occurrences of every value in a[l..r-1] with an object; the maximal count must equal result[i][1] and the count of result[i][0] must be the same number. If something is different or result has a wrong length, return a string with the expected value and count, otherwise return result itself.
