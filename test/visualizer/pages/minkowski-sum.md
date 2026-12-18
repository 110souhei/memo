title: ミンコフスキー和 (凸多角形)
lead: 2 つの凸多角形の辺を、向き (偏角) の順にマージして並べ直すと、和の多角形の周になる。
source: Geometry/minkowski-sum.hpp
complexity: O(N + M)

## 定義
点の集合 A, B のミンコフスキー和を A + B = { a + b | a ∈ A, b ∈ B } とする。A, B が凸多角形なら A + B も凸多角形で、その辺は A の辺と B の辺をすべて、向きの順に並べたものになる。

A と B の一番下 (y が最小、同じなら x が最小) の頂点どうしの和が、A + B の一番下の頂点になる。そこから A の辺の列と B の辺の列を、マージソートのように偏角の小さい方から 1 本ずつつないでいけば、O(N + M) で A + B が求まる。同じ向きの辺は 1 本にまとめる。

## 疑似コード
start|A, B を反時計回りにし、それぞれ一番下の頂点から辺を並べる
first|和の最初の頂点 = 一番下の頂点どうしの和
pick|A の次の辺と B の次の辺のうち、偏角の小さい方を足して次の頂点にする (同じ向きなら両方足す)
end|全部の辺を足し終えたら、和の多角形ができている

## 用語
偏角: x 軸の正の向きから反時計回りに測った、辺の向きの角度。

## 凡例
polygon done: A (色 1)、B (色 2)、できあがった A + B (色 3)
edge use: 和の多角形の辺
edge now: いま足した辺
point done: A (色 1) と B (色 2) の頂点
point cur: 次の辺の始まりの、A と B の頂点
point active: 和の多角形の頂点

## 問題
- [AOJ CGL_4_A - Convex Hull](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_4_A) 凸包。和の点 a + b を全部作って凸包をとっても A + B が求まる (O(NM log NM))

## 実装
Input text: first line "N M" (3 <= N, M <= 6), then N lines "x y" of A and M lines "x y" of B, each counter-clockwise, integers -6 <= x, y <= 6. Write the parser yourself with Viz.fail: 1 行目に「N M」を書いてください (3〜6) / 頂点は「x y」の形で ${N + M} 行書いてください / 座標は -6〜6 にしてください / A は反時計回りの凸多角形にしてください (3 点が一直線に並ばないように) / B は反時計回りの凸多角形にしてください (3 点が一直線に並ばないように). (Convex check: every three consecutive vertices, cyclically, have cross product > 0.) parse returns { A: [[x, y], ...], B: [[x, y], ...] }. inputHelp: 1 行目に「N M」、続けて A の頂点を N 行、B の頂点を M 行 (どちらも反時計回りの凸多角形、座標は -6〜6)。
Presets: 基本の例 (3 4 / 0 0 / 4 1 / 1 3 / -2 -1 / 0 -2 / 1 0 / -1 1); 同じ向きの辺 (4 3 / 0 0 / 2 0 / 2 2 / 0 2 / 0 0 / 2 1 / 0 1); 正方形どうし (4 4 / 0 0 / 1 0 / 1 1 / 0 1 / -3 -3 / -1 -3 / -1 -1 / -3 -1).
Random: A = the strict convex hull (counter-clockwise, no collinear vertices) of 6 random points in -5..5, B = the same from 5 random points; retry until both have at least 3 vertices.
Run: rotate A and B to start at their lowest vertex (min y, then min x). Edges eA[i] = A[i+1] - A[i] (cyclic), eB likewise. i = j = 0, current point = A[0] + B[0]; while i < N or j < M: if j == M take eA[i]; if i == N take eB[j]; otherwise c = cross(eA[i], eB[j]): c > 0 take eA[i], c < 0 take eB[j], c == 0 take both (add eA[i] + eB[j], advance both). The vertices of the sum are the points visited; the last edge returns to the start (do not add the start twice).
Views: plane 'A, B と A + B' (polygons: A 'done' group 0, B 'done' group 1, and in the last step the sum 'done' group 2; lines: the edges of the sum added so far 'use', the one added in this step 'use now'; points: the vertices of A labelled `a${i}` (index after rotation) and of B labelled `b${j}`, A[i] and B[j] (the starts of the next edges, while they exist) 'cur', the vertices of the sum so far 'active' without label); list '和の頂点' (the vertices `(${x}, ${y})`).
Steps: first at [start] `A の一番下は (${x}, ${y})、B の一番下は (${x}, ${y})。そこから反時計回りに辺を並べる。`; at [first] `和の最初の頂点は (${x}, ${y})。`; per edge added at [pick] `A の辺 (${dx}, ${dy}) の方が偏角が小さい。足して (${x}, ${y}) へ。` or `B の辺 (${dx}, ${dy}) の方が偏角が小さい。足して (${x}, ${y}) へ。` or `A の辺と B の辺が同じ向き。両方を足して (${x}, ${y}) へ。` or, when one polygon has no edge left, `B の辺は使い切った。A の辺 (${dx}, ${dy}) を足して (${x}, ${y}) へ。` / `A の辺は使い切った。B の辺 (${dx}, ${dy}) を足して (${x}, ${y}) へ。` (the last edge ends at the first vertex); last at [end] `A + B は ${k} 角形。`
Result: the vertices of A + B, counter-clockwise from the lowest (min y, then min x) vertex, as [[x, y], ...], without collinear vertices.

## 愚直解
input: { A, B }. Take all N × M sums a + b and compute their strict convex hull (no collinear vertices) by checking every pair (p, q) of distinct points: p → q is a hull edge if every other point is strictly left of it, or on the line between p and q (then it is dropped). Order the hull counter-clockwise starting from the lowest (min y, then min x) point. Result: [[x, y], ...].
