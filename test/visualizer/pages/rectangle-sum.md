title: 長方形の和 (平面走査)
lead: x の小さい順に点を足していき、質問の左端と右端での「y の範囲の和」の差をとる。
source: DataStructure/rectangle-sum.hpp
complexity: O((N + Q) log N)

## 定義
重みのある点が平面に N 個ある。長方形 [l, r) × [d, u) に入る点の重みの和を、Q 個の質問について求める。

縦の線を左から右へ動かし、線が通りすぎた点の重みを、y を添字にした Fenwick 木に足していく。線が x = X にあるとき、Fenwick 木の範囲 [d, u) の和は「x < X で d ≤ y < u の点の和」になる。

よって、質問の答えは「線が r にあるときの和 − 線が l にあるときの和」で求まる。質問ごとに x = l で引く予定と、x = r で足す予定を作り、x の順に並べて 1 回の走査で全部答える。質問を先に全部読んでおく (オフライン)。

## 疑似コード
event|質問ごとに、x = l で「引く」、x = r で「足す」の予定を作り、x の順に並べる
point|予定の x = X まで線を動かし、x < X の点の重みを Fenwick 木の y の場所に足す
sub|  「引く」予定: 答えから範囲 [d, u) の和を引く
add|  「足す」予定: 答えに範囲 [d, u) の和を足す
end|全部の予定が終わったら、答えがそろう

## 用語
平面走査: 線を一方向に動かし、通りすぎたものを順に処理する方法。

## 凡例
point done: 線が通りすぎた点
point cur: いま足した点
polygon active: いまの質問の長方形
polygon range: いま数えている部分 (線より左で、y が範囲の中)
edge now: 走査の線
cell active: いま変わった値
bar active: いま足し合わせる y の範囲

## 問題
- [Library Checker - Rectangle Sum](https://judge.yosupo.jp/problem/rectangle_sum) そのまま解ける

## 実装
Input text: first line "N Q" (1 <= N <= 12, 1 <= Q <= 4), then N lines "x y w" (0 <= x, y <= 11, 1 <= w <= 9), then Q lines "l d r u" (0 <= l < r <= 12, 0 <= d < u <= 12). Write the parser yourself with Viz.fail: 1 行目に「N Q」を書いてください (N は 1〜12、Q は 1〜4) / 点は「x y w」の形で ${N} 行書いてください (x, y は 0〜11、w は 1〜9) / 質問は「l d r u」の形で ${Q} 行書いてください / 0 ≦ l < r ≦ 12、0 ≦ d < u ≦ 12 にしてください. parse returns { points: [[x, y, w], ...], queries: [[l, d, r, u], ...] }. inputHelp: 1 行目に「点の数 質問の数」、続けて点「x y 重み」(0〜11、重みは 1〜9)、そのあと質問「l d r u」(l ≦ x < r、d ≦ y < u) を 1 行ずつ。
Presets: 基本の例 (9 2 / 1 2 3 / 2 8 5 / 4 5 2 / 5 1 4 / 6 7 6 / 7 3 1 / 8 9 2 / 9 5 7 / 10 2 3 / 2 1 8 8 / 4 4 11 10); 端の点 (4 2 / 3 3 1 / 7 3 2 / 3 7 4 / 7 7 8 / 3 3 7 7 / 3 3 8 8); 同じ場所の点 (3 1 / 5 5 2 / 5 5 3 / 6 5 4 / 5 5 6 6).
Random: N = 10, Q = 2, random points and rectangles with r - l >= 3 and u - d >= 3.
Events: for every query q { x: l, sign: -1, q } and { x: r, sign: 1, q }, sorted by x, then by q, then sign -1 first. Points sorted by x, then by the input index. Before an event with x = X add all points with x < X that are not yet added (in one step). The Fenwick tree is over y = 0..11; the view shows the sums per y.
Views: plane '平面' (points: at (x + 0.5, y + 0.5) so that the rectangles [l, r) × [d, u) contain them clearly, label = the weight, 'done' once added, 'done cur' if added in this step, '' before; polygons: first the rectangles of all queries with state '', the query of the current event 'active'; in an event step also the rectangle [0, X] × [d, u] 'range' (not if X = 0); lines: the sweep line x = X from (X, -1) to (X, 13) 'now' (X = 0 in the first step)); bars 'y ごとの和' (12 bars, label = y, v = the sum of the weights of the added points with this y; the bars changed in a point step and the bars d..u-1 in an event step 'active'); table '答え' (head = the query numbers 0..Q-1, row 答え: null before the first event of the query; the cell changed in this step 'active'); list '残りの予定' (the events not yet done as `x=${x} ${'引く' or '足す'} ${q}`).
Steps: first at [event] `質問 ${Q} 個から、予定を ${2Q} 個作って x の順に並べる。`; before an event, if there are points to add, at [point] `線を x = ${X} まで動かす。点 ${added points as `(${x}, ${y})` joined with ', '} の重みを足す。`; per event at [sub] `x = ${X}、質問 ${q}: y が ${d} 以上 ${u} 未満の和 ${s} を引く。いまの値は ${value}。` or at [add] `x = ${X}、質問 ${q}: y が ${d} 以上 ${u} 未満の和 ${s} を足す。答えは ${value}。`; last at [end] `全部の予定が終わった。答えは ${answers joined with ', '}。`
Result: the answers.

## 愚直解
input: { points: [[x, y, w], ...], queries: [[l, d, r, u], ...] }. For every query sum w over the points with l <= x < r and d <= y < u. Result: the array of the sums.
