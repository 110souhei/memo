title: ボロノイ図
lead: 平面を「どの点が一番近いか」で塗り分ける。点ごとに、ほかの点との垂直二等分線で領域を切っていく。
source: Geometry/voronoi-diagram.hpp
complexity: O(N^2) (このページの方法は、切るたびに頂点を全部見るので O(N^2 × 頂点数))

## 定義
平面に N 個の点 (母点) があるとき、母点 i が一番近い場所の集まりを、母点 i のボロノイ領域という。全部の母点の領域で平面を分けた図がボロノイ図である。

i に j より近い場所は、i と j の垂直二等分線で分けた i の側の半平面になる。よって母点 i の領域は、ほかの全部の j についての半平面の共通部分で、必ず凸になる。大きい長方形から始めて、二等分線で 1 本ずつ切っていけば求まる。

2 つの領域が辺で接する母点どうしを結ぶと、ドロネー三角形分割になる。

## 疑似コード
start|母点 i ごとに: 領域を、全体を囲む長方形にする
cut|  ほかの母点 j ごとに: i と j の垂直二等分線で切り、i に近い側だけを残す
cell|  残った凸多角形が i の領域
end|全部の領域を合わせるとボロノイ図になる

## 用語
母点: ボロノイ図のもとになる点。
垂直二等分線: 2 点を結ぶ線分の真ん中を通り、線分に垂直な直線。2 点から等しい距離にある点の集まり。

## 凡例
polygon active: いま作っている領域
polygon done: できた領域 (色は母点ごと)
edge now: i と j の垂直二等分線
edge alt: i と j を結ぶ線分
point cur: いまの母点 i
point range: 比べる母点 j
cell active: いま求めた面積

## 問題
- [AOJ CGL_4_C - Convex Cut](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_4_C) 凸多角形を直線で切る (このページで何度も使う部品)
- [Library Checker - Euclidean MST](https://judge.yosupo.jp/problem/euclidean_mst) 隣り合う領域の母点を結んだ辺 (ドロネー三角形分割) だけで最小全域木を作れる

## 実装
Input: Viz.parsePoints(text, { min: 2, max: 7, lo: 0, hi: 20 }); Viz.fail('同じ点は 1 回だけ書いてください') for duplicates. parse returns the array of [x, y]. inputHelp: 母点「x y」を 1 行ずつ (2〜7 個、0〜20、重複なし)。
Presets: 基本の例 (4 4 / 15 3 / 10 10 / 18 14 / 3 16 / 12 18); 3 点 (4 5 / 16 6 / 9 16); 一列に並ぶ (3 10 / 8 10 / 13 10 / 18 10).
Random: 6 distinct random points in 0..20.
Method: the box is [-3, 23] × [-3, 23], counter-clockwise from (-3, -3). Cut for (i, j): keep the points q with (q - m)·(pj - pi) <= 0 where m = the midpoint (Sutherland–Hodgman, floating point; when a vertex has |value| < 1e-9 treat it as 0).
The order of j for a site i: the other sites by their distance from i, nearest first (ties by index).
Views: plane '領域' (points: the sites with label = index, 'cur' the site i, 'range' the site j in a cut step, '' the others; polygons: first the box with state '', then the finished cells 'done' with group = the site index, then the cell in progress 'active'; lines: in a cut step the perpendicular bisector of i and j 'now' as a segment of length 80 centered at the midpoint, and the segment from pi to pj 'alt'); table '領域の面積' (head = the site indices, row '面積': null until the cell is finished, then rounded to 1 decimal; the cell of the site finished in this step 'active'); list 'i に接する母点' (in the cell step of site i: the sites j whose bisector contains an edge of the finished cell with length > 1e-6, i.e. two consecutive vertices at equal distance from i and j (tolerance 1e-6); ascending; in all other steps empty).
Steps: per site i first at [start] `母点 ${i}: 領域を長方形全体にする。`; per j at [cut] `母点 ${j} との垂直二等分線で切る。${'領域が小さくなった。' if the area changed by more than 1e-9, otherwise '領域は変わらない。'}`; then at [cell] `母点 ${i} の領域は ${k} 角形。面積は ${area with 1 decimal}。`; last at [end] `${N} 個の領域で、ボロノイ図ができた。`
Result: the array of the cells in site order, each an array of [x, y] (numbers).

## 愚直解
input: array of sites [x, y], module.exports = (input, result). result is an array of convex polygons (arrays of [x, y]), one per site. Check (return a string with the reason if a check fails, otherwise result itself): the length; the sum of the polygon areas (shoelace) is 26 * 26 = 676 (tolerance 1e-5); every vertex q of cell i lies in the box [-3, 23]^2 (tolerance 1e-6) and its distance to site i is not more than its distance to any other site + 1e-6; for every grid point (x + 0.37, y + 0.41) with integers x, y in -3..22 the site with the smallest distance, if it is nearer than all the others by more than 1e-6, has a cell that contains the point (all cross products along the polygon have the same sign, tolerance 1e-6).
