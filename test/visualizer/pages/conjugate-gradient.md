title: 共役勾配法
lead: 連立方程式 A x = b を、「谷底を探す問題」に直して解く。N 次元なら、多くても N 歩で谷底に着く。
source: Math/conjugate-gradient.hpp
complexity: 1 歩が O(A の 0 でない成分の数)、歩数は最大 N

## 定義
A が対称で正定値 (0 でないどんな x でも x^T A x > 0) のとき、A x = b を解く。A は掛け算 A p にしか使わないので、0 の多い大きな行列に向いている。

f(x) = x^T A x / 2 − b^T x という関数は、お椀の形をしていて、A x = b の解がちょうど谷底になる。r = b − A x (残差) は、いまの場所で f が一番急に下がる向きになる。

いつも r の向きに進む方法 (最急降下法) は、細長い谷ではジグザグに進み、なかなか着かない。共役勾配法は、前に進んだ向き p と「A について直交する」(p^T A p' = 0) ように、次の向きを選ぶ。そうすると、前の向きについて一度合わせた分を、あとの歩が壊さない。互いに直交する向きは N 本しかないので、誤差がなければ N 歩以内で終わる。

次の向きは、新しい残差に、前の向きの β = (新しい r · r) / (前の r · r) 倍を足すだけで求まる。

## 疑似コード
init|x = 0、r = b、p = r
alpha|r が 0 でない間: α = (r · r) / (p · A p)
step|  x ← x + α p と進む
resid|  r ← r − α A p
dir|  β = (新しい r · r) / (前の r · r)、p ← r + β p
end|x が答え

## 用語
残差: b − A x。0 なら、x が解になっている。
正定値: 0 でないどんな x についても、x^T A x が正になること。

## 凡例
point active: いまの x
point done: 通った所
point cur: 解 (谷底)
edge now: いまの歩
edge done: 前の歩
edge alt: 次の向き p
edge off: 最急降下法の道 (比べるため)
polygon range: f の値が同じ線 (等高線)
cell active: いま求めた値

## 問題
- [Library Checker - System of Linear Equations](https://judge.yosupo.jp/problem/system_of_linear_equations) 一般の連立方程式。余りの世界では「谷底」がないので、こちらは消去法で解く

## 実装
Two variables only, so that the valley can be drawn. Input text: one line "a b c p q" (integers): the matrix [[a, b], [b, c]] and the right side (p, q), 1 <= a, c <= 20, -20 <= b <= 20, a * c > b * b, -50 <= p, q <= 50, not both 0. Write the parser yourself with Viz.fail: 「a b c p q」を 1 行に書いてください (整数) / a と c は 1〜20、b は -20〜20、p と q は -50〜50 にしてください / a × c が b × b より大きくなるようにしてください / p と q のどちらかは 0 以外にしてください. parse returns { A: [[a, b], [b, c]], b: [p, q] }. inputHelp: 「a b c p q」を 1 行に。行列は a b / b c の形 (対称) で、a × c > b × b とする。右辺は (p, q)。
Presets: 基本の例 (3 1 2 9 8); 細長い谷 (10 3 1 8 5); 1 歩で着く (2 0 2 6 8); 斜めの谷 (5 -4 5 1 8).
Random: a, c random 1..10, b random -5..5 with a * c > b * b, p, q random -20..20 (not both 0).
Start at x = (0, 0). Stop when |r|^2 <= 1e-18 * (1 + |b|^2) or after 2 steps.
Contour lines: ellipses with 48 points around the solution s: the points y with (y - s)^T A (y - s) = h, for h = the value at the start times 1, 0.5, 0.2, 0.05 (use the eigenvalues and eigenvectors of the 2 x 2 matrix).
Steepest descent for comparison: from (0, 0), 8 steps x += (r·r / r·Ar) r; shown in every step as lines 'off'.
Number format fmt(v): at most 3 decimals without trailing zeros, never '-0'.
Views: plane 'f(x) の谷' (polygons: the 4 contour lines 'range'; lines: the steepest descent path 'off', the finished steps 'done', in the step step the current one 'now', in the init and dir steps the direction p from x as a segment of the length 0.6 * the distance to the solution 'alt'; points: the solution 'cur' with label '解', the visited points 'done', the current x 'active' with label 'x'); table '値' (head ['x', 'r', 'p', 'α', 'β'], rows 'はじめ', '1 歩目', '2 歩目'; vectors as `(${fmt}, ${fmt})`; null until known; the cells computed in this step 'active').
Steps: first at [init] `原点から始める。残差 (${r}) の向きに進む。`; per step: at [alpha] `α = ${fmt(rr)} ÷ ${fmt(pAp)} = ${fmt(alpha)}。` , at [step] `向き p に α 倍だけ進み、(${x}) に着く。`, at [resid] `残差は (${r})。` , and, if not finished, at [dir] `β = ${fmt(beta)}。前の向きを少し混ぜて、次の向きは (${p})。`; last at [end] `残差が 0 になった。${k} 歩で解 (${x}) に着いた。`
Result: the array x of 2 numbers (not rounded).

## 愚直解
input: { A: [[a, b], [b, c]], b: [p, q] }, module.exports = (input, result). The solution by Cramer's rule: det = a c - b b, x = ((p c - b q) / det, (a q - b p) / det). If both numbers of result differ from it by at most 1e-6 return result, otherwise return the solution.
