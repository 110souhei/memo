title: Monge な重みの最短路 (簡易版 LARSCH)
lead: 重みが Monge なら、最短路の直前の頂点は右へ行くほど右にずれる。分割統治で、調べる辺を O(N log N) 本に減らす。
source: Misc/monge-shortest-path.hpp
complexity: O(N log N)

## 定義
頂点 0, 1, ..., N があり、i < j の全部の組に重み w(i, j) の辺 i → j がある。0 から各頂点への最短距離 d[j] = min_{i < j} (d[i] + w(i, j)) を求める。列を区間に区切るときのコストの最小化は、この形になる。そのまま計算すると O(N^2) かかる。

重みが Monge とは、a ≤ b ≤ c ≤ e のとき w(a, c) + w(b, e) ≤ w(a, e) + w(b, c) となることをいう。このとき、j の最短路の直前の頂点 p[j] は、j が増えると減らないように選べる。

この単調さを使い、区間 [l, r] の両端の p[l] と p[r] がわかっていれば、真ん中 m の p[m] は p[l] から p[r] までだけを調べればよい。ただし d[i] が決まってからでないと i からの辺は使えないので、左半分を先に解き、左半分の頂点から r への辺を調べてから、右半分を解く。

このページの例は、高さ h の足場を跳ぶ問題で、w(i, j) = (h[j] − h[i])^2 + C。h が小さい順に並んでいれば Monge になる。

## 疑似コード
init|d[0] = 0。辺 0 → N を調べて、d[N] と p[N] の仮の値にする
mid|solve(l, r): m = (l + r) / 2 について、i = p[l], ..., p[r] からの辺を調べる。d[m] が決まる
left|  solve(l, m)
right|  i = l + 1, ..., m から r への辺を調べて、d[r] と p[r] を更新する
rec|  solve(m, r)
end|全部の d が決まった

## 用語
Monge: 一部が重なる 2 区間の重みの和が、同じ両端で作った「外側と内側」の 2 区間の重みの和以下になる性質。
p[j]: j への最短路で、j の直前に通る頂点。

## 凡例
cell active: いま調べた辺
cell done: その列の最小の候補
cell range: 前に調べた辺
cell cur: いま変わった d
bar done: 最短路で通る足場

## 問題
- [EDPC Z - Frog 3](https://atcoder.jp/contests/dp/tasks/dp_z) このページの例と同じ問題
- [ABC355 G - Baseball](https://atcoder.jp/contests/abc355/tasks/abc355_g) ちょうど K 個選ぶので、辺 1 本ごとに λ を足して本数を合わせる (Alien DP)

## 実装
Input text: the first line is C (0..60), the second line the heights h: 2..10 integers 0..30 in strictly ascending order. Write the parser yourself with Viz.fail: 1 行目に C を書いてください (0〜60) / 2 行目に足場の高さを 2〜10 個書いてください (0〜30) / 高さは小さい順に、同じ値なしで並べてください. parse returns { c, h }. N = h.length - 1. inputHelp: 1 行目に C (0〜60)、2 行目に足場の高さ (2〜10 個、0〜30、小さい順)。
Presets: 基本の例 (12 / 1 2 4 5 8 9 11 14 17); C が大きい (60 / 0 3 4 7 9 12 15 18 20); C が 0 (0 / 1 3 6 8 13 15).
Random: C random 0..40; 9 distinct heights in 0..30, sorted.
Algorithm: check(i, j): if i >= j do nothing; value = d[i] + w(i, j); if value < d[j] then d[j] = value, p[j] = i. d[0] = 0, p[0] = 0, all others Infinity; check(0, N); solve(0, N). solve(l, r): if r - l = 1 return; m = floor((l + r) / 2); for i = p[l]..p[r]: check(i, m); solve(l, m); for i = l + 1..m: check(i, r); solve(m, r).
Views: table '候補 d[i] + w(i, j)' (head = j (0..N), rows `i = ${i}` for i = 0..N-1; null for pairs that were never checked; the cells checked in this step 'active'; cells checked earlier 'range'; the cell (p[j], j) of every column j >= 1 with a value is 'done' instead, also when it was checked in this step); table 'd と p' (head 0..N, rows h, d, p; d and p null while unknown (d = Infinity), p of 0 null; in the column updated in this step the d cell 'cur'); bars '足場' (one bar per h with label = the index, v = h; state '' until the last step, then the vertices of the shortest path to N 'done').
Steps: at [init] `d[0] = 0。辺 0 → ${N} を調べて、d[${N}] を仮に ${d[N]} とする。`; per solve(l, r) with r - l > 1: at [mid] (together with the key left or rec of the line that made the call) `solve(${l}, ${r}): d[${m}] は ${from} からの辺だけを調べる。d[${m}] = ${d[m]} (直前は ${p[m]})。` where from = the checked range `${p[l]}〜${min(p[r], m - 1)}`, or the single number if both are equal; after solve(l, m) at [right] `${from} から ${r} への辺を調べる。d[${r}] = ${d[r]} (直前は ${p[r]})。` where from = `${l + 1}〜${m}`, or the single number if both are equal; last at [end] `${N} への最短路は ${path joined with ' → '}。長さは ${d[N]}。調べた辺は ${number of evaluations with i < j} 本 (全部で ${N * (N + 1) / 2} 本)。`
Result: the array d.

## 愚直解
input: { c, h } (h strictly ascending). d[0] = 0; for j = 1..h.length-1: d[j] = min over i < j of d[i] + (h[j] - h[i])^2 + c. Result: the array d.
