title: Miller–Rabin 素数判定
lead: n − 1 = d · 2^s と分け、a^d, a^(2d), ..., a^(2^(s−1) d) を調べる。n が素数なら、1 か n − 1 が決まった形で現れる。
source: Math/pollard-rho.hpp
branch: miller-rabin
complexity: O(k log n) (k は使う底の個数)

## 定義
n が素数かどうかを、試し割りより速く判定する。n が奇素数なら、1 の平方根は ±1 しかない。

n − 1 = d · 2^s (d は奇数) と書く。底 a について x = a^d mod n を求め、2 乗をくり返して a^(2d), ..., a^(2^(s−1) d) を作る。n が素数なら、フェルマーの小定理から a^(n−1) = 1 で、その平方根をたどると「x = 1 から始まる」か「途中で n − 1 が出る」のどちらかになる。どちらも起きなければ n は合成数と確定する (a は証拠)。いくつかの決まった底ですべて通れば素数と判定する。このページは底 2, 3, 5, 7 を使う (n < 3,215,031,751 なら正しい)。ライブラリは 64 ビット全体で正しくなる 7 個の底を使う。

## 疑似コード
small|n < 2 なら素数でない。n が 2 か底なら素数、偶数なら合成数
split|n − 1 = d · 2^s (d は奇数) と分ける
base|底 a ごとに: x = a^d mod n
pass|  x = 1 か x = n − 1 なら、この底は通る
square|  そうでなければ s − 1 回まで 2 乗し、n − 1 が出れば通る
fail|  最後まで n − 1 が出なければ、n は合成数
prime|全部の底で通れば素数

## 用語
証拠: n が合成数であることを示した底 a。

## 凡例
cell active: 1 または n − 1 (底が通った値)
cell cur: いま求めた値

## 問題
- [Library Checker - Primality Test](https://judge.yosupo.jp/problem/primality_test) 10^18 までの数の素数判定
- [AOJ ALDS1_1_C - Prime Numbers](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_1_C) 素数の個数を数える (試し割りでも解ける)

## 実装
Input: one integer n, 1 <= n <= 10^7 (write the parser: the trimmed text must match /^\d+$/ and be in range, else Viz.fail('1 以上 10000000 以下の整数を 1 つ書いてください')). parse returns n (a number). inputHelp: 判定する整数 n (1〜10^7)。
Presets: 素数 (997); カーマイケル数 (561); 底 2 をすり抜ける数 (2047); 大きな素数 (9999991).
Random: with probability 1/4 a Carmichael number from [561, 1105, 1729, 2465, 2821, 6601, 8911], otherwise a random integer 2..99999 (odd with probability 3/4).
Bases 2, 3, 5, 7; a base a >= n is skipped. Multiplication mod n: n <= 10^7, so x * x < 10^14 is exact in doubles.
Views: table 'a^(d·2^r) mod n' (head `r=${r}` for r = 0..s-1 (one column 'r=0' before the split step), one row per base named `a = ${a}` with the values computed so far (null otherwise); cells equal to 1 or n − 1 'active', the cell computed in this step 'cur' (with active if it is 1 or n − 1)); list 'n − 1 = d · 2^s' (items `n = ${n}`, `d = ${d}`, `s = ${s}`; empty before the split step); list '判定' (one item: null until decided, then '素数' or '合成数').
Steps: small cases (the only step): at [small] `n = ${n} は 2 より小さいので素数ではない。` / `n = ${n} は 2 なので素数。` / `n = ${n} は底のひとつで、素数。` / `n = ${n} は偶数なので合成数。`; otherwise first at [split] `n − 1 = ${n - 1} = ${d} × 2^${s}。`; per base at [base] `a = ${a}: ${a}^${d} mod ${n} = ${x}。` (at [base, pass] with `${x === 1 ? '1' : 'n − 1'} なので、この底は通る。` appended when x is 1 or n − 1); per squaring at [square] `2 乗して ${x}。` (at [square, pass] with `n − 1 が出たので、この底は通る。` appended when x = n − 1); when s − 1 squarings end without n − 1 at [fail] `n − 1 が出なかったので、n は合成数 (a = ${a} が証拠)。` (the last step); if all bases pass, last at [prime] `底 ${bases used joined with ', '} がすべて通ったので、素数と判定する。`
Result: true if prime, false otherwise.

## 愚直解
input: n (a number). Trial division up to sqrt(n). Result: true if n >= 2 and n has no divisor in 2..sqrt(n), otherwise false.
