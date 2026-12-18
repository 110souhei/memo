title: 凸多角形どうしの距離
lead: 2 つの凸多角形の距離を、「差の多角形」と原点の距離に直す。重なっていれば 0 になる。
source: Geometry/convex-polygon-distance.hpp
complexity: O(N + M)

## 定義
2 つの凸多角形 P と Q について、P の点と Q の点の距離の最小値を求める。重なっていれば 0 とする。

P の点 p と Q の点 q の距離は、ベクトル p − q の長さである。そこで、p − q を全部集めた図形 P − Q (ミンコフスキー差) を考える。P − Q は、P と、Q を原点について反対にした −Q を足し合わせたもので、やはり凸多角形になる。

求める距離は、P − Q と原点の距離に等しい。P と Q が重なっていれば p = q となる組があるので、原点が P − Q の中に入る。

P − Q の周は、P の辺と −Q の辺を、向き (偏角) の順に並べてつないだものになる。どちらの辺も、もともと偏角の順に並んでいるので、2 つの列を併合するだけで O(N + M) で作れる。

## 疑似コード
neg|Q を原点について反対にして、−Q を作る
start|どちらも、一番下 (同じ高さなら左) の頂点から始める
merge|辺の向きが先に来る方を選び、P − Q の周につなぐ
inside|原点が P − Q の中にあれば、距離は 0
dist|P − Q の各辺と原点の距離の最小値が答え

## 用語
ミンコフスキー差: 2 つの図形から 1 点ずつ取った差 p − q を、全部集めた図形。
偏角: ベクトルの向きを、右向きから反時計回りに測った角度。

## 凡例
polygon active: 凸多角形 P
polygon range: 凸多角形 Q
edge now: いまつなぐ辺
edge done: P − Q の周
point cur: 原点
edge alt: 一番近い所への線
cell active: いまつないだ辺

## 問題
- [AOJ CGL_2_D - Distance](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_2_D) 線分どうしの距離。つぶれた凸多角形どうしの距離とみなせる

## 実装
Input text: the vertices of P, one "x y" per line (3..7 lines, integers 0..40), a line with only "-", then the vertices of Q (3..7 lines). Both strictly convex, counter-clockwise. Write the parser yourself with Viz.fail: P の頂点、「-」だけの行、Q の頂点の順に書いてください / 頂点は「x y」の形で 3〜7 行ずつ書いてください (0〜40 の整数) / どちらも凸多角形になるように、反時計回りに書いてください (every other vertex is strictly on the left of every edge). parse returns { p, q } (arrays of [x, y]). inputHelp: P の頂点「x y」を反時計回りに 1 行ずつ、「-」だけの行、続けて Q の頂点 (どちらも 3〜7 個、0〜40 の整数)。
Presets: 基本の例 (2 4 / 12 2 / 16 10 / 8 16 / 2 12 / - / 24 18 / 34 16 / 36 28 / 26 30); 重なっている (5 5 / 25 8 / 18 24 / - / 15 12 / 35 14 / 30 32 / 14 28); 辺と辺が向き合う (2 2 / 12 2 / 12 14 / 2 14 / - / 20 6 / 32 4 / 34 20 / 20 18).
Random: P = the strict convex hull of 6 random points in 0..18 x 0..18, Q = the strict convex hull of 6 random points in [a, a + 18] x [b, b + 18] with a random 4..22, b random 4..22; retry until both have at least 3 vertices.
Merge: A = P rotated so that it starts with the lowest (then leftmost) vertex, B = -Q rotated in the same way; R = [A[0] + B[0]]; i = j = 0; while i < n or j < m: compare the edge vectors ea, eb by cross(ea, eb): if j = m or (i < n and cross > 0) take ea; if i = n or (j < m and cross < 0) take eb; if cross = 0 add both at once; append the new point (the last one equals the first one and is dropped).
Views: plane 'P と Q' (polygons: P 'active', Q 'range'; lines: in a merge step the edge of P used 'now', or the edge of Q used 'now'; in the last step the segment between the two nearest points of P and Q 'alt' if the distance is > 0); plane 'P − Q' (points: the origin 'cur' with label 'O', the points of R so far with state ''; lines: the edges of R so far 'done', the one added in this step 'now'; in the last step the line from the origin to the nearest point of the border 'alt' if the distance is > 0; polygons: when closed, R with state ''); table '辺の列' (head 0..max(n, m)-1, rows 'P の辺' and '−Q の辺' with the vectors as `(${dx}, ${dy})` in the rotated order, null when absent; used edges 'done', the one used in this step 'active').
Nearest points of P and Q: take the minimum over all pairs of a vertex of one polygon and an edge of the other.
Steps: first at [neg] `Q を原点について反対にした −Q を考える。`; at [start] `どちらも一番下の頂点から始める。P − Q の最初の点は (${x}, ${y})。`; per merge at [merge] `${P or −Q} の辺 (${dx}, ${dy}) の方が先。P − Q につなぐ。` or, if both, `2 つの辺の向きが同じなので、まとめてつなぐ。`; then at [inside] `原点は P − Q の中にある。重なっているので、距離は 0。` (stop; the border counts as inside) or at [inside] `原点は P − Q の外にある。`; then at [dist] `原点と P − Q の辺の距離の最小値は ${d}。これが答え。` (3 decimals)
Result: the distance (a number, not rounded).

## 愚直解
input: { p, q }, module.exports = (input, result). If any edges of p and q intersect (exact integer orientation tests, touching counts) or one vertex of one polygon lies inside the other, the distance is 0; otherwise the minimum over all pairs (vertex of one polygon, edge of the other) of the point-segment distance. If Math.abs(result - distance) <= 1e-6 return result, otherwise return the distance.
