title: 多項式の根を全部求める (Durand–Kerner 法)
lead: 複素数の根 N 個を、いっせいに近づける。それぞれの点が、ほかの点から遠ざかりながら根に集まっていく。
source: Math/durand-kerner.hpp
complexity: 1 回のくり返しが O(N^2)

## 定義
最高次の係数が 1 の N 次の多項式 P(x) は、複素数の範囲で N 個の根を持ち、P(x) = (x − z1)(x − z2) … (x − zN) と因数分解できる。この根を全部求める。

いま z1 以外の根がわかっているとすると、P(x) ÷ ((x − z2) … (x − zN)) = x − z1 なので、どんな x についても、z1 = x − P(x) ÷ ((x − z2) … (x − zN)) と求まる。

実際にはほかの根もわからないので、いまの近似値を代わりに使い、全部の点を同時に更新する。点が根に近づくと誤差が急に小さくなり、重根がなければ、正しい桁数が 1 回ごとに約 2 倍になる。根に必ず届くという証明はないが、円周の上にずらして置いた点から始めれば、ほとんどの多項式でうまくいく。

## 疑似コード
monic|全体を最高次の係数で割る
init|半径 1 + max |係数| の円の上に、N 個の点を等間隔に置く
eval|くり返す: 点 z_i ごとに P(z_i) を求める
delta|  ほかの点との差の積で割り、動く量とする
move|  全部の点を同時に動かす
end|動く量が十分小さくなったら終わり

## 用語
複素平面: 横軸を実部、縦軸を虚部として、複素数を点で表した平面。
重根: 2 回以上現れる根。

## 凡例
point active: いまの近似値
point done: 求まった根
edge alt: 今回の動き
edge off: 前の動き
cell active: いま求めた値
cell done: 求まった値

## 問題
- [ABC026 D - 高橋君ボール1号](https://atcoder.jp/contests/abc026/tasks/abc026_d) 方程式の解を 1 つ求める問題。実数の解 1 つだけなら二分探索で十分で、この方法は全部の根が要るときに使う

## 実装
Input text: one line with 3..7 integers -50..50, the coefficients from the constant term up to the highest degree, the last one != 0. Write the parser yourself with Viz.fail: 係数を定数項から順に 3〜7 個書いてください (-50〜50 の整数) / 最高次の係数は 0 以外にしてください. parse returns the array. inputHelp: 係数を定数項から順に 3〜7 個 (-50〜50 の整数。最後は最高次の係数で、0 以外)。
Presets: 基本の例 (-6 11 -6 1); 1 の 6 乗根 (-1 0 0 0 0 0 1); 複素数の根がある (10 -4 3 -2 1); 重根がある (4 -8 5 -1).
Random: degree random 3..5, coefficients random -6..6, the last one 1.
With c = the monic coefficients, R = 1 + max |c_i| (i < N), z_k = R * exp(i (2 pi k / N + 0.123456789)). All new values are computed from the old ones (simultaneous update). Iterate until every |delta| < 1e-12 or 400 iterations were done; show the iterations 1..12 one by one, then every further iteration only in one jump (one step for all the remaining ones).
Number format fmt(v): at most 3 decimals without trailing zeros, never '-0'; a complex number as `${re} + ${im}i` or `${re} − ${|im|}i` (im rounding to 0: only re).
Views: plane '複素平面' (points: the current z_k 'active' with label = k, in the last step 'done'; lines: for every k the path of the former positions: the last move 'alt', the earlier ones 'off'; polygons and circles empty; but after the 6th iteration show only the last 3 moves of every path, so that the box becomes small enough); table '近似値' (head ['z', '|P(z)|', '動いた量'], N rows named 0..N-1; |P(z)| and 動いた量 with 3 significant digits; null in the init step for 動いた量; rows 'active' while iterating, 'done' in the last step).
Steps: first at [monic, init] `半径 ${fmt(R)} の円の上に ${N} 個の点を置く。`; per shown iteration at [eval, delta, move] `${t} 回目: いちばん大きく動いた点の移動量は ${d}。`; the jump at [eval, delta, move] `さらに ${t} 回くり返した。移動量は ${d}。`; last at [end] `根が ${N} 個とも求まった。`
Result: the array of [re, im], sorted by re, then by im (numbers within 1e-6 count as equal for re).

## 愚直解
input: the array of coefficients (constant term first), module.exports = (input, result). result must be an array of N = input.length - 1 pairs [re, im]. Multiply (x - z) for all the pairs and then by the leading coefficient with complex arithmetic; every coefficient of the product must agree with input (real part) and 0 (imaginary part) within 1e-3 * (1 + max |coefficient|). Return result if this holds, otherwise a string with the first difference.
