title: 最近点対
lead: 平面の点の中で、いちばん近い 2 点を分割統治で見つける。境目の近くでは、少しの点だけを比べればよい。
source: Geometry/closest-pair.hpp
complexity: O(N log N)

## 定義
平面上の N 個の点から、距離がいちばん小さい 2 点の組 (最近点対) を見つける問題。全部の組を調べると O(N^2) かかる。

点を x 座標の順に並べ、左右の半分に分けて、それぞれの最短距離を求める。小さい方を d とすると、あとは境目をまたぐ組だけを調べればよい。そのような組で d より近いものは、両方とも境目から d 未満のところにある。その帯の中の点を y 座標の順に見ると、y の差が d 未満の点は、1 点につき数個しかない。

## 疑似コード
sort|点を x 座標の順に並べ、d ← ∞
|分割(区間 [l, r)):
leaf|    点が 1 個なら: 終わり
split|    m ← 真ん中。左半分と右半分で、それぞれ分割(...)
band|    境目の x から d 未満の点を、y 座標の順に並べる
near|    帯の中の各点を、y の差が d 未満の点と比べる
upd|        d より近ければ: d と最近点対を更新する
end|d が最近点対の距離

## 用語
分割統治: 問題を小さく分けて解き、その答えを組み合わせて元の問題を解く方法。
帯: 境目の縦線から左右に d 未満の範囲。

## 凡例
point range: いま見ている区間の点
point active: 帯の中の点
point cur: いま比べている 2 点
point done: いまの最近点対
edge now: いま比べている組
edge alt: 境目の線
edge done: いまの最近点対

## 問題
- [AOJ CGL_5_A - Closest Pair](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_5_A) そのまま
- [Library Checker - Closest Pair](https://judge.yosupo.jp/problem/closest_pair) 点の番号を答える

## 実装
Input: parsePoints min 2, max 14, lo 0, hi 50. parse returns the array of points. inputHelp: 点を 1 行に 1 つずつ「x y」で書く (0〜50 の整数、2〜14 個)。
Presets: 基本の例 (3 8 / 8 30 / 12 14 / 17 41 / 21 22 / 26 9 / 28 24 / 35 38 / 41 12 / 46 29); 境目をまたぐ (2 10 / 9 33 / 15 3 / 23 25 / 26 26 / 34 8 / 41 40 / 48 18); 片側に固まる (5 5 / 8 12 / 11 4 / 13 9 / 40 45 / 44 30 / 48 10).
Random: 10 points 0..50.
Sort a copy of the points by x, then y; point i has label i in this order. Work with squared distances; recursion on [l, r); the split line is at x = the x of point m (the first point of the right half).
Views: plane '平面' (points: 'done' if in the best pair, else 'active' if in the band, else 'range' if in the current interval; plus 'cur' for the two points being compared; lines: the split line from [x, 0] to [x, 50] with state 'alt' while the interval is merged (split, band, near steps), the line of the best pair 'done', the line of the compared pair 'now'; keep the best pair's line if both are the same); list '最短距離の 2 乗' (one item: number or '∞'); list '帯 (y の順)' (labels of the band points, active, empty outside the merge).
Steps: first at [sort] `N 個の点を x 座標の順に並べて番号をつける。`; interval with more than one point at [split] `区間 [l, r) を、点 m の前で左右に分ける。`; an interval with one point at [leaf] `点 l だけなので、組はない。`; after both halves at [band] `境目 x = X から距離の 2 乗が D 未満の点は k 個。` (D may be ∞: `まだ組がないので、区間の全部の点を比べる。`); for each compared pair at [near] `点 a と点 b: 距離の 2 乗は e。D 以上なので変わらない。` or at [near, upd] `点 a と点 b: 距離の 2 乗は e で、D より小さい。更新する。` (after the update; D may be ∞). For a band point only earlier band points with dy * dy < D are compared, from the nearest y down. Last at [end] `最近点対は点 a と点 b で、距離の 2 乗は D (距離は約 R)。` (R with 2 decimals).
Result: the smallest squared distance.

## 愚直解
input: an array of [x, y] (at least 2, equal points possible). Result: the smallest squared distance of two different indices, by two loops.
