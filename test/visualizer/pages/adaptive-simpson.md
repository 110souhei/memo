title: 適応的シンプソン法 (数値積分)
lead: 関数を放物線で近似して面積を求める。半分に分けて計算し直した値との差が大きいところだけを、さらに細かく分ける。
source: Math/adaptive-simpson.hpp
complexity: 分けた区間の数に比例

## 定義
関数 f の区間 [a, b] での定積分 (グラフの下の面積) を、f の値だけを使って求める。

両端と真ん中 m の 3 点を通る放物線で f を近似すると、その面積は S(a, b) = (b − a) / 6 × (f(a) + 4 f(m) + f(b)) になる (シンプソンの公式)。3 次以下の多項式なら正確な値になる。

区間を半分に分けて計算した S(a, m) + S(m, b) と、分ける前の S(a, b) の差は、誤差の大きさの目安になる。差が 15 ε 以下なら、その区間は終わりにする (差の 1/15 を足すと、もっと正確になる)。大きければ、左右それぞれについて許す誤差を ε / 2 にして、同じことをくり返す。変化の激しいところだけが細かく分かれる。

## 疑似コード
whole|S = 区間 [a, b] の放物線の面積
half|左右半分ずつの面積 SL, SR を求め、差 D = SL + SR − S を見る
accept|  |D| ≤ 15 ε: SL + SR + D / 15 を答えに足す
split|  大きければ: 左半分と右半分を、それぞれ ε / 2 で計算する
end|全部の区間の和が積分の値

## 用語
ε: 許す誤差の大きさ。

## 凡例
polygon active: いまの区間の、半分ずつの放物線の面積
polygon done: 終わった区間
point cur: いまの区間で f を計算した 5 点
point done: 前に f を計算した点
edge use: 関数 f のグラフ
edge alt: いまの区間全体の放物線
cell active: いまの区間の値

## 問題
- [AOJ 1313 - Intersection of Two Prisms](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=1313) 断面積が x の 2 次以下の式になる区間ごとに、シンプソンの公式を使う

## 実装
Input text: one line "f a b eps": f is one of sin, exp, sqrt, peak; a < b numbers with at most 2 decimals; eps is 0.1, 0.01 or 0.001. sin: sin(x) + 1 with -10 <= a < b <= 10; exp: e^x with -5 <= a < b <= 3; sqrt: √x with 0 <= a < b <= 10; peak: 1 / (1 + 25 x^2) with -3 <= a < b <= 3. Write the parser yourself with Viz.fail: 「関数 a b 誤差」を 1 行に書いてください / 関数は sin、exp、sqrt、peak のどれかにしてください / ε は 0.1、0.01、0.001 のどれかにしてください / ${name} の範囲は ${lo} ≦ a < b ≦ ${hi} にしてください. parse returns { f: name, a, b, eps }. inputHelp: 「関数 a b 誤差」を 1 行に。関数は sin (sin x + 1)、exp (e^x)、sqrt (√x)、peak (1/(1+25x^2))、誤差は 0.1、0.01、0.001。
Presets: 基本の例 (peak -2 3 0.01); ゆるやかな関数 (sin 0 6 0.01); 0 で急に変わる (sqrt 0 4 0.001); 粗い誤差 (exp -2 2 0.1).
Random: f random; a and b = random integers inside the range of f with b - a >= 2; eps = 0.01.
Recursion rec(a, b, eps, depth) with depth limit 8 (at depth 8 accept in any case): simpson(a, b) = (b - a) / 6 * (f(a) + 4 f((a + b) / 2) + f(b)); m = (a + b) / 2; D = simpson(a, m) + simpson(m, b) - simpson(a, b); accept if |D| <= 15 * eps.
Number format fmt(x): 4 decimals without trailing zeros, never '-0'. Interval ends with 3 decimals without trailing zeros.
Views: plane 'グラフ' (fitLines: true; polygons, in this order: for every finished interval the area under its two parabolas 'done' (group 0), for the current interval the area under the two parabolas of its halves 'active': a polygon = (l, 0), then 9 points on the parabola through the 3 points of each half, then (r, 0); lines: the graph of f as 120 consecutive segments over the whole [a, b] with state 'use', and in a half step the parabola through the 3 points of the whole current interval as 16 segments 'alt', the x-axis from (a, 0) to (b, 0) with state ''; points: all points where f was computed so far 'done' without label, the 5 points of the current interval 'cur'); table '計算' (head ['区間', 'S', 'SL + SR', '差 D', '15 ε'], one row per interval of the last 10 processed ones, named by its number (1, 2, 3, ...); the row of the current one 'active'); list '答えに足した和' (one item fmt(sum), empty before the first accepted interval).
Steps: first at [whole] `区間 [${a}, ${b}] を 1 つの放物線で近似すると、面積は ${fmt(S)}。` (the 3 points 'cur', the parabola 'alt', no 'active' polygon, the table has no rows); per call one step: at [half, accept] `[${l}, ${r}]: 差は ${fmt(D)}。15 ε = ${fmt(15 * eps)} 以下なので、ここは終わり。` (the interval is now 'done' and its value added to the sum; the 5 points 'cur', the parabola of the whole interval 'alt'); at [half, split] `[${l}, ${r}]: 差は ${fmt(D)}。15 ε = ${fmt(15 * eps)} より大きいので、半分に分ける。` (the polygon 'active'; then the left half, then the right half with eps / 2); at the depth limit at [half, accept] `[${l}, ${r}]: 十分細かく分けたので、ここは終わり。`; last at [end] `${count} 個の区間に分けて、積分の値は ${fmt(sum)}。` (count = the number of accepted intervals).
In the messages write the differences with their absolute value.
Result: the sum (not rounded).

## 愚直解
input: { f, a, b, eps } with f = 'sin' (Math.sin(x) + 1), 'exp' (Math.exp(x)), 'sqrt' (Math.sqrt(x)) or 'peak' (1 / (1 + 25 x x)), module.exports = (input, result). Integrate with the closed forms: sin: (b - a) - (cos b - cos a); exp: e^b - e^a; sqrt: 2/3 (b^1.5 - a^1.5); peak: (atan(5 b) - atan(5 a)) / 5. If Math.abs(result - exact) > 20 * eps return a string with the exact value, otherwise return result itself.
