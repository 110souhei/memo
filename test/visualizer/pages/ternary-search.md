title: 三分探索 (整数の凸関数の最小値)
lead: 区間を 3 つに分ける 2 点 m1 < m2 の値を比べ、最小がないとわかった端の 1/3 を捨てる。区間が小さくなったら残りを全部調べる。
source: Misc/ternary-search.hpp
complexity: O(log N)

## 定義
凸な関数 f (隣どうしの差 f(x + 1) − f(x) が増えていく、つまり谷が 1 つの形) の、整数区間 [lo, hi] での最小値を、f を O(log N) 回だけ呼んで求める。

区間を 3 等分する 2 点 m1 < m2 をとる。f(m1) > f(m2) なら、凸なので m1 より左に最小はない (左端から m1 までを捨てる)。f(m1) ≤ f(m2) なら、最小の値は m2 より左にもある (m2 から右端までを捨てる)。1 回で区間が 2/3 になるので O(log N) 回で済む。区間が 3 点以下になったら全部調べる。差 f(x + 1) − f(x) の符号を二分探索しても同じことができる。実数の場合は黄金分割探索で f を呼ぶ回数を減らせる。

## 疑似コード
loop|hi − lo ≥ 3 の間: m1 = lo + ⌊(hi − lo) / 3⌋、m2 = hi − ⌊(hi − lo) / 3⌋
left|  f(m1) > f(m2) なら lo = m1 + 1
right|  そうでなければ hi = m2 − 1
check|残りの区間を全部調べて最小値を答える

## 凡例
bar cur: m1 と m2
bar off: 捨てた部分
bar done: 最小値
box range: いまの区間

## 問題
- [ABC279 D - Freefall](https://atcoder.jp/contests/abc279/tasks/abc279_d) 凸関数の最小値 (整数で三分探索する)
- [ARC054 B - ムーアの法則](https://atcoder.jp/contests/arc054/tasks/arc054_b) 実数で三分探索する

## 実装
Input: Viz.parseArray(text, { min: 3, max: 16, lo: 0, hi: 40 }); check that the differences f[x + 1] - f[x] are non-decreasing: Viz.fail('隣どうしの差が増えていく (凸な) 列にしてください'). parse returns the array f (f(x) = f[x], x = 0..N-1). inputHelp: f(0), f(1), ... を空白区切りで (3〜16 個、0〜40、隣どうしの差が増えていく列)。
Presets: 基本の例 (30 22 15 10 6 3 2 2 4 9 15 23 32); 端が最小 (2 4 7 11 16 22 29 37); 平らな谷 (20 12 6 3 3 3 3 5 9 14).
Random: length 12: 11 differences = sorted random integers in -6..6; f(0) = 0 and prefix sums; then shift so that the minimum is Viz.rand(0, 3); retry if the maximum exceeds 40.
Views: bars 'f(x)' (values: v = f[x], label = x; state: outside the current [lo, hi] 'off', m1 and m2 of this step 'cur', the answer 'done' in the last step; boxes: one box from lo to hi with height = the largest f in [lo, hi], state 'range'); list '区間' (items `lo = ${lo}`, `hi = ${hi}`).
In a loop step the views show the range after the update and m1, m2 of this step.
Steps: first at [] `区間 [0, ${N - 1}] から始める。`; per iteration at [loop, left] `[${lo}, ${hi}]: f(${m1}) = ${a} > f(${m2}) = ${b} なので、最小は ${m1} より右。lo = ${m1 + 1}。` or at [loop, right] `[${lo}, ${hi}]: f(${m1}) = ${a} ≤ f(${m2}) = ${b} なので、最小の値は ${m2} より左にもある。hi = ${m2 - 1}。` (lo and hi before the update); last at [check] `残りの ${values like 'f(5) = 3' joined with ', '} を全部調べると、最小は f(${x}) = ${v}。` (x = the first minimum)
Result: the minimum value.

## 愚直解
input: the array f. Result: the smallest value of f.
