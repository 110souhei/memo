title: マンハッタン距離の最小全域木
lead: 各点のまわりを 45° ずつ 8 つの扇形に分け、扇形ごとに一番近い点への辺だけを候補にする。候補は O(N) 本なので、Kruskal 法で最小全域木が求まる。
source: Graph/manhattan-mst.hpp
complexity: O(N log N)

## 定義
平面上の N 点を、2 点の距離をマンハッタン距離 |x_i − x_j| + |y_i − y_j| とする完全グラフとみて、最小全域木を求める。辺は N(N − 1)/2 本あるので、全部を並べると遅い。

点 p のまわりを 45° ずつ 8 つの扇形に分けると、同じ扇形にある 2 点 q, r が |pq| ≤ |pr| なら |qr| ≤ |pr| になる。三角形 p, q, r で一番長い辺 pr は最小全域木に要らないので、各点からは扇形ごとに一番近い点への辺だけを考えればよい。候補は 8N 本以下になり、Kruskal 法で O(N log N)。ライブラリは、座標を (x, y), (y, x), (−x, y), (y, −x) と変えながら x + y の順に点を見て、扇形ごとに一番近い点を map で求める。

## 疑似コード
near|各点 p について、8 つの扇形ごとに一番近い点への辺を候補にする (ライブラリは走査と map で求める)
sort|候補の辺を重みの小さい順に並べる
kruskal|順に見て、両端がまだつながっていなければ使う (Union-Find)
skip|  もうつながっていれば使わない
end|使った N − 1 本が最小全域木

## 用語
マンハッタン距離: 縦と横の移動だけで測った距離 |x_i − x_j| + |y_i − y_j|。

## 凡例
edge alt: 点 p のまわりの扇形の境目
edge range: 候補の辺
edge now: いま見ている辺
edge use: 最小全域木の辺
edge skip: 両端がもうつながっているので使わない辺
point cur: 扇形を調べている点 p

## 問題
- [Library Checker - Manhattan MST](https://judge.yosupo.jp/problem/manhattanmst) このページと同じ問題
- [ABC178 E - Dist Max](https://atcoder.jp/contests/abc178/tasks/abc178_e) マンハッタン距離を x + y と x − y で考える

## 実装
Input: Viz.parsePoints(text, { min: 2, max: 10, lo: 0, hi: 20 }); Viz.fail('同じ点は 1 回だけ書いてください') for duplicates. parse returns the array of [x, y]. inputHelp: 点「x y」を 1 行ずつ (2〜10 個、0〜20)。
Presets: 基本の例 (2 3 / 6 1 / 9 5 / 4 8 / 12 9 / 15 2 / 17 7 / 8 14); 一直線 (0 0 / 4 0 / 9 0 / 15 0 / 20 0); 格子 (0 0 / 5 0 / 10 0 / 0 5 / 5 5 / 10 5).
Random: 8 distinct random points in 0..20.
Sectors: for a point p and another point q, the angle of q - p is Math.atan2(dy, dx) moved into [0, 2π); q is in sector k (0..7) when the angle is in [k·π/4 - 1e-9, (k + 1)·π/4 + 1e-9] (closed sectors: a point on a border belongs to both). In each sector take the nearest point (ties: the smaller index). Candidate edges are the pairs {p, q} stored as (min, max), without duplicates, sorted by (weight, smaller index, larger index).
Views: plane '点と辺' (points: label = index, 'cur' for p in a near step; lines: every candidate edge found so far 'range', the edges to p's nearest points 'now' in a near step, the edge looked at 'now' in a kruskal step, edges of the tree 'use', rejected edges 'skip'; in a near step also the 4 sector borders through p (horizontal, vertical and both diagonals, each from p - 30·d to p + 30·d) 'alt'); list '最小全域木' (two items `辺 ${k} 本` and `重み ${total}`).
Steps: per point p at [near] `点 ${p}: 扇形ごとに一番近い点は ${distinct nearest indices sorted, joined with ', '}。候補の辺は ${c} 本になった。`; at [sort] `候補の辺 ${c} 本を重みの小さい順に並べる。全部の組なら ${N (N - 1) / 2} 本。`; per edge looked at until N - 1 edges are used: at [kruskal] `辺 ${u} - ${v} (重み ${w}) を使う。` or at [kruskal, skip] `辺 ${u} - ${v} (重み ${w}) は、両端がもうつながっているので使わない。`; last at [end] `最小全域木の重みは ${total}。`
Result: the total weight.

## 愚直解
input: array of [x, y]. Prim's algorithm on the complete graph with the Manhattan distance (O(N^2)). Result: the total weight.
