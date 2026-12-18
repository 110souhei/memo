title: 多角形の和集合の面積
lead: いくつかの多角形を重ねた図形の面積を、「外側に見えている辺」だけを足して求める。
source: Geometry/polygon-union-area.hpp
complexity: O(E^2 log E) (E は辺の合計)

## 定義
いくつかの多角形の少なくとも 1 つに入っている部分の面積を求める。重なった部分は 1 回だけ数える。

1 つの多角形の面積は、反時計回りの辺 A → B ごとに A × B / 2 (外積の半分) を足したものになる。和集合の境界も、もとの辺のうち、ほかの多角形に隠れていない部分だけをつないだものなので、隠れていない部分についてだけ同じように足せばよい。

辺 A → B の上の点を、A から B への割合 t (0 ≦ t ≦ 1) で表す。ほかの多角形の辺がこの辺をまたぐたびに、その t の所で「多角形の中に入る」か「外に出る」かが変わる。t の順に並べて、入っている多角形の数を数えれば、0 になっている区間の合計 w がわかる。この辺の分は w × (A × B) / 2 になる。

同じ直線上で重なる辺は、番号が小さい多角形の分だけを数える。

## 疑似コード
each|多角形の辺 A → B ごとに:
events|  ほかの多角形の辺がまたぐ所の t と、入るか出るかを集める
sort|  t の順に並べる
cover|  入っている多角形が 0 個の区間の長さを合計し、w とする
add|  w × (A × B) / 2 を足す
end|合計が答え

## 用語
外積 A × B: A = (a, b)、B = (c, d) のとき a d − b c。原点、A、B を結ぶ三角形の符号つき面積の 2 倍。

## 凡例
polygon range: もとの多角形
edge now: いまの辺
edge done: 外側に見えている部分
edge off: 隠れている部分
cell active: いま足した行

## 問題
- [Library Checker - Area of Union of Rectangles](https://judge.yosupo.jp/problem/area_of_union_of_rectangles) 長方形だけの場合。数が多いので、平面走査で解く

## 実装
Input text: 1..4 lines, one polygon per line: 3..6 vertices as "x y" pairs separated by spaces (integers 0..40), counter-clockwise, strictly convex. Write the parser yourself with Viz.fail: 1 行に 1 つの多角形を、頂点の x と y を並べて書いてください (3〜6 頂点、0〜40 の整数) / 多角形は 1〜4 個にしてください / 頂点は凸多角形になるように、反時計回りに書いてください (every other vertex is strictly on the left of every edge). parse returns the array of polygons, each an array of [x, y]. inputHelp: 1 行に 1 つの凸多角形を、頂点「x y x y …」で反時計回りに書く (3〜6 頂点、0〜40 の整数、4 個まで)。
Presets: 基本の例 (2 4 22 2 20 20 6 22 / 14 10 36 12 24 34); 3 つ重なる (4 4 24 4 24 18 4 18 / 14 10 36 10 36 26 14 26 / 10 14 22 14 16 36); 辺が重なる (4 4 20 4 20 20 4 20 / 20 8 34 8 34 24 20 24 / 8 4 16 4 12 14); 中に隠れる (2 2 38 2 38 34 2 34 / 10 10 24 8 18 26).
Random: 3 polygons, each the strict convex hull of 5 random points in a box of the size 20 x 20 with a random corner in 0..18 x 0..16; retry until every hull has 3..6 vertices.
Method (KACTL polygonUnion) for the edge A -> B of the polygon i: events = [[0, 0], [1, 0]]; for every other polygon j and every edge C -> D of it: sc = sign(cross(B - A, C - A)), sd = sign(cross(B - A, D - A)); if sc != sd: sa = cross(D - C, A - C), sb = cross(D - C, B - C); if min(sc, sd) < 0 push [sa / (sa - sb), sign(sc - sd)]; else (sc == sd, both 0) if j < i and dot(B - A, D - C) > 0: push [rat(C - A, B - A), 1] and [rat(D - A, B - A), -1], where rat(u, v) = dot(u, v) / dot(v, v). Sort the events by t (then by the second number). z = clamp(events[0].t, 0, 1), d = events[0].second, w = 0; for every further event: y = clamp(t, 0, 1); if d is 0, w += y - z and the visible part [z, y] is remembered (if longer than 1e-9); d += second; z = y. area += cross(A, B) * w / 2.
Number format fmt(v): at most 2 decimals without trailing zeros, never '-0'.
Views: plane '多角形' (polygons: all with state 'range'; points: the vertices without label and state; lines, in this order: for all the edges finished so far and the current one: the visible parts 'done' and the hidden parts 'off'; the current edge 'now' in the events step); table '辺ごとの和' (head ['t の区間', 'w', 'A × B', '足す面積'], rows named `${polygon index}-${edge index}` for the last 8 edges; 't の区間' = the visible intervals as `${fmt(z)}〜${fmt(y)}` joined with ', ', or 'なし'; the newest row 'active'); list '面積の合計' (one item, fmt).
Steps: first at [] `${k} 個の多角形の辺を、1 本ずつ調べる。`; per edge at [each, events] `多角形 ${i} の辺 ${e}: ほかの多角形に入るか出る所が ${c} か所。` (c = the number of events with a nonzero second number and 0 <= t <= 1) and at [sort, cover, add] `見えている割合は ${fmt(w)}。${fmt(w)} × ${cross} / 2 = ${fmt(s)} を足す。`; last at [end] `和集合の面積は ${fmt(area)}。`
Result: the area (a number, not rounded).

## 愚直解
input: the array of polygons (each an array of [x, y], convex, counter-clockwise), module.exports = (input, result). Integrate numerically: cut 0 <= x <= 40 into 20000 strips; for the middle x of every strip collect for every polygon the interval of y that it covers (from its edges that cross this x), take the length of the union of the intervals times the strip width, and sum up. If Math.abs(result - sum) <= 0.02 return result, otherwise return the sum.
