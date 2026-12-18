title: Stern-Brocot 木
lead: すべての正の分数が 1 回ずつ現れる二分探索木。2 つの分数の分子どうし、分母どうしを足すと、その間の分数ができる。
source: Math/stern-brocot.hpp
complexity: 目的の分数まで、左右の向きが変わる回数は O(log)

## 定義
2 つの分数 a/b と c/d に対して、(a + c) / (b + d) を中間の分数という。これは必ず 2 つの間に入る。0/1 と 1/0 (無限大とみなす) から始めて、となり合う分数の間に中間の分数を入れていくと、すべての正の既約分数がちょうど 1 回ずつ現れる。これを二分木の形にしたものが Stern-Brocot 木である。

根は 1/1 で、左の子はより小さく、右の子はより大きい。目的の分数を探すには、二分探索木と同じように、大きければ右へ、小さければ左へ進む。途中の分数は、その大きさの分母では目的の分数にとても近いものになるので、近似にも使える。

## 疑似コード
init|lo ← 0/1, hi ← 1/0
mid|くり返す: m ← (lo と hi の分子の和) / (分母の和)
eq|    目的の分数 = m なら: 見つかった
right|    目的の分数 > m なら: lo ← m (右へ)
left|    目的の分数 < m なら: hi ← m (左へ)

## 用語
既約分数: 分子と分母がこれ以上約分できない分数。
連分数との関係: 右へ何回、左へ何回と進む回数の列が、連分数の展開になる。

## 凡例
node active: 通った分数
node cur: いまの分数 m
node done: 目的の分数
edge now: いま進んだ向き

## 問題
- [Library Checker - Stern–Brocot Tree](https://judge.yosupo.jp/problem/stern_brocot_tree) 道の変換や LCA
- [Library Checker - Rational Approximation](https://judge.yosupo.jp/problem/rational_approximation) 分母の大きさを限った近似
- [ABC333 G - Nearest Fraction](https://atcoder.jp/contests/abc333/tasks/abc333_g) いちばん近い分数を探す

## 実装
Input: two integers "p q", 1 <= p, q <= 99, else Viz.fail('分子と分母を 1〜99 の整数 2 つで書いてください'); divide both by the gcd; count the steps with the subtractive Euclid (while p != q subtract the smaller from the larger), more than 12 steps: Viz.fail('この分数は木の深いところにあります。12 段までの分数にしてください'). parse returns { p, q } (reduced). inputHelp: 分子と分母を空白で区切って書く (1〜99、木の 12 段目まで)。
Presets: 5/7 (5 7); 円周率の近似 22/7 (22 7); 黄金比に近い 21/13 (21 13); 8/3 (8 3).
Random: p, q in 1..20; repeat until the reduced fraction needs at most 10 steps.
Views: tree 'Stern-Brocot 木' (nodes: the visited fractions and, for every visited fraction that was left, both its children, the left child first; label `${a}/${b}`; 'done' for the target when found, else 'active' if visited, else ''; plus 'cur' for m; edgeState 'now' on the edge walked in this step); table '範囲' (head = ['分数', '値'], rows lo, m, hi: the fraction and its decimal value with 4 digits, '∞' for 1/0); list '道' (items 左 or 右).
Steps: first at [init, mid] `目的は ${p}/${q}。lo = 0/1、hi = 1/0 の中間の 1/1 から始める。`; per move one step after the move at [right, mid] `${p}/${q} は ${a}/${b} より大きいので、右へ進む。次は (${lo num} + ${hi num}) / (${lo den} + ${hi den}) = ${m}。` (lo and hi after the update) or at [left, mid] with より小さいので、左へ進む; last at [eq] `${p}/${q} が見つかった。1/1 から ${k} 回進んだ。`
Result: the path as a string of 'L' and 'R' ('' for 1/1).

## 愚直解
input: { p, q } (reduced fraction). Result: the string built by: while p != q: if p > q append 'R' and p -= q, else append 'L' and q -= p.
