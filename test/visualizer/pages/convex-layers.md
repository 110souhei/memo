title: 凸包の層 (玉ねぎの皮むき)
lead: 残っている点の凸包を求め、その周の上にある点を 1 つの層として取り除く。点がなくなるまでこれをくり返す。
source: Geometry/convex-layers.hpp
complexity: O(N^2)

## 定義
平面上の点の集合について、凸包の周の上 (頂点と辺の上) にある点を第 1 層とする。それを取り除いた残りの凸包の周の上にある点を第 2 層とし、点がなくなるまで続ける。各点が何番目の層に入るかを求める。

点を x、y の小さい順に並べておくと、各層の凸包は monotone chain で O(N) で求まる。取り除いても残りの順番は崩れないので、並べ替えは最初の 1 回でよい。層は多くて N 個なので、全体で O(N^2)。凸包の頂点だけでなく、辺の途中にある点も同じ層に入れることに気をつける。

## 疑似コード
sort|点を (x, y) の小さい順に並べる
hull|残っている点の凸包を monotone chain で求める
peel|凸包の周の上 (頂点と辺の上) にある点に層の番号 k をつけ、取り除く
next|点が残っていれば k を 1 増やしてくり返す
end|各点の層の番号が答え

## 用語
monotone chain: 並べた点を左から右へ見て下側の凸包を、右から左へ見て上側の凸包を、スタックで作る方法。

## 凡例
point done: 層が決まった点 (色は層)
point active: いまの凸包の周の上の点
polygon done: 決まった層の凸包
polygon active: いまの凸包
edge done: 2 点だけの層
edge now: いまの凸包 (2 点だけのとき)

## 問題
- [Library Checker - Convex Layers](https://judge.yosupo.jp/problem/convex_layers) このページと同じ問題 (N が大きいので速い方法が要る)

## 実装
Input: Viz.parsePoints(text, { min: 1, max: 14, lo: 0, hi: 20 }); Viz.fail('同じ点は 1 回だけ書いてください') for duplicates. parse returns the array of [x, y]. inputHelp: 点「x y」を 1 行ずつ (14 個まで、0〜20)。
Presets: 基本の例 (1 1 / 18 2 / 19 15 / 9 19 / 2 14 / 6 5 / 14 6 / 13 13 / 7 12 / 10 9 / 9 7); 格子 (0 0 / 5 0 / 10 0 / 0 5 / 5 5 / 10 5 / 0 10 / 5 10 / 10 10); 辺の上の点 (0 0 / 8 0 / 4 0 / 4 6 / 4 2 / 2 3).
Random: 10 distinct random points in 0..20.
Hull: the strict convex hull of the remaining points (monotone chain on the sorted remaining points, popping while the cross product is <= 0), counter-clockwise from the first sorted point. The layer = every remaining point that lies on the boundary of this hull: on a hull edge, endpoints included (cross product 0 and inside the bounding box of the edge). If the hull has 1 or 2 vertices (all remaining points on one line), every remaining point is on the layer.
Views: plane '点と層' (points: every point with label = its index; state 'done' with group = (layer - 1) % 8 once peeled, 'active' while it is on the boundary of the current hull in a hull step; polygons: the hull of every finished layer with at least 3 vertices 'done' with group = (layer - 1) % 8, and the current hull 'active' in a hull step if it has at least 3 vertices; lines: for a finished layer whose hull has exactly 2 vertices, that segment 'done' with the same group, and in a hull step a current hull of exactly 2 vertices as a segment 'now'); table '層の番号' (head = point indices 0..N-1, one row 層 = the layer number, null while unknown; cells peeled in the current peel step 'active').
Steps: first at [sort] `点を x、y の小さい順に並べる: ${indices joined with ', '}。`; per layer at [hull] `残り ${r} 点の凸包の頂点は ${hull vertex indices joined with ' → '}。`; then at [peel, next] `周の上の ${indices of the layer sorted ascending, joined with ', '} を第 ${k} 層として取り除く。残りは ${r2} 点。` (for the last layer instead at [peel] `周の上の ${...} を第 ${k} 層として取り除く。点がなくなった。`); last at [end] `層は ${k} 個。`
Result: the array of the layer numbers (1-based) of the points in input order.

## 愚直解
input: array of [x, y] (distinct). Repeat while points remain: a remaining point p is on the boundary of the convex hull of the remaining set R if R has only 1 point, or if there is another point q in R such that all points r of R satisfy cross(q - p, r - p) >= 0, or all satisfy cross(q - p, r - p) <= 0 (p and q lie on a supporting line). All boundary points get the current layer number (starting at 1) and are removed together. Result: the layer numbers in input order.
