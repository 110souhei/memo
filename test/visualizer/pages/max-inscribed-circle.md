title: 凸多角形の最大内接円
lead: 半径 r の円が入るかは、全部の辺を内側へ r だけ動かして、領域が残るかで決まる。r を二分探索する。
source: Geometry/max-inscribed-circle.hpp
complexity: O(N × 反復回数)

## 定義
凸多角形の中に入る円のうち、半径が最大のものを求める。言いかえると、一番近い辺までの距離が最大になる点を多角形の中で探す。

中心 c、半径 r の円が多角形に入るのは、c からどの辺までの距離も r 以上のとき。これは、全部の辺を内側へ r だけ平行移動した半平面の共通部分に c があることと同じ。r を大きくすると共通部分は小さくなっていくので、空でない最大の r を二分探索で求める。

凸多角形の辺はもともと角度の順に並んでいるので、半平面の共通部分は O(N) で求まる。このページでは、動かした辺で多角形を 1 本ずつ切って共通部分を作る。

## 疑似コード
init|lo = 0 (必ず入る)、hi = 大きい値 (入らない)
mid|r = (lo + hi) / 2 とし、全部の辺を内側へ r だけ動かす
ok|  共通部分が残る: 半径 r の円は入る。lo = r
ng|  共通部分が空: 入らない。hi = r
end|lo が最大の半径、共通部分の点が中心

## 用語
半平面: 直線で平面を 2 つに分けた片側。

## 凡例
polygon active: 辺を内側へ動かして残った領域 (中心を置ける場所)
edge alt: 内側へ r だけ動かした辺
point cur: 円の中心
cell active: いま調べた半径

## 問題
- [AOJ 1283 - Most Distant Point from the Sea](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=1283) 凸多角形の島で、海から最も遠い点までの距離 (そのまま解ける)

## 実装
Input: Viz.parsePoints(text, { min: 3, max: 10, lo: 0, hi: 20 }) = the vertices of a strictly convex polygon in counter-clockwise order; Viz.fail('頂点は、反時計回りの狭義の凸多角形になる順に書いてください') unless every three consecutive vertices (cyclic) have cross product > 0 and the polygon goes around only once (for every edge all other vertices are strictly to the left). parse returns the array of [x, y]. inputHelp: 凸多角形の頂点「x y」を反時計回りに 1 行ずつ (3〜10 個、0〜20)。
Presets: 基本の例 (2 3 / 13 1 / 19 8 / 16 16 / 6 18 / 1 11); 三角形 (1 1 / 19 1 / 1 14); 細長い (0 8 / 18 5 / 20 8 / 2 11).
Random: the strict convex hull (counter-clockwise) of 9 random distinct points in 0..20, retried until it has at least 4 vertices.
Method: shrink(r): start with the polygon; for every edge (a, b) with unit inner normal n = (-(b - a).y, (b - a).x) / |b - a| keep the part with (p - a)·n >= r (clip the current polygon by this half-plane, Sutherland–Hodgman, floating point). The region is empty if fewer than 1 point remain. lo = 0, hi = 10.5 (the polygon lies in a 20 × 20 square, so the radius is at most 10). 12 shown rounds, then 60 more rounds that are not shown.
Center for lo: the average of the vertices of shrink(lo).
Number format fmt(x): 3 decimals without trailing zeros.
Views: plane '多角形と円' (polygons: the polygon with state '', then in a round step shrink(r) 'active' if it is not empty; lines: in a round step for every edge the segment moved by r to the inside (both ends moved by r * n) 'alt'; circles: in a round step in which the circle fits, the circle with radius r around the average of the vertices of shrink(r); after a round in which it does not fit, and in the last step, the circle with radius lo around the center for lo (nothing while lo = 0); points: the center of the drawn circle 'cur'); table '二分探索' (head ['lo', 'hi', 'r', '入るか'], one row per shown round so far named `${k} 回目` with the values of lo and hi before the round, r, and '入る' or '入らない'; the row of the current round 'active'); list '最大の半径' (empty until the last step, then fmt(lo)).
Steps: first at [init] `半径 0 なら必ず入る。10.5 は入らない。この間を二分探索する。`; per shown round, after the update of lo or hi, at [mid, ok] `r = ${fmt(r)}: 辺を動かしても領域が残る。半径 ${fmt(r)} の円は入るので lo = ${fmt(r)}。` or at [mid, ng] `r = ${fmt(r)}: 領域がなくなる。入らないので hi = ${fmt(r)}。`; last (after 60 more rounds) at [end] `あと 60 回くり返すと、最大の半径は ${fmt(lo)}、中心は (${fmt(cx)}, ${fmt(cy)})。`
Result: lo (a number, not rounded).

## 愚直解
input: array of [x, y] (strictly convex, counter-clockwise), module.exports = (input, result). f(x, y) = the minimum over all edges of the signed distance to the edge line (positive inside) is concave. Maximize it with a ternary search over x in [0, 20] (100 rounds) around an inner ternary search over y in [0, 20] (100 rounds). If Math.abs(result - best) > 1e-4 return a string with best, otherwise return result itself.
