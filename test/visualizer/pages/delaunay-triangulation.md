title: ドロネー三角形分割 (Bowyer–Watson 法)
lead: 点を 1 つずつ足し、外接円の中に新しい点が入ってしまう三角形を消して、できた穴をその点につなぎ直す。
source: Geometry/delaunay-triangulation.hpp
complexity: O(N^2)

## 定義
平面の N 点を頂点とする三角形で凸包をすき間なく埋めることを三角形分割という。どの三角形の外接円の中にもほかの点がないものを、ドロネー三角形分割という。三角形の最小の角が一番大きくなる分割で、ボロノイ図の隣り合う点を結んだ図にもなる。ユークリッド距離の最小全域木の辺は、必ずこの中にある。

Bowyer–Watson 法では、まず全部の点を囲む十分大きい三角形 (外枠) を 1 つ置き、点を 1 つずつ足していく。新しい点 p が外接円の中に入る三角形は条件を破るので消す。消えたところは 1 つの多角形の穴になる。その縁の辺と p を結んだ三角形で埋めると、また条件を満たす。最後に、外枠の頂点を使う三角形を消す。

## 疑似コード
init|全部の点を囲む大きい三角形 (外枠) を置く
bad|点 p ごとに: 外接円の中に p が入る三角形を全部消す
fill|  穴の縁の辺それぞれと p を結んで、新しい三角形を作る
end|外枠の頂点を使う三角形を消す

## 用語
外接円: 三角形の 3 頂点を通る円。
外枠: 計算のために置く、全部の点を囲む大きい三角形。

## 凡例
polygon active: 外接円に p が入るので消す三角形
polygon done: 新しくできた三角形 / 答えの三角形
edge range: 消す三角形の外接円
edge skip: 外枠の頂点につながる辺
point cur: いま足す点 p
point done: 足し終えた点
cell active: 消す三角形 / 新しくできた三角形

## 問題
- [Library Checker - Euclidean MST](https://judge.yosupo.jp/problem/euclidean_mst) ドロネー三角形分割の辺だけで最小全域木を作る (点が多いので O(N log N) の分割が要る)

## 実装
Input: Viz.parsePoints(text, { min: 3, max: 10, lo: 0, hi: 20 }); Viz.fail('同じ点は 1 回だけ書いてください') for duplicates; Viz.fail('全部の点が 1 直線上にあると三角形ができません') if all points are collinear. parse returns the array of [x, y]. inputHelp: 点「x y」を 1 行ずつ (3〜10 個、0〜20、重複なし)。
Presets: 基本の例 (3 4 / 16 2 / 10 9 / 18 13 / 5 15 / 12 18 / 2 10); 凸な位置 (5 1 / 14 2 / 19 9 / 15 17 / 6 18 / 1 10); 格子 (2 2 / 10 2 / 18 2 / 2 12 / 10 12 / 18 12).
Random: 8 distinct random points in 0..20.
Exact arithmetic with BigInt. Vertices 0..N-1 are the points, N, N+1, N+2 the outer triangle (-3000000, -3000000), (3000000, -3000000), (0, 3000000). Triangles are index triples in counter-clockwise order. p is inside the circumcircle of (a, b, c) iff det | ax-px ay-py (ax-px)^2+(ay-py)^2 ; same for b ; same for c | > 0 (strictly).
Per point: bad = the triangles with p strictly inside the circumcircle; the border = the directed edges (u, v) of bad triangles whose reverse (v, u) is not an edge of a bad triangle; remove the bad triangles; add the triangle (u, v, p) for every border edge, skipping it if the three points are collinear (cross product 0).
Views: plane '三角形' (points: the N points with label = index, 'cur' the current point, 'done' the points already added, '' the others; never the outer vertices; polygons: the triangles without outer vertices: in a bad step the bad ones 'active' and the others ''; in a fill step the new ones 'done' and the others ''; in the last step all 'done'; lines: for every triangle edge between a real point a and an outer vertex o one segment 'skip' from a in the direction of o with length 6 (each such edge once), none in the last step; circles: in a bad step the circumcircles of the bad triangles without outer vertices (center and radius as floating point numbers), none in the other steps); list '三角形' (vertical; the triangles without outer vertices as `${a}, ${b}, ${c}` with the indices sorted ascending, the list sorted by these indices; in a fill step the new ones 'active'; the other ones '').
Steps: first at [init] `全部の点を囲む外枠の三角形を置く。`; per point at [bad] `点 ${p}: 外接円の中に点 ${p} が入る三角形は ${k} 個 (うち外枠につながるものが ${o} 個)。これを消す。`; then at [fill] `穴の縁の辺 ${m} 本と点 ${p} を結んで、三角形を ${m2} 個作る。`; last at [end] `外枠につながる三角形を消す。残った ${count} 個がドロネー三角形分割。`
Note: the bad step is emitted before the bad triangles are removed from the views, the fill step after the new ones are added.
Result: the array of the triangles as [a, b, c] with a < b < c, sorted.

## 愚直解
input: array of [x, y] (distinct, not all collinear), module.exports = (input, result). result is an array of index triples. Check with exact integers (return a string with the reason if a check fails, otherwise result itself): every triple has 3 different valid indices and a non-zero area; no input point is strictly inside the circumcircle of any triangle (in-circle determinant with the orientation made counter-clockwise); no two triangles are equal; the sum of twice the absolute areas equals twice the area of the convex hull of all points (monotone chain); every input point is a vertex of at least one triangle.
