title: 2 次元 Fenwick 木
lead: Fenwick 木を縦と横の両方に使う。点への加算も長方形の和も、O(log H log W) 個のマスを見るだけで済む。
source: DataStructure/bit-2d.hpp
complexity: 1 操作あたり O(log H log W)

## 定義
H × W の表について、点への加算と、長方形の和の質問に答える。行と列の番号は 1 から始める。

1 次元の Fenwick 木では、bit[i] が「i で終わる長さ lowbit(i) の区間」の和を持つ (lowbit(i) は、i の 2 進表記で一番下の 1 の位)。2 次元では、bit[i][j] が「i 行目で終わる lowbit(i) 行」と「j 列目で終わる lowbit(j) 列」が重なった長方形の和を持つ。

点 (x, y) への加算では、i = x, x + lowbit(x), ... と j = y, y + lowbit(y), ... の全部の組に足す。左上からの和 S(x, y) は、i = x, x − lowbit(x), ... と j = y, y − lowbit(y), ... の全部の組の和になる。長方形の和は、S を 4 つ足し引きして求める。

ライブラリは、点の座標を先に全部読んで、出てくる場所の分だけマスを作る (座標が大きくてもよい)。このページでは表全体を持つ形で見せる。

## 疑似コード
add|add(x, y, v): i を x から、i += lowbit(i) で H まで:
addj|  j を y から、j += lowbit(j) で W まで: bit[i][j] += v
sum|S(x, y): i を x から、i −= lowbit(i) で 0 になるまで:
sumj|  j を y から、j −= lowbit(j) で 0 になるまで: bit[i][j] を足す
rect|和 = S(x2, y2) − S(x1 − 1, y2) − S(x2, y1 − 1) + S(x1 − 1, y1 − 1)

## 用語
lowbit(i): i の 2 進表記で一番下の 1 の位 (6 = 110 なら 2)。

## 凡例
cell active: いま足した / 読んだマス
cell range: 質問の長方形 / 読んだマスが受け持つ場所
cell cur: 加算した点

## 問題
- [Library Checker - Point Add Rectangle Sum](https://judge.yosupo.jp/problem/point_add_rectangle_sum) 座標が大きいので、質問を先に読んで出てくる座標だけを持つ
- [Library Checker - Rectangle Sum](https://judge.yosupo.jp/problem/rectangle_sum) 点を全部足してから答える

## 実装
Input text: first line "H W" (1 <= H <= 8, 1 <= W <= 8), then 1..10 queries, "add x y v" (1 <= x <= H, 1 <= y <= W, -9 <= v <= 9) or "sum x1 y1 x2 y2" (1 <= x1 <= x2 <= H, 1 <= y1 <= y2 <= W). Write the parser yourself with Viz.fail: 1 行目に「H W」を書いてください (どちらも 1〜8) / 質問は「add x y v」か「sum x1 y1 x2 y2」の形にしてください / x は 1〜${H}、y は 1〜${W} にしてください / v は -9〜9 にしてください / x1 ≦ x2、y1 ≦ y2 にしてください / 質問は 1〜10 個にしてください. parse returns { h, w, queries: [{ kind, args }] }. inputHelp: 1 行目に「H W」(8 まで)、続けて「add x y v」「sum x1 y1 x2 y2」(1-indexed、両端を含む) を 1 行ずつ。
Presets: 基本の例 (8 8 / add 3 2 5 / add 5 5 3 / add 3 7 4 / sum 2 2 6 6 / add 1 1 2 / sum 1 1 8 8); 小さい表 (4 4 / add 1 1 1 / add 2 3 4 / add 4 4 2 / sum 2 2 4 4 / sum 1 1 2 3); 1 行だけ (1 8 / add 1 3 5 / add 1 6 2 / sum 1 2 1 6).
Random: H = 7, W = 8; 4 random adds with v 1..9, then one sum, then 1 add, then one sum with random valid rectangles.
Views: table 'bit' (head 1..W, rows `${i}` for i = 1..H: the values of bit, 0 at the start; the cells changed or read in this step 'active'); table '表 A' (head 1..W, rows 1..H: the real values, 0 at the start; in an add step the point 'cur' (with its new value from the first step of this add on); in a sum step the cells of the prefix rectangle 1..x × 1..y that belong to this S 'range'; in a rect step the query rectangle 'range'); list '計算' (during a sum query: the values of S found so far as `S(${x}, ${y}) = ${s}`; empty in add steps); list '答え'.
Steps: first at [] `${H} 行 ${W} 列の表を 0 で始める。`; per add and per i at [add, addj] `add ${x} ${y} ${v}: ${i} 行目の ${list of j joined with ', '} 列目に ${v} を足す。` (one step per i, all its j together); per sum query: for each of the four prefix sums in the order (x2, y2), (x1 - 1, y2), (x2, y1 - 1), (x1 - 1, y1 - 1), skipped when one of the coordinates is 0, one step at [sum, sumj] `S(${x}, ${y}): ${cells as `bit[${i}][${j}]` joined with ', '} を足して ${s}。`; then at [rect] `長方形の和は ${expression} = ${ans}。` where expression = the signed values of the prefix sums that were not skipped, e.g. `12 − 3 − 4 + 1`; last at [] `全部の質問に答えた。`
Result: the answers of the sum queries.

## 愚直解
input: { h, w, queries: [{ kind, args }] }. Keep the plain table (1-indexed); add changes one cell, sum loops over the rectangle x1..x2, y1..y2 (inclusive). Result: the answers of the sum queries.
