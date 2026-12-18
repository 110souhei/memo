title: 円の和集合の面積
lead: いくつかの円を重ねた図形の面積を、外側に見えている弧だけを 1 周分ずつ足して、正確に求める。
source: Geometry/circle-union-area.hpp
complexity: O(N^2 log N)

## 定義
いくつかの円の少なくとも 1 つに入っている部分の面積を求める。重なった部分は 1 回だけ数える。

まず、ほかの円にすっぽり入る円を捨てる。同じ円が 2 つあれば 1 つだけ残す。

残った円それぞれについて、ほかの円に隠れる角度の範囲を求める。中心間の距離を d とすると、隠れる範囲は、相手の中心の方向を真ん中に、左右へ acos((r^2 + d^2 − R^2) / (2 r d)) ずつになる (余弦定理)。範囲を並べて合わせれば、隠れていない弧がわかる。

和集合の境界は、隠れていない弧をつないだものになる。グリーンの定理から、境界に沿った (x dy − y dx) / 2 の合計が面積になるので、弧ごとの値を式で求めて足せばよい。中心 (x, y)、半径 r の円の角度 a から b の弧では r^2 (b − a) + r x (sin b − sin a) − r y (cos b − cos a) の半分になる。穴が空いていても、穴の周りは逆向きに回るので、自然に引かれる。

## 疑似コード
contain|ほかの円に入っている円を捨てる
each|残った円ごとに:
cover|  ほかの円に隠れる角度の範囲を集めて、合わせる
arc|  隠れていない弧ごとに、(x dy − y dx) / 2 の値を足す
end|合計が答え

## 用語
グリーンの定理: 図形の面積を、境界に沿った足し算で求められることを表す定理。
弧: 円周の一部分。

## 凡例
point cur: いまの円の中心
edge done: 隠れていない弧
edge off: 隠れている弧
edge now: いま足す弧
cell active: いま足した行

## 問題
- [AOJ CGL_7_I - Area of Intersection between Two Circles](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_7_I) 円 2 つなら、面積の合計から和集合の面積を引くと求まる

## 実装
Input text: 1..6 lines "x y r" (integers, 0 <= x, y <= 40, 1 <= r <= 15). Write the parser yourself with Viz.fail: 円を「x y r」の形で 1〜6 行書いてください / x と y は 0〜40、r は 1〜15 の整数にしてください. parse returns [[x, y, r], ...]. inputHelp: 1 行に 1 つの円「中心の x 中心の y 半径」(6 個まで、x と y は 0〜40、半径は 1〜15)。
Presets: 基本の例 (12 14 9 / 24 16 8 / 18 27 7); 穴が空く (10 10 7 / 22 10 7 / 10 22 7 / 22 22 7); 中に入る円 (16 16 12 / 18 14 4 / 30 20 8 / 34 34 3); 離れている (8 8 5 / 28 10 6 / 18 30 7).
Random: 4 or 5 circles, x, y random 8..32, r random 4..11.
Circle i is dropped if some other circle j contains it: d <= rj - ri (exactly: ri <= rj and d^2 <= (rj - ri)^2), and for equal circles only if j < i. For the kept circle i and every other kept j with d < ri + rj: the mid direction phi = atan2(yj - yi, xj - xi), alpha = acos(clamp((ri^2 + d^2 - rj^2) / (2 ri d), -1, 1)), the covered range [phi - alpha, phi + alpha], normalized into [0, 2 pi) and split at 2 pi if needed. Sort and merge; the gaps in [0, 2 pi] are the visible arcs.
Number format fmt(v): at most 2 decimals without trailing zeros, never '-0'; angles in whole degrees.
Views: plane '円' (circles: all circles, kept ones with state '', dropped ones 'off'; points: the centers with label = the index, the current one 'cur'; lines: arcs drawn as chains of short segments of at most 6 degrees: for finished circles and the current one the visible arcs 'done' and the covered arcs 'off'; in an arc step the visible arcs of the current circle 'now'); table '円ごとの和' (head ['見えている角度', '足す面積'], one row per kept circle that was reached, named `円 ${i}`; 見えている角度 as `${a}°〜${b}°` joined with ', ', or 'なし'; 足す面積 null until the arc step; the current row 'active'); list '面積の合計' (one item, fmt).
Steps: first at [contain] `円 ${dropped indices joined with ', '} は、ほかの円に入っているので捨てる。` or `ほかの円に入っている円はない。`; per kept circle at [each, cover] `円 ${i}: ほかの円に隠れるのは合計 ${degrees} 度。` and at [arc] `見えている弧の分 ${fmt(s)} を足す。` (no visible arc: `見えている弧はない。`); last at [end] `和集合の面積は ${fmt(total)}。`
Result: the area (a number, not rounded).

## 愚直解
input: the array of circles [x, y, r], module.exports = (input, result). Integrate numerically: cut -15 <= x <= 55 into 35000 strips; for the middle x of every strip collect the y intervals covered by the circles, take the length of their union times the strip width, and sum up. If Math.abs(result - sum) <= 0.02 return result, otherwise return the sum.
