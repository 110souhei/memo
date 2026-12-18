title: 部分集合の畳み込み
lead: 集合 S を、重ならない 2 つの部分に分ける方法全部についての和を、要素の個数で層に分けて求める。
source: Math/subset-convolution.hpp
complexity: O(2^N N^2)

## 定義
N 個の要素の部分集合に値を付けた 2 つの表 f, g がある。どの集合 S についても、h(S) = Σ f(T) g(S ＼ T) (T は S の部分集合全部) を求める。定義どおりに計算すると O(3^N) かかる。

ゼータ変換 (部分集合の和) をしてから掛けると、T ∪ U = S となる組 (T, U) の和、つまり OR 畳み込みになる。しかし、これには T と U が重なる組も混ざってしまう。

T と U が重ならないことは、|T| + |U| = |T ∪ U| と同じである。そこで f を、要素の個数 |T| ごとに層に分け、層ごとにゼータ変換する。層 i の f と層 j の g の積を、層 i + j に足し、最後に元に戻してから、|S| = i + j の所だけを読めば、重ならない組の和だけが残る。

## 疑似コード
rank|f と g を、要素の個数ごとの層に分ける
zeta|層ごとにゼータ変換する (部分集合の和にする)
mul|集合 S ごとに: H(k, S) = Σ F(i, S) × G(k − i, S)
mobius|H を層ごとにメビウス変換で元に戻す
pick|h(S) = H(|S|, S) を取り出す

## 用語
ゼータ変換: どの集合の値も、その部分集合の値の和に置き換える変換。
メビウス変換: ゼータ変換の逆。

## 凡例
cell active: いま求めた層
cell done: 答えとして読む値
cell off: 重なる組の混ざった、使わない値

## 問題
- [Library Checker - Subset Convolution](https://judge.yosupo.jp/problem/subset_convolution) そのまま解ける
- [ABC321 G - Electric Circuit](https://atcoder.jp/contests/abc321/tasks/abc321_g) 連結な分け方だけを数えるときの引き算が、この形になる

## 実装
Input text: two lines, each with 2^n integers 0..9 (n = 1, 2 or 3; the same number in both lines): f and g, indexed by the bit mask. Write the parser yourself with Viz.fail: f と g を 1 行ずつ、2 行で書いてください / 個数は 2, 4, 8 個のどれかにして、f と g でそろえてください / 値は 0〜9 にしてください. parse returns { f, g }. inputHelp: f と g を 1 行ずつ。部分集合を 2 進数で表した 0, 1, 2, … の順に、2 個、4 個、8 個のどれか (値は 0〜9)。
Presets: 基本の例 (1 2 3 4 5 6 7 8 / 1 1 1 1 1 1 1 1); 1 個ずつの集合だけ (0 1 2 0 3 0 0 0 / 0 1 1 0 1 0 0 0); 要素が 2 つ (1 2 3 4 / 5 6 7 8).
Random: n = 3, values random 0..5.
Column heads: the masks written as n-digit binary strings.
Views: table 'f の層' and table 'g の層' (n + 1 rows named `${k} 個`, 2^n columns; first f(T) in the row |T| and 0 in the other rows; after the zeta steps the transformed values); table 'H' (n + 1 rows, null until the mul step of the row; after the mobius step of the row the values after the Möbius transform; in the last step the cells (|S|, S) 'done' and all the others 'off'); list 'h' (empty until the last step, then 2^n items `h(${mask}) = ${value}`). The layers computed in this step 'active' (a zeta step marks all cells of the row it changed).
Steps: first at [rank] `集合を、要素の個数 0〜${n} の層に分ける。`; at [zeta] `f を層ごとにゼータ変換し、部分集合の和にする。` and at [zeta] `g も同じように変換する。`; per k = 0..n at [mul] `H の層 ${k}: 個数の和が ${k} になる層の組を、列ごとに掛けて足す。`; per k = 0..n at [mobius] `H の層 ${k} を元に戻す。`; last at [pick] `集合 S の答えは、層 |S| に入っている。重ならない組だけの和になる。`
Result: the array h of 2^n numbers.

## 愚直解
input: { f, g }. For every mask S loop over all the submasks T of S and add f[T] * g[S ^ T]. Result: the array of the sums.
