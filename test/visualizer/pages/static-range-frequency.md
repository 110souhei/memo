title: 区間の中の個数 (静的)
lead: 区間 [l, r) に x が何個あるかを、値ごとに並べた「場所の表」の二分探索で答える。
source: DataStructure/static-range-frequency.hpp
complexity: 構築 O(N log N)、質問 O(log N)

## 定義
変化しない数列 a について、「区間 [l, r) に値 x が何個あるか」という質問に答える。

(値, 場所) の組を全部作って並べると、同じ値がひとかたまりになり、その中では場所が小さい順に並ぶ。値が x で場所が l 以上 r 未満のものは、ひと続きの範囲になる。

その範囲の左端は (x, l) 以上の最初の組、右端は (x, r) 以上の最初の組なので、どちらも二分探索で見つかる。個数は右端 − 左端になる。値に上限を設けなくてよく、数列 1 本の配列だけで済む。

## 疑似コード
sort|(値, 場所) の組を全部作り、小さい順に並べる
left|質問 (l, r, x): (x, l) 以上の最初の位置 L を二分探索で求める
right|  (x, r) 以上の最初の位置 R を二分探索で求める
count|  R − L が答え

## 用語
二分探索: 並んだ列の真ん中と比べて、探す範囲を半分にしていく方法。

## 凡例
cell range: まだ探す範囲
cell cur: いま比べる組
cell active: 質問に合う組
bar range: 質問の区間
bar active: 区間の中で x に等しい要素

## 問題
- [Library Checker - Static Range Frequency](https://judge.yosupo.jp/problem/static_range_frequency) そのまま解ける
- [ABC248 D - Range Count Query](https://atcoder.jp/contests/abc248/tasks/abc248_d) そのまま解ける

## 実装
Input text: the first line is the array (1..14 integers 0..9), then 1..4 lines "l r x" (0 <= l < r <= n, 0 <= x <= 9). Write the parser yourself with Viz.fail: 1 行目に数列を書いてください (1〜14 個、0〜9) / 質問は「l r x」の形で 1〜4 行書いてください / 0 ≦ l < r ≦ ${n} にしてください / x は 0〜9 にしてください. parse returns { a, queries: [[l, r, x], ...] }. inputHelp: 1 行目に数列 (14 個まで、0〜9)、続けて質問「l r x」([l, r) にある x の個数) を 1 行ずつ (4 行まで)。
Presets: 基本の例 (3 1 4 1 5 1 2 6 1 3 5 1 / 1 9 1 / 0 12 3 / 2 8 7); 全部同じ (2 2 2 2 2 2 2 / 1 5 2 / 0 7 1); 2 種類だけ (1 0 1 1 0 0 1 0 1 1 / 2 9 0 / 2 9 1).
Random: 12 values random 1..5, 3 random queries, x random 1..5.
Pairs are compared by the value first, then by the place.
Views: bars '数列' (values a; the cells l..r-1 of the current query 'range', in the count step those equal to x 'active'); table '並べた組' (head 0..n-1 = the position in the sorted order, rows '値' and '場所'; in a binary search step the pairs lo..hi-1 of the remaining range before the comparison 'range' and the pair mid 'cur'; in the count step the pairs L..R-1 'active'); list '答え' (vertical, items `[${l}, ${r}) に ${x} は ${c} 個`).
Steps: first at [sort] `(値, 場所) の組を作って並べた。同じ値の中では、場所の小さい順になる。`; per query: for both binary searches (lo = 0, hi = n; while lo < hi: mid = floor((lo + hi) / 2); if pair mid < target then lo = mid + 1 else hi = mid) one step per comparison at [left] or [right] `(${x}, ${l or r}) を探す。組 (${value}, ${place}) は${それより小さいので、右を探す or それ以上なので、左を探す}。`; then at [count] `位置 ${L} から ${R} の手前までの ${R - L} 個が、質問に合う。` (R = L: `合う組はない。答えは 0。`).
Result: the array of the counts.

## 愚直解
input: { a, queries: [[l, r, x], ...] }. For every query count the elements of a.slice(l, r) equal to x in a loop. Result: the array of the counts.
