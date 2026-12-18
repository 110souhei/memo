title: 長方形の和集合の面積 (走査線)
lead: 縦線を左から右へ動かし、帯ごとに「縦に覆われている長さ × 帯の幅」を足す。覆われた長さは、y を座標圧縮したセグメント木で保つ。
source: Geometry/rectangle-union.hpp
complexity: O(N log N)

## 定義
軸に平行な長方形がいくつかあるとき、どれかに覆われている部分の面積を求める。重なった部分は 1 回だけ数える。

各長方形の左端で「y の範囲 [y1, y2) を覆う回数を +1」、右端で「-1」するイベントを作り、x の順に処理する。となり合うイベントの間の帯では、覆われている y の長さ L は変わらないので、面積に L × (x の差) を足す。y を座標圧縮すると、覆う回数と覆われた長さをセグメント木で保てるので、1 回のイベントは O(log N) で済む。ここでは区間ごとの回数を表で示す。

## 疑似コード
events|各長方形の左端で +1、右端で -1 するイベントを、x の順に並べる (y は座標圧縮)
strip|となりのイベントとの間の帯: 面積 += (覆われた y の長さ) × (x の差)
apply|イベントの y の範囲の、覆われた回数を ±1 する
len|覆われた長さ = 回数が 1 以上の区間の長さの和 (ライブラリはセグメント木で保つ)
end|面積の合計が答え

## 用語
座標圧縮: 出てくる y 座標だけを小さい順に並べ、そのあいだの区間を単位にすること。

## 凡例
polygon active: いまのイベントの長方形
polygon done: 面積に足した部分
edge now: 走査線
cell active: 覆われている区間

## 問題
- [Library Checker - Area of Union of Rectangles](https://judge.yosupo.jp/problem/area_of_union_of_rectangles) このページと同じ問題
- [ABC318 B - Overlapping sheets](https://atcoder.jp/contests/abc318/tasks/abc318_b) 小さい範囲なのでマスを数えてもよい
- [AOJ DSL_4_A - Union of Rectangles](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DSL_4_A) 座標が大きい場合

## 実装
Input text: 1..6 lines "x1 y1 x2 y2" (0 <= x1 < x2 <= 20, 0 <= y1 < y2 <= 20). Write the parser yourself with Viz.fail: 各行に「x1 y1 x2 y2」を書いてください / 0 ≦ x1 < x2 ≦ 20、0 ≦ y1 < y2 ≦ 20 にしてください / 長方形は 6 個まで. parse returns the array of [x1, y1, x2, y2]. inputHelp: 長方形「x1 y1 x2 y2」(左下と右上) を 1 行ずつ (6 個まで、0〜20)。
Presets: 基本の例 (1 1 8 6 / 4 3 12 9 / 10 1 15 4 / 6 7 9 12); 入れ子 (2 2 16 14 / 5 5 9 9 / 10 4 14 8); 離れている (0 0 3 3 / 5 5 8 9 / 12 0 16 2).
Random: 4 rectangles with random corners 0..20.
Events: (x, +1 or -1, rectangle index), sorted by x, then -1 before +1 (either order gives the same area). ys = the sorted distinct y coordinates; cnt[k] for the interval [ys[k], ys[k+1]).
Views: plane '平面' (polygons: every rectangle as a polygon state '' (the rectangle of the current event 'active'), plus, for every strip already added, its covered parts as polygons 'done' (one polygon per maximal covered y-run in that strip); lines: the sweep line at the current x from (x, 0) to (x, 20) 'now'); table 'y の区間ごとの覆われた回数' (head = `${ys[k]}-${ys[k+1]}`, row 回数 = cnt; cells with cnt >= 1 'active'); list '面積' (one item: the running total).
Steps: first at [events] `イベントを x の順に並べる。y 座標は ${ys joined with ', '}。`; for each event, if its x is greater than the previous event x and the covered length L > 0, first at [strip] `x = ${px} から ${x} の帯: 覆われた長さ ${L} × 幅 ${w} = ${a} を足して、面積は ${total}。`; then at [apply, len] `x = ${x}: 長方形 ${i} の${'左端' or '右端'}。y = ${y1}〜${y2} の回数を ${'+1' or '-1'} する。覆われた長さは ${L}。`; last at [end] `面積は ${total}。`
Result: the area.

## 愚直解
input: array of rectangles. Count the unit cells (x, y) with 0 <= x, y < 20 covered by some rectangle (x1 <= x < x2 and y1 <= y < y2). Result: the count.
