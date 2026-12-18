title: べき級数の逆元 (ニュートン法)
lead: f × g = 1 となる g を、正しい項の数を 1, 2, 4, 8, … と倍にしながら求める。
source: Math/fps.hpp
complexity: O(N log N)

## 定義
形式的べき級数 f(x) = f0 + f1 x + f2 x^2 + … (f0 ≠ 0) について、f(x) g(x) = 1 となる g(x) の先頭 N 項を、素数 p で割った余りで求める。

低い次数から 1 項ずつ決めていくと O(N^2) かかる。そこでニュートン法を使う。g が先頭 m 項まで正しいとき、f g = 1 + (x^m 以上の項) になる。この誤差を E とすると、g (2 − f g) = g (1 − E) となり、f を掛けると (1 + E)(1 − E) = 1 − E^2 で、誤差は x^(2m) 以上の項だけになる。つまり、1 回で正しい項の数が 2 倍になる。

掛け算を数論変換で行えば、最後の 1 回が O(N log N) で、その前は半分ずつなので、全体でも O(N log N) で済む。対数、指数、平方根も、逆元と同じように倍々で求められる。

## 疑似コード
init|g = (f0 の逆元)。先頭 1 項が正しい
mul|m 項が正しい間: f × g を 2m 項まで求める
two|  2 − f g を求める (x^0 は 1、x^m より前は 0 になる)
next|  g ← g × (2 − f g) を 2m 項まで求める。正しい項が 2m 個になる
end|先頭 N 項を取り出す

## 用語
形式的べき級数: 項が無限に続いてもよい多項式。収束は考えず、係数の列として扱う。

## 凡例
cell done: 正しいとわかっている g の項
cell active: いま求めた値
cell range: 誤差の項

## 問題
- [Library Checker - Inv of Formal Power Series](https://judge.yosupo.jp/problem/inv_of_formal_power_series) そのまま解ける
- [Library Checker - Log of Formal Power Series](https://judge.yosupo.jp/problem/log_of_formal_power_series) f の微分 × f の逆元を積分する
- [Library Checker - Exp of Formal Power Series](https://judge.yosupo.jp/problem/exp_of_formal_power_series) 同じ倍々の方法で求める

## 実装
All numbers are modulo 97. Input text: one line with 1..12 integers 0..96, the coefficients f0, f1, ..., f0 != 0; N = the number of the coefficients. Use Viz.parseArray(text, { min: 1, max: 12, lo: 0, hi: 96 }) and Viz.fail('最初の係数は 0 以外にしてください'). parse returns the array f. inputHelp: f の係数を低い次数から順に (1〜12 個、0〜96、最初は 0 以外)。97 で割った余りで計算する。
Presets: 1 − x − x² (1 96 96 0 0 0 0 0 0 0 0 0); 基本の例 (3 1 4 1 5 9 2 6); 1 − x (1 96 0 0 0 0 0).
Random: 8 random integers 0..96, the first one 1..96.
m = 1 at first, M = min(2m, N) in every round. All products are cut to the first M terms. f, g are padded with 0.
Views: table '係数 (mod 97)' (head = x^0..x^(N-1) written as 0..N-1, rows f, g, 'f g', '2 − f g'; row f always complete; the row g has null for the terms that are not computed yet; the rows 'f g' and '2 − f g' are null before the mul step of the round and after its next step, and null for the terms >= M; the first m correct terms of g 'done'; the row computed in this step 'active', but in the mul step the terms m..M-1 of 'f g' that are not 0 'range'); list '正しい項の数' (the values of m so far, starting with 1).
Steps: at [init] `f の定数項 ${f0} の逆元は ${inv}。g = ${inv} で、先頭 1 項が正しい。`; per round at [mul] `f × g を ${M} 項まで求める。x^${m} 以上に誤差が残っている。`, at [two] `2 − f g を求める。`, at [next] `g に掛けて、先頭 ${M} 項が正しくなった。` (then m = M); last at [end] `先頭 ${N} 項がそろった。`
In the next step the terms of g below the new m are 'done' and the row is not 'active'.
Result: the array g of N numbers.

## 愚直解
input: the array f. g[0] = the inverse of f[0] modulo 97 (try all numbers 1..96); for i = 1..N-1: g[i] = -(sum over j = 1..i of f[j] * g[i - j]) * g[0] modulo 97, as a number 0..96. Result: the array g.
