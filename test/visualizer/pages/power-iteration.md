title: べき乗法 (一番大きい固有値)
lead: ベクトルに行列を掛け続けると、一番よく伸びる向きにそろっていく。その伸びる倍率が、一番大きい固有値になる。
source: Math/power-iteration.hpp
complexity: 1 回が O(A の 0 でない成分の数)

## 定義
行列 A に対して A v = λ v (v ≠ 0) となる v を固有ベクトル、λ を固有値という。固有ベクトルは「A を掛けても向きが変わらないベクトル」で、λ はその伸びる倍率になる。絶対値が一番大きい固有値と、その固有ベクトルを求める。

対称行列では、どんなベクトルも固有ベクトルの足し合わせで書ける。A を k 回掛けると、それぞれの成分は λ の k 乗倍になる。k が大きいと、絶対値が一番大きい λ の成分だけが目立つようになり、向きがその固有ベクトルにそろう。長さが大きくなりすぎないように、毎回 1 にそろえる (正規化)。

固有値の近似値には、v^T A v (レイリー商) を使う。向きの誤差の 2 乗で正しい値に近づくので、ベクトルより早く決まる。2 番目に大きい固有値との比が小さいほど、速くそろう。

ウェブページの重要度 (PageRank) は、この方法で求める代表的な例である。

## 疑似コード
init|長さ 1 のベクトル v から始める
mul|くり返す: w = A v を求める
rayleigh|  λ = v · w (固有値の近似値)
norm|  v = w ÷ |w| (長さを 1 にそろえる)
end|λ が変わらなくなったら終わり

## 用語
固有値: A を掛けても向きが変わらないベクトルの、伸びる倍率。
正規化: 向きを変えずに、長さを 1 にすること。

## 凡例
edge now: いまのベクトル v
edge alt: A を掛けたベクトル w
edge off: 前のベクトル
edge done: 固有ベクトルの向き
cell active: いま求めた値

## 問題
- [Library Checker - Pow of Matrix](https://judge.yosupo.jp/problem/pow_of_matrix) 行列を何回も掛ける計算。固有値がわかると、どのくらいの速さで大きくなるかがわかる

## 実装
A symmetric 2 x 2 matrix, so that the vectors can be drawn. Input text: one line "a b c" (integers -9..9): the matrix [[a, b], [b, c]]. The eigenvalues are (a + c) / 2 ± sqrt(((a - c) / 2)^2 + b^2); the parser requires that their absolute values differ: the larger one is at least 1.15 times the smaller one and not 0. Write the parser yourself with Viz.fail: 「a b c」を 1 行に書いてください (-9〜9 の整数) / 2 つの固有値の絶対値が近すぎます。別の行列にしてください. parse returns [a, b, c]. inputHelp: 対称行列 a b / b c を「a b c」で 1 行に書く (-9〜9 の整数)。
Presets: 基本の例 (2 1 3); ゆっくりそろう (5 1 4); 負の固有値 (-4 2 1); 速くそろう (9 3 1).
Random: a, c random -6..9, b random 1..5, retry until the condition holds.
Start vector: (1, 0) if |b| > 0; if b = 0: (0.8, 0.6). If the start vector is orthogonal to the wanted eigenvector (|dot| < 1e-9) use (0.6, 0.8).
Iterate until |λ - the former λ| < 1e-10 (at most 400 rounds); show the rounds 1..10 one by one with the steps below; all the further rounds in one jump.
Number format fmt(v): at most 4 decimals without trailing zeros, never '-0'.
Views: plane 'ベクトルの向き' (circles: the unit circle around (0, 0), state ''; points: the origin with label 'O'; lines: the eigenvector direction as a line through the origin from -1.3 to 1.3 'done' in the last step only; the last 4 former vectors 'off', v 'active', in the mul and rayleigh steps w drawn with the length 1.3 in its direction 'alt'; no fitLines, but add two points without label at (1.35, 1.35) and (-1.35, -1.35)); table '近似値' (head ['v', 'w = A v', 'λ'], rows named by the round, the last 8 rounds; vectors as `(${fmt}, ${fmt})`; null until known; the cells computed in this step 'active').
Steps: first at [init] `長さ 1 のベクトル (${v}) から始める。`; per shown round: at [mul, rayleigh] `A を掛けて (${w})。固有値の近似値は ${fmt(lambda)}。` and at [norm] `長さを 1 にそろえて、v = (${v})。`; the jump at [mul, rayleigh, norm] `さらに ${t} 回くり返した。固有値の近似値は ${fmt(lambda)}。`; last at [end] `値が変わらなくなった。絶対値が一番大きい固有値は ${fmt(lambda)}。`
Result: the eigenvalue λ (a number, not rounded).

## 愚直解
input: [a, b, c] for the symmetric matrix [[a, b], [b, c]], module.exports = (input, result). The eigenvalues are (a + c) / 2 ± sqrt(((a - c) / 2)^2 + b^2). Take the one with the larger absolute value. If Math.abs(result - it) <= 1e-6 return result, otherwise return the eigenvalue.
