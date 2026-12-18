title: 点と多角形の内外判定
lead: 点から右へ伸ばした半直線が、多角形の辺と何回交わるかを数える。奇数回なら内側。
source: Geometry/polygon.hpp
complexity: 1 点につき O(N)

## 定義
自己交差しない多角形と点 q があるとき、q が内側か外側か辺の上かを判定する。q から右へ半直線を伸ばすと、内側の点からは外へ出るまでに辺を奇数回、外側の点からは偶数回横切る。

頂点をちょうど通るときに 2 回数えないように、辺の両端のうち「片方だけが q より上にある」ときだけ交わったと数える (端の y が q と同じ点は下側とみなす)。交点の x が q より右なら 1 回と数える。辺の上にあるかは、外積が 0 で、q が辺の両端の間にあるかで調べる。面積は、ガウスの靴ひも公式 |Σ p_i × p_{i+1}| / 2 で求まる。

## 疑似コード
area|面積 ← |Σ (p_i × p_{i+1})| / 2 (ガウスの靴ひも公式)
query|点 q について: 交わった回数 ← 0
on|    各辺 p_i p_{i+1} について: q が辺の上なら「辺の上」で終わり
cross|    片方の端だけが q より上で、交点が q より右なら: 回数 + 1
ans|    回数が奇数なら内側、偶数なら外側

## 用語
外積: (x1, y1) × (x2, y2) = x1 y2 - y1 x2。

## 凡例
point cur: 調べている点
edge now: 右への半直線
edge done: 半直線と交わった辺

## 問題
- [AOJ CGL_3_C - Polygon-Point Containment](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_3_C) このページと同じ判定 (内側 2、辺の上 1、外側 0)
- [AOJ CGL_3_A - Area](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_3_A) 多角形の面積
- [ABC296 G - Polygon and Points](https://atcoder.jp/contests/abc296/tasks/abc296_g) 凸多角形なら二分探索で O(log N)

## 実装
Input text: lines "x y" (the polygon vertices in order, 3..10, 0..20) and lines "in x y" (query points, 1..5, 0..20). Write the parser yourself with Viz.fail: 頂点は「x y」、調べる点は「in x y」の形で書いてください / 座標は 0〜20 にしてください / 頂点を 3〜10 個、調べる点を 1〜5 個書いてください / 自己交差しない多角形にしてください (check every pair of non-adjacent edges with the exact segment intersection test, and that the area is not 0). parse returns { poly, qs }. inputHelp: 多角形の頂点「x y」を順に 1 行ずつ (3〜10 個、自己交差しないもの、0〜20)。調べる点は「in x y」。
Presets: 基本の例 (2 2 / 12 2 / 12 8 / 7 5 / 2 12 / in 4 4 / in 9 7 / in 12 5 / in 4 10 / in 10 10); 頂点の高さ (0 0 / 10 4 / 0 8 / 5 4 / in 2 4 / in 7 4 / in 12 4); 凸でない (0 0 / 16 0 / 16 16 / 12 16 / 12 4 / 4 4 / 4 16 / 0 16 / in 8 10 / in 2 10 / in 8 2).
Random: a random simple polygon: 7 points 0..20 sorted by angle around their centroid (retry until simple and area > 0), 3 random query points 0..20.
Views: plane '平面' (polygon of the vertices state ''; lines: in a query the ray from q to (22, q.y) 'now', the edges crossed so far in this query (as lines) 'done'; points: the vertices with label = index, the current q 'cur' with label 'q'); list '答え' (one item per finished query: '内側', '辺の上' or '外側', state done).
Steps: first at [area] `面積は ${A}。` (A = |Σ| / 2, possibly .5); per query at [query] `点 (${x}, ${y}) から右へ半直線を伸ばす。`; per crossing edge at [cross] `辺 ${i} - ${j} と交わる。${k} 回目。`; if q is on an edge at [on] `点は辺 ${i} - ${j} の上にある。` (then this query ends); else at [ans] `交わったのは ${k} 回で、${'奇数なので内側' or '偶数なので外側'}。`
Result: { area2: twice the area (integer), ans: array of 2 (inside), 1 (on an edge), 0 (outside) }.

## 愚直解
input: { poly, qs }. area2 = |Σ cross(p_i, p_{i+1})|. For each q: if q is on some edge (cross 0 and inside the bounding box of the edge) then 1; else the winding number by summing the signed quadrant changes of the vertices around q (integer arithmetic): non-zero → 2, zero → 0. Result: { area2, ans }.
