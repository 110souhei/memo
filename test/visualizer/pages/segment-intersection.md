title: 線分の交差判定
lead: 2 本の線分が交わるかを、外積の符号 (左にあるか右にあるか) だけで判定する。
source: Geometry/segment-intersection.hpp
complexity: O(1)

## 定義
線分 AB と線分 CD が共有点を持つかを判定する。点 P が直線 AB の左にあるか右にあるかは、外積 (B - A) × (P - A) の符号でわかる (正なら左、負なら右、0 なら直線の上)。

2 本の線分が交わるのは、C と D が直線 AB をはさんで反対側 (またはどちらかが直線の上) にあり、かつ A と B が直線 CD をはさんで反対側にあるときである。4 つの外積がすべて 0 のとき、4 点は 1 本の直線の上にあり、そのときは x と y の範囲が重なるかで判定する。

## 疑似コード
ab|AB から見た C と D の向き: d1 ← (B - A) × (C - A), d2 ← (B - A) × (D - A)
cd|CD から見た A と B の向き: d3 ← (D - C) × (A - C), d4 ← (D - C) × (B - C)
line|4 つとも 0 なら (同じ直線の上): x と y の範囲が両方重なれば交わる
sign|そうでなければ: d1 d2 ≤ 0 かつ d3 d4 ≤ 0 のとき交わる

## 用語
外積: (x1, y1) × (x2, y2) = x1 y2 - y1 x2。正なら 2 つ目は 1 つ目から反時計回りの向き。

## 凡例
edge active: 線分 AB
edge done: 線分 CD
point active: A と B
point done: C と D

## 問題
- [AOJ CGL_2_B - Intersection](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_2_B) このページと同じ判定
- [ABC016 D - 一刀両断](https://atcoder.jp/contests/abc016/tasks/abc016_4) 線分と交わる辺の数を数える

## 実装
Input text: 1..4 lines of 8 integers "x1 y1 x2 y2 x3 y3 x4 y4" (A, B, C, D; -10..10), A != B and C != D. Write the parser yourself with Viz.fail: 各行に「x1 y1 x2 y2 x3 y3 x4 y4」の 8 個の整数を書いてください / 座標は -10〜10 にしてください / 線分の 2 つの端は違う点にしてください / 4 組まで. parse returns the array of [[ax, ay], [bx, by], [cx, cy], [dx, dy]]. inputHelp: 1 行に 2 本の線分 AB と CD を「ax ay bx by cx cy dx dy」の形で書く (4 組まで、-10〜10)。
Presets: 基本の例 (0 0 6 6 0 6 6 0 / 0 0 2 2 3 3 5 1 / 0 0 4 0 2 0 6 0 / -4 2 4 2 0 2 0 -3); 端で触れる (0 0 4 4 4 4 8 0 / 0 0 4 0 5 0 8 0); 平行 (0 0 6 0 0 2 6 2 / 0 0 2 0 3 0 5 0).
Random: 3 lines with random points -6..6 (regenerate degenerate segments).
Views: plane '平面' (the current pair only: lines AB 'active' and CD 'done'; points A, B 'active' and C, D 'done' with labels 'A', 'B', 'C', 'D'); table '外積' (head d1 d2 d3 d4; one row, null until computed); list '答え' (one item per finished pair: 'はい' or 'いいえ', state done).
Steps: per pair k (1-based) at [ab] `組 ${k}: AB から見ると、C は${side(d1)}、D は${side(d2)} (外積 ${d1} と ${d2})。`; at [cd] `CD から見ると、A は${side(d3)}、B は${side(d4)} (外積 ${d3} と ${d4})。` (side: 正 → '左'、負 → '右'、0 → '直線の上'); then at [line] `4 つとも 0 で、同じ直線の上にある。x と y の範囲が${'重なるので交わる' or '重ならないので交わらない'}。` or at [sign] `d1 d2 = ${p}、d3 d4 = ${q} なので、${'交わる' or '交わらない'}。`
Result: the array of booleans.

## 愚直解
input: array of [A, B, C, D]. Exact parametric test: den = (B - A) × (D - C). If den != 0: t = (C - A) × (D - C) / den and u = (C - A) × (B - A) / den must both be in [0, 1] (compare numerators with the sign of den, integers only). If den == 0: if (C - A) × (B - A) != 0 the segments are parallel and apart (false); else they are collinear: project onto x (or onto y if A.x == B.x) and check that the two intervals overlap. Result: booleans.
