title: 耳の切り落とし (多角形の三角形分割)
lead: 多角形の「耳」を見つけて三角形として切り落とすことを、三角形が 1 つになるまでくり返す。
source: Geometry/ear-clipping.hpp
complexity: O(N^3) (このページの素直な形。耳の候補を持ち回ると O(N^2))

## 定義
辺どうしが交わらない多角形 (単純多角形) を、頂点どうしを結ぶ対角線で N − 2 個の三角形に分ける。

頂点 v が耳であるとは、v で内側へ凸に曲がり (反時計回りなら左に曲がり)、三角形 (前の頂点, v, 次の頂点) の中や周の上に、ほかの頂点がないことをいう。4 頂点以上の単純多角形には必ず耳が 2 つ以上ある (2 つの耳の定理)。耳を切り落としても単純多角形のままなので、くり返せば三角形に分けられる。

## 疑似コード
orient|頂点が反時計回りに並ぶようにそろえる
scan|残っている頂点 v を順に見て、耳かどうか調べる
convex|  前 → v → 次 が左に曲がる (内側へ凸) か
inside|  三角形 (前, v, 次) の中や周の上に、ほかの頂点がないか
clip|耳なら三角形 (前, v, 次) を答えに加え、v を取り除く
end|残った 3 頂点が最後の三角形

## 用語
単純多角形: となり合う辺以外の辺どうしが交わらない (触れもしない) 多角形。

## 凡例
polygon done: 切り落とした三角形 (色は順番)
polygon range: 調べている三角形
point cur: 調べている頂点 v
point active: 三角形の中にある頂点
point off: 取り除いた頂点

## 問題
- [AOJ CGL_3_A - Area](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_3_A) 多角形の面積 (三角形に分けて足してもよい)

## 実装
Input: Viz.parsePoints(text, { min: 3, max: 10, lo: 0, hi: 20 }); Viz.fail with '同じ点は 1 回だけ書いてください' (duplicates) / 'となり合う 3 頂点が一直線に並ばないようにしてください' (cross product 0 for three consecutive vertices, cyclically) / '辺が交わらない多角形にしてください' (two non-adjacent edges intersect or touch). parse returns the array of [x, y]. inputHelp: 多角形の頂点「x y」を周に沿って 1 行ずつ (3〜10 個、0〜20、向きはどちらでもよい)。
Presets: 基本の例 (0 0 / 10 0 / 10 8 / 6 4 / 3 9 / 0 6); くし形 (0 0 / 12 0 / 12 8 / 9 3 / 6 8 / 3 3 / 0 8); 凸多角形 (時計回り) (0 6 / 6 10 / 12 6 / 10 0 / 2 0).
Random: 7 distinct random points in 0..20 sorted by Math.atan2 around their average point; retry until the polygon passes the parse checks.
Run: rem = the vertex indices, reversed if the signed area is negative (so that they are counter-clockwise). While rem has more than 3 vertices: look at the vertices of rem in list order from the first; for v with neighbours p (before) and q (after) in rem (cyclic): if cross(v - p, q - v) <= 0 it is not convex; else if some other vertex of rem (not p, v, q) is inside the triangle or on its boundary it is not an ear; otherwise clip v (remove it from rem), output [p, v, q], and start the next round from the first vertex of rem again.
Views: plane '多角形' (polygons: the clipped triangles 'done' with group = (their order) % 8, the remaining polygon (the vertices of rem) '', the triangle (p, v, q) being checked 'range'; points: every vertex with label = its index; removed vertices 'off', v 'cur', a vertex found inside the triangle 'active'); list '三角形' (`${p}-${v}-${q}` per clipped triangle, state done with the same group).
Steps: first at [orient] `頂点は反時計回りに並んでいる。` or `頂点が時計回りなので、逆の順にする。`; per vertex looked at: not convex at [scan, convex] `頂点 ${v}: ${p} → ${v} → ${q} は右に曲がるので、耳ではない。`; convex but a vertex inside at [scan, convex, inside] `頂点 ${v}: 三角形 ${p}-${v}-${q} の中に頂点 ${w} があるので、耳ではない。` (w = the first such vertex in rem order); an ear at [scan, convex, inside, clip] `頂点 ${v} は耳。三角形 ${p}-${v}-${q} を切り落とす。`; last at [end] `残った ${a}-${b}-${c} が最後の三角形。三角形は ${N - 2} 個。` (the last triangle is added to the answer and drawn as done in this step)
Result: the array of the triangles [p, v, q] (original vertex indices) in the order they were added, the last one included.

## 愚直解
`(input, result)`: input is the array of vertices. Check that result is an array of N - 2 triangles of three distinct vertex indices 0..N-1; the doubled area of every triangle is non-zero; the sum of the absolute doubled areas equals the absolute doubled area of the polygon (shoelace formula, integers); every side (a, b) of every triangle is either a polygon edge or a diagonal inside the polygon: its midpoint is strictly inside the polygon (ray casting) and the segment a-b does not touch any polygon edge except at a and b (no crossing, no other vertex on it). Return result when all hold, otherwise a string with the reason.
