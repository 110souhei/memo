title: Slope Trick
lead: 傾きが整数の折れ線の凸関数を、傾きが変わる点の集まり 2 つ (ヒープ) で持つ。「|x - a| を足す」や「累積の最小をとる」がヒープの操作で O(log N) になる。
source: DataStructure/slope-trick.hpp
complexity: 1 回の操作で O(log N)

## 定義
f(x) = min_f + Σ_{l∈L} max(0, l - x) + Σ_{r∈R} max(0, x - r) と書ける凸関数を考える。L と R は傾きが 1 変わる点 (折れ点) の多重集合で、L の最大値 ≤ R の最小値 のとき、f は L の最大値から R の最小値までで最小値 min_f をとる。

max(0, x - a) を足すときは、min_f に max(0, L の最大 - a) を足し、a を L に入れてから L の最大を R に移す。max(0, a - x) はその逆で、|x - a| は両方を足せばよい。「f(x) ← min_{y≤x} f(y)」(左からの累積最小) は、右側の上り坂をなくすことなので R を空にするだけでよい。L と R をヒープで持てば、どれも O(log N) になる。

## 疑似コード
right|max(0, x - a) を足す: min_f += max(0, L の最大 - a)。a を L に入れ、L の最大を R に移す
left|max(0, a - x) を足す: min_f += max(0, a - R の最小)。a を R に入れ、R の最小を L に移す
abs||x - a| を足す: 上の 2 つを両方する
pmin|左からの累積最小をとる: R を空にする
smin|右からの累積最小をとる: L を空にする
min|f の最小値は min_f、最小になる x の範囲は [L の最大, R の最小]

## 用語
折れ点: 関数の傾きが変わる x。L は最小の範囲の左側、R は右側の折れ点。

## 凡例
point active: L の折れ点
point done: R の折れ点
point cur: いま足した a

## 問題
- [ABC217 H - Snuketoon](https://atcoder.jp/contests/abc217/tasks/abc217_h) 平行移動と、片側の一次関数を足す操作
- [ARC123 D - Inc, Dec - Decomposition](https://atcoder.jp/contests/arc123/tasks/arc123_d) 累積の最小をとりながら |x - a| を足す

## 実装
Input: Viz.parseQueries(text, { forms: ['abs a', 'right a', 'left a', 'pmin', 'smin'], maxQ: 8 }); check 0 <= a <= 20 else Viz.fail('a は 0〜20 にしてください'). parse returns queries. inputHelp: 「abs a」(|x - a| を足す)、「right a」(max(0, x - a) を足す)、「left a」(max(0, a - x) を足す)、「pmin」(左からの累積最小)、「smin」(右からの累積最小) を 1 行ずつ (a は 0〜20)。
Presets: 基本の例 (abs 5 / abs 12 / abs 8 / pmin / abs 3); 片側だけ (right 4 / left 10 / right 7); 広義単調増加にする (abs 9 / pmin / abs 4 / pmin / abs 6 / pmin / abs 2).
Random: 6 queries: abs, right, left with a 0..20 (twice as likely as pmin and smin).
L and R as sorted arrays (multisets); f(x) = min_f + Σ_{l in L} max(0, l - x) + Σ_{r in R} max(0, x - r).
Views: plane 'f(x)' (lines: the graph of f for x from -2 to 22 as segments between consecutive breakpoints (sorted union of -2, 22 and all of L and R), state ''; points: every element of L at (l, f(l)) 'active', every element of R at (r, f(r)) 'done' (with label = multiplicity if > 1), plus 'cur' for a of this step at (a, f(a)) (another point)); list 'L (最小の範囲より左の折れ点)'; list 'R (最小の範囲より右の折れ点)'; list 'min_f' (one item).
Steps: first at [] `f(x) = 0 から始める。`; per query at [abs, right, left] `|x - ${a}| を足す。min_f は ${m}。` (abs: keys [abs, right, left]), at [right] `max(0, x - ${a}) を足す。min_f は ${m}。`, at [left] `max(0, ${a} - x) を足す。min_f は ${m}。`, at [pmin] `左からの累積最小をとる。R を空にする。`, at [smin] `右からの累積最小をとる。L を空にする。`; last at [min] `f の最小値は ${m}。最小になる x は ${lo} 以上 ${hi} 以下。` (lo = '-∞' if L is empty, hi = '∞' if R is empty; write `x はどこでもよい` style only through these symbols).
Result: { min, lo, hi } with lo = max(L) or null, hi = min(R) or null.

## 愚直解
input: array of { kind, args }. Keep the values of f on the integer grid x = -40..60 (start all 0); abs/right/left add the function pointwise; pmin replaces f by its prefix minimum, smin by its suffix minimum. min = the minimum value; lo = the smallest x with f(x) = min, null if it is -40; hi = the largest such x, null if it is 60. Result: { min, lo, hi }.
