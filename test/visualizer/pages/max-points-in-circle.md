title: 半径 r の円に入る点の最大数 (角度の掃引)
lead: いちばん多く点を入れる円は、ある点を円周の上に通るように動かせる。その点のまわりで円を回し、ほかの点が入る角度の区間を掃引する。
source: Geometry/max-points-in-circle.hpp
complexity: O(N^2 log N)

## 定義
平面上の N 点と半径 r があるとき、半径 r の円 (円周も含む) に同時に入れられる点の最大数を求める。最適な円は、中の点を失わずに動かして、ある点 p が円周の上にくるようにできる。

そこで各点 p について、p を円周の上に通る円を p のまわりで回すことを考える。円の中心は p から距離 r のところにあり、向き θ で決まる。ほかの点 q が円に入る θ は、q までの距離が 2r 以下なら、q の向きを中心に幅 ±acos(d / 2r) の区間になる。区間の端を角度の順に並べて、入るときに +1、出るときに -1 しながら掃引すると、同時に入る点の最大数がわかる。

## 疑似コード
center|各点 p について: p を円周の上に通る半径 r の円を考える
interval|    ほかの点 q (距離 2r 以内) が円に入る、円の向きの角度の区間を求める
sweep|    区間の端を角度の順に並べ、入るときは +1、出るときは -1 して最大を数える
best|    最大の個数 + 1 (p 自身) で答えを更新する
end|答えは、どの p についても最大の個数

## 用語
円の向き θ: p から円の中心への向き。

## 凡例
point cur: 円周の上に置く点 p
point active: p から 2r 以内の点
point done: いちばん多く入る向きの円に入る点
edge done: その向きの円

## 問題
- [AOJ 1132 - Circle and Points](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=1132) 半径 1 の円に入る点の最大数

## 実装
Input text: first line r (integer 1..10), then points "x y" (1..12, distinct, 0..20). Write the parser yourself with Viz.fail: 1 行目に半径 r (1〜10) を書いてください / 点は「x y」(0〜20) の形で書いてください / 点は 1〜12 個、同じ点は 1 回だけにしてください. parse returns { r, points }. inputHelp: 1 行目に半径 r (1〜10 の整数)、続けて点「x y」を 1 行ずつ (12 個まで、0〜20)。
Presets: 基本の例 (4 / 2 3 / 5 5 / 6 2 / 8 7 / 12 4 / 14 9 / 3 12 / 16 15); 一直線 (3 / 0 0 / 2 0 / 4 0 / 6 0 / 8 0 / 10 0); 離れた点 (1 / 0 0 / 10 10 / 20 0).
Random: r 2..5, 8 distinct points 0..20.
Angles in radians; events: for q within 2r (d <= 2r + 1e-9): center angle a = atan2(qy - py, qx - px), half width h = acos(min(1, d / (2r))); enter at a - h, exit at a + h (normalize nothing: duplicate the intervals by also adding them shifted by 2π so that a sweep over [-π, 3π) covers wrap-around, or count intervals containing the start angle first; ties: enter before exit). The best angle is where the maximum is reached (first such).
Views: plane '平面' (points with label = index: 'cur' for p, 'active' for points within 2r of p, 'done' for the points inside the best circle of p (overriding active), plus the best circle as circles: [{ x, y, r, state: 'done' }] centred at p + r (cos θ, sin θ)); list '答え' (one item: the best count so far).
Steps: first at [] `半径 ${r} の円に入る点の最大数を求める。`; per point p at [center, interval] `点 ${i} を円周の上に置く。距離 ${2r} 以内のほかの点は ${k} 個。`; then at [sweep, best] `角度を掃引すると、ほかの点は最大で ${c} 個同時に入る。点 ${i} と合わせて ${c + 1} 個。` followed by `答えを更新する。` if it improved; last at [end] `答えは ${ans} 個。`
Result: the maximum count.

## 愚直解
input: { r, points }. Candidate centres: every point itself, and for every pair with distance <= 2r the two centres of the circles of radius r through both points. For each candidate count the points with distance <= r + 1e-7. Result: the maximum count (at least 1).
