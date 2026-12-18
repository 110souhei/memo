title: 凸多角形の切断
lead: 凸多角形を直線で切り、直線の左側に残る部分を、頂点を 1 周見るだけで求める。
source: Geometry/convex-polygon-cut.hpp
complexity: O(N)

## 定義
反時計回りに頂点を並べた凸多角形と、点 P から点 Q へ向かう直線がある。多角形のうち、直線の左側 (直線の上も含む) にある部分を求める。残る部分も凸多角形になる。

頂点を順に見て、左側にあれば残す。となり合う 2 頂点が直線をはさんで反対側にあれば、その辺と直線の交点を加える。左右の判定には外積を使う。(Q - P) × (A - P) が正なら A は左側、負なら右側、0 なら直線の上にある。

何本もの直線で順に切っていくと、「すべての直線の左側」という領域 (半平面の共通部分) も求まる。

## 疑似コード
init|残す頂点の列を空にする
side|各頂点 A について (次の頂点を B とする): 左右を外積で調べる
keep|    A が左側か直線の上なら: A を加える
drop|    A が右側なら: 加えない
cross|    A と B が直線をはさんで反対側なら: 辺 AB と直線の交点を加える
end|できた列が、残る多角形

## 用語
外積: 2 つのベクトル (a, b), (c, d) に対する ad - bc。2 つ目が 1 つ目の左側を向いていれば正になる。
半平面: 直線で分けた平面の片側。

## 凡例
point active: 左側の頂点
point off: 右側の頂点
point cur: いま見ている頂点
point done: 残る多角形の頂点
edge alt: 切る直線
edge now: いま見ている辺
polygon range: 元の多角形
polygon done: 残る多角形

## 問題
- [AOJ CGL_4_C - Convex Cut](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_4_C) そのまま (残る面積を答える)

## 実装
Input text: the first line "px py qx qy" (the line from P to Q, integers 0..50, P != Q), then 3..10 lines "x y" (integers 0..50), the vertices of a strictly convex polygon in counter-clockwise order. Write the parser in algo.js: Viz.fail('1 行目は切る直線の 2 点「px py qx qy」を 0〜50 の整数で書いてください') / Viz.fail('P と Q は違う点にしてください'), the rest through Viz.parsePoints(rest, { min: 3, max: 10, lo: 0, hi: 50 }); every consecutive triple must have cross product > 0 and the polygon must wind only once (the sum of the signed area equals the area of its convex hull; it is enough to check that for every edge all other vertices are strictly on the left), else Viz.fail('頂点は凸多角形になるように、反時計回りに書いてください'). parse returns { p: [px, py], q: [qx, qy], poly: [[x, y], ...] }. inputHelp: 1 行目に切る直線の 2 点「px py qx qy」、続けて凸多角形の頂点「x y」を反時計回りに 1 行ずつ (0〜50 の整数)。P から Q へ向かって左側を残す。
Presets: 基本の例 (5 10 45 35 / 10 8 / 30 4 / 46 18 / 42 38 / 22 46 / 6 30); 頂点を通る (10 10 40 40 / 10 10 / 40 10 / 40 40 / 10 40); 全部残る (2 2 48 2 / 12 10 / 38 12 / 30 40); 全部消える (48 2 2 2 / 12 10 / 38 12 / 30 40).
Random: the convex hull (counter-clockwise, without collinear points) of 9 random points 5..45, repeated until it has at least 4 vertices; P and Q random different points 10..40.
Views: plane '平面' (points: the vertices of the polygon: after their side is known 'active' (left or on the line) or 'off' (right), plus 'cur' for A; then the points of the result so far with state 'done'; lines: the cutting line extended to the border of the square 0..50 as 'alt', the edge AB 'now'; polygons: the original polygon 'range', in the last step also the result 'done' if it has at least 3 points); list '残す頂点の列' (items `(${x}, ${y})` with at most 2 decimals, state done).
Steps: first at [init] `点 P(${px}, ${py}) から Q(${qx}, ${qy}) へ向かう直線で切り、左側を残す。`; per vertex A = number i with next vertex B: at [side, keep] `頂点 ${i}: 外積は ${c} で${正なので左側 or 0 なので直線の上}。残す。` or at [side, drop] `頂点 ${i}: 外積は ${c} で負なので右側。残さない。`; if the cross products of A and B have strictly opposite signs at [cross] `頂点 ${i} と ${j} は直線をはさんで反対側。交点 (${x}, ${y}) を加える。`; last at [end] `残る多角形の面積は ${area}。` (2 decimals; fewer than 3 points: 0).
Result: Number(area.toFixed(3)) (0 if fewer than 3 points).

## 愚直解
input: { p, q, poly } (strictly convex polygon, counter-clockwise; keep the part on the left of the directed line p -> q, the line included). Result: the area of the kept part, Number(area.toFixed(3)). Method: side(a) = cross(q - p, a - p); collect all vertices with side >= 0 and, for every edge with strictly opposite signs, the intersection point by linear interpolation; sort the points by angle around their mean and use the shoelace formula; fewer than 3 points give 0; never return -0.
