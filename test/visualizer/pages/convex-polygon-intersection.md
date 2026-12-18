title: 凸多角形の共通部分 (Sutherland–Hodgman)
lead: 多角形 A を、B の辺を延ばした直線で 1 本ずつ切っていく。B の全部の辺で切り終えた残りが共通部分になる。
source: Geometry/convex-polygon-intersection.hpp
complexity: O(NM)

## 定義
凸多角形 A, B の共通部分 (両方に含まれる部分) は、凸多角形か空になる。B は「各辺の左側」という M 個の半平面の共通部分なので、A をその半平面で順に切っていけば共通部分が残る。

凸多角形を 1 つの半平面で切るには、周に沿って頂点を見て、内側にある頂点と、辺が境界線をまたぐ点 (辺と直線の交点) を残せばよい。1 回 O(頂点数) で、B の M 本の辺で切るので O(NM)。

## 疑似コード
init|P = A から始める
edge|B の辺 b_j → b_{j+1} を延ばした直線の左側だけを残すように、P を切る
keep|  P の各辺 p → q について: p が左側 (直線の上を含む) なら p を残す
cross|  p と q が直線の反対側にあれば、辺と直線の交点を残す
area|最後に残った P が共通部分。その面積を求める

## 凡例
polygon done: A (色 1) と B (色 2)
point done: A と B の頂点
polygon active: 切っている途中の P
edge now: 切る直線
point cur: 新しくできた交点

## 問題
- [AOJ CGL_4_C - Convex Cut](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_4_C) 凸多角形を 1 本の直線で切る (このページの 1 回分)

## 実装
Input text: first line "N M" (3 <= N, M <= 6), then N lines "x y" of A and M lines "x y" of B, each counter-clockwise, integers 0 <= x, y <= 12. Write the parser yourself with Viz.fail: 1 行目に「N M」を書いてください (3〜6) / 頂点は「x y」の形で ${N + M} 行書いてください / 座標は 0〜12 にしてください / A は反時計回りの凸多角形にしてください (3 点が一直線に並ばないように) / B は反時計回りの凸多角形にしてください (3 点が一直線に並ばないように). (Convex check: every three consecutive vertices, cyclically, have cross product > 0.) parse returns { A, B } (arrays of [x, y]). inputHelp: 1 行目に「N M」、続けて A の頂点を N 行、B の頂点を M 行 (どちらも反時計回りの凸多角形、0〜12)。
Presets: 基本の例 (4 3 / 1 1 / 8 1 / 8 7 / 1 7 / 4 3 / 11 5 / 5 10); 片方が中にある (3 4 / 4 4 / 7 5 / 5 7 / 1 1 / 10 1 / 10 10 / 1 10); 交わらない (3 3 / 0 0 / 3 0 / 0 3 / 6 6 / 10 6 / 6 10).
Random: A and B = the strict convex hulls (counter-clockwise, no collinear vertices) of 5 random points in 0..12 each; retry until both have at least 3 vertices.
Run: P = A (floating point). For each edge j of B (a = B[j], b = B[(j + 1) % M]): side(p) = cross(b - a, p - a); the new P: for each edge p → q of P (cyclic): if side(p) >= 0 keep p; if side(p) * side(q) < 0 add the intersection point p + (q - p) * side(p) / (side(p) - side(q)). Remove consecutive duplicate points (distance < 1e-9). If P has fewer than 3 points, it is empty: stop cutting.
Views: plane '平面' (polygons: A 'done' group 0, B 'done' group 1, P 'active' while it has at least 3 points; lines: in an edge step, the line through B[j] and B[(j + 1) % M] drawn from a - 30 (b - a) to a + 30 (b - a), 'now'; points: the points of P without label, the intersection points created in this step 'cur', the others ''); list 'P の頂点' (`(${x}, ${y})` with at most 2 decimals, trailing zeros removed, e.g. 3.5 or 2.33).
Steps: first at [init] `P = A (${N} 角形) から始める。`; per edge of B at [edge, keep, cross] `B の辺 ${j} → ${(j + 1) % M} の左側だけを残す。P は ${k} 角形になった。` (append `交点が ${c} 個できた。` when c > 0; if P became empty instead `B の辺 ${j} → ${(j + 1) % M} の左側だけを残すと、P は空になった。` and no further edges); last at [area] `共通部分は ${k} 角形で、面積は ${area}。` (area with at most 2 decimals) or `共通部分はない。面積は 0。`
Result: the area of the intersection rounded to 6 decimals (Math.round(area * 1e6) / 1e6), 0 when empty.

## 愚直解
input: { A, B }. Collect the candidate points: the vertices of A inside or on B, the vertices of B inside or on A, and the intersection points of every edge of A with every edge of B (segment-segment intersection, skip parallel pairs). Remove duplicates (distance < 1e-9). If fewer than 3 points remain, the area is 0. Otherwise sort them by angle around their average point and compute the area with the shoelace formula. Result: Math.round(area * 1e6) / 1e6.
