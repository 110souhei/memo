title: 円と多角形の共通部分の面積
lead: 多角形を「円の中心と 1 本の辺」の三角形に分け、三角形ごとに円との共通部分の符号つき面積を足す。
source: Geometry/circle-polygon-intersection.hpp
complexity: O(N)

## 定義
中心 O、半径 r の円と、N 頂点の多角形の共通部分の面積を求める。多角形は凸でなくてもよく、O が外にあってもよい。

多角形の面積が外積の和 Σ cross(p_i, p_{i+1}) / 2 で求まるのと同じように、辺 p_i p_{i+1} ごとに、三角形 O p_i p_{i+1} と円の共通部分の面積を、O から見て反時計回りなら正、時計回りなら負として足す。余計な部分は打ち消し合う。

三角形と円の共通部分は、辺が円の中を通る部分では三角形、円の外を通る部分では扇形になる。辺と円の交点は 2 次方程式で求まる。u から v への扇形の面積は r^2 θ / 2 で、角 θ = atan2(cross(u, v), dot(u, v)) の符号がそのまま面積の符号になる。

## 疑似コード
each|辺 p_i p_{i+1} ごとに:
cross|  辺のうち円の中にある部分を求める (2 次方程式)
tri|  円の中にある部分 a b: 三角形 O a b の符号つき面積 cross(a, b) / 2 を足す
sector|  円の外にある部分 u v: 扇形の符号つき面積 r^2 θ / 2 を足す
end|和の絶対値が答え

## 用語
符号つき面積: O から見て反時計回りに進むとき正、時計回りに進むとき負と数えた面積。

## 凡例
polygon active: 辺が円の中を通る部分の三角形
polygon range: 円の外を通る部分の扇形
edge now: いまの辺
point cur: 円の中心 O
cell active: いま足した面積

## 問題
- [AOJ CGL_7_H - Intersection of a Circle and a Polygon](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_7_H) 原点を中心とする円で、そのまま解ける

## 実装
Input text: first line "x y r" (the circle; integers, -10 <= x, y <= 10, 1 <= r <= 10), then 3..8 lines "x y" (the polygon vertices in order, integers -12..12). Write the parser yourself with Viz.fail: 1 行目に円「x y 半径」を書いてください / 中心は -10〜10、半径は 1〜10 にしてください / 多角形の頂点は「x y」の形で 3〜8 行書いてください (-12〜12) / 辺が交わらない多角形にしてください (check with exact integer arithmetic that the polygon is simple: no two non-adjacent edges share a point, no two adjacent edges overlap, no two equal vertices). parse returns { c: [x, y], r, p: [[x, y], ...] }. inputHelp: 1 行目に円「中心の x 中心の y 半径」、続けて多角形の頂点「x y」を周の順に 1 行ずつ (3〜8 個)。
Presets: 基本の例 (0 0 5 / -7 -3 / 4 -6 / 7 2 / 1 3 / -2 7); 円が中にある (0 0 3 / -8 -6 / 8 -6 / 0 9); 中心が外にある (-2 0 6 / 1 -5 / 9 -2 / 8 5 / 2 4); へこみがある (0 0 6 / -8 -5 / 8 -5 / 8 6 / 0 -1 / -8 6).
Random: circle (0, 0, random 3..7); 6 vertices at the angles 60 * i + random(0..40) degrees with the distance random 3..10 from the origin, rounded to integers; retry until the polygon is simple.
Method per edge with a = p_i - c, b = p_{i+1} - c, q(t) = a + t (b - a): solve |q(t)|^2 = r^2 (A = |b - a|^2, B = a·(b - a), C = |a|^2 - r^2, disc = B^2 - A C). If disc <= 0 the edge has no part inside. Otherwise t1 = (-B - sqrt(disc)) / A, t2 = (-B + sqrt(disc)) / A, lo = max(0, t1), hi = min(1, t2); if lo >= hi there is no part inside. With a part inside: the triangle area is cross(q(lo), q(hi)) / 2, the sector area is S(a, q(lo)) (only if lo > 0) + S(q(hi), b) (only if hi < 1); without a part inside: triangle area 0, sector area S(a, b). S(u, v) = r^2 * atan2(cross(u, v), dot(u, v)) / 2.
Number format fmt(x): rounded to 2 decimals without trailing zeros, never '-0'.
Views: plane '円と多角形' (circles: the circle, state ''; points: the center 'cur' with label 'O', the polygon vertices '' with label = the index; polygons, in this order: the polygon itself with state ''; in an edge step the triangle O q(lo) q(hi) 'active' and every sector 'range' as a polygon: O followed by 13 points on the arc from the direction of u to the direction of v; lines: in an edge step the edge 'now'); table '辺ごとの符号つき面積' (head ['三角形', '扇形', '計'], one row per edge named `${i}-${j}`; cells null until computed, then fmt values; the row of the current edge 'active'); list '面積の和' (one item, fmt of the running sum; empty before the first edge).
Steps: first at [] `円の中心 O と ${N} 本の辺を見る。`; per edge at [each, cross, tri, sector] one message: if a part is inside and lo = 0 and hi = 1: `辺 ${i}-${j} は全部が円の中。三角形の面積 ${fmt(tri)} を足す。`; if a part is inside and some part is outside: `辺 ${i}-${j} は一部が円の中。三角形 ${fmt(tri)} と扇形 ${fmt(sec)} を足す。`; if nothing is inside: `辺 ${i}-${j} は円の外。扇形 ${fmt(sec)} を足す。`; last at [end] `和の絶対値 ${fmt(Math.abs(sum))} が共通部分の面積。`
Result: Math.abs(sum) (a number, not rounded).

## 愚直解
input: { c: [x, y], r, p: [[x, y], ...] }, module.exports = (input, result). Integrate numerically: cut the x range [cx - r, cx + r] into 20000 strips of equal width; for the middle x of a strip the circle covers y from cy - h to cy + h with h = sqrt(r^2 - (x - cx)^2); the polygon covers the intervals between consecutive sorted y values of its edges at that x (an edge counts if exactly one of its ends has x-coordinate > x); sum the lengths of the intersections times the strip width. If Math.abs(result - sum) > 0.02 return a string with the sum, otherwise return result itself.
