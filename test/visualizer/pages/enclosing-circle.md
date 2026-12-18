title: 最小包含円
lead: すべての点を含む、いちばん小さい円を、点を 1 つずつ加えながら直していく。
source: Geometry/minimum-enclosing-circle.hpp
complexity: 期待 O(N) (点をランダムな順に見る)

## 定義
平面上の N 個の点をすべて含む (円周の上でもよい) 円のうち、半径が最小のものを求める。最小包含円は 1 つに決まり、2 点を直径の両端とする円か、3 点を通る円のどちらかになる。

点を順に加えていく。新しい点がいまの円に入っていれば、円は変わらない。外にあれば、新しい最小包含円は必ずその点を円周に持つ。そこで「この点を通る」という条件をつけて、前の点だけでもう一度作り直す。その途中でまた外にある点が見つかれば、その点も通る円にする。

三重のループになるが、点をランダムな順に並べておくと、作り直しが起きる確率が小さく、期待値で O(N) になる。

## 疑似コード
init|円 ← 点 0 だけの円 (半径 0)
one|i = 1, 2, ... : 点 i が円の外なら: 円 ← 点 i だけの円
two|    j < i : 点 j が円の外なら: 円 ← i と j を直径の両端とする円
three|        k < j : 点 k が円の外なら: 円 ← i, j, k を通る円
in|どの段でも、点が円の中なら: 何もしない
end|円が最小包含円

## 用語
外接円: 3 点を通る円。3 点が一直線に並ぶときは存在しない。

## 凡例
point active: もう加えた点
point cur: いま調べている点
point done: いまの円を決めている点
edge done: いまの円

## 問題
- [Library Checker - Minimum Enclosing Circle](https://judge.yosupo.jp/problem/minimum_enclosing_circle) そのまま
- [ABC151 F - Enclose All](https://atcoder.jp/contests/abc151/tasks/abc151_f) そのまま (N が小さい)

## 実装
Input: parsePoints min 1, max 10, lo 0, hi 50; then remove duplicate points. parse returns the array of points. The points are processed in the given order (no shuffle). inputHelp: 点を 1 行に 1 つずつ「x y」で書く (0〜50 の整数、10 個まで)。書いた順に加える。
Presets: 基本の例 (20 20 / 30 25 / 12 30 / 40 12 / 25 40 / 8 10 / 35 35); 2 点で決まる (10 25 / 40 25 / 25 30 / 20 18 / 30 22); 一直線 (5 5 / 15 15 / 25 25 / 45 45 / 35 35).
Random: 7 points 0..50.
A point is outside if its distance to the center is > r + 1e-7.
Views: plane '平面' (points with label = index: 'done' if it defines the current circle, else 'active' if its index is <= i, else ''; plus 'cur' for the point just tested; circles: the current circle (state 'done'), omitted while r = 0); list '円を決める点' (indices, state done); list '半径' (one item, r with 3 decimals).
Steps: first at [init] `点 0 だけの円から始める。半径は 0。`; for i: if inside at [in] `点 ${i} は円の中。円は変わらない。`, else at [one] `点 ${i} は円の外。点 ${i} を通る円に作り直す。` (circle = point i, r = 0); then for j < i only if outside at [two] `点 ${j} は外。点 ${i} と点 ${j} を直径の両端とする円にする。半径は ${r}。`; then for k < j only if outside at [three] `点 ${k} は外。点 ${i}, ${j}, ${k} を通る円にする。半径は ${r}。`; no steps for j and k that are inside (add the key 'in' only for i); last at [end] `最小包含円の半径は ${r}。` (r with 3 decimals in all messages).
Result: Number(r.toFixed(4)).

## 愚直解
input: an array of different points [x, y]. Result: the radius of the smallest circle that contains all points, Number(r.toFixed(4)); 0 for one point. Try the circles with every pair as diameter and the circumcircles of all non-collinear triples; keep the smallest one that contains all points (tolerance 1e-7).
