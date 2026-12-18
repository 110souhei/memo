title: 区間ふるい (エラトステネスの区間版)
lead: √R までの素数を普通のふるいで求め、その倍数を区間 [L, R) から消す。残った数が区間の素数になる。
source: Math/segmented-sieve.hpp
complexity: O(√R log log R + (R − L) log log R)

## 定義
L, R が大きくても R − L が小さければ、区間 [L, R) の素数を全部求められる。区間の合成数 n は √n 以下 (つまり √R 以下) の素因数を持つので、√R までの素数の倍数を区間から消せば、残りが素数になる。

まず √R までの素数を普通のエラトステネスのふるいで求める。素数 p ごとに、区間の中の p の倍数のうち p^2 以上のもの (max(p^2, L 以上で最小の p の倍数) から p おき) を消す。p^2 より小さい倍数は、もっと小さい素因数で消えているので、始める位置はそこでよい。区間の長さ分の配列だけで済むので、R が 10^12 でも R − L が 10^6 程度なら動く。

## 疑似コード
small|√(R − 1) 以下の素数を、普通のふるいで求める
mark|素数 p ごとに: max(p^2, L 以上で最小の p の倍数) から p おきに、区間の数を消す
end|消されずに残った数が素数

## 凡例
cell off: 消した数
cell active: いま消した数
cell done: 素数 / 使い終えた素数
cell cur: いま使っている素数

## 問題
- [ABC227 G - Divisors of Binomial Coefficient](https://atcoder.jp/contests/abc227/tasks/abc227_g) N − K + 1 から N までの数を、区間ふるいで素因数分解する

## 実装
Input text: one line "L R" with 2 <= L < R <= 100000 and R - L <= 24. Write the parser yourself with Viz.fail: 「L R」の 2 つの整数を書いてください / 2 ≦ L < R ≦ 100000 にしてください / R − L は 24 以下にしてください. parse returns { L, R }. inputHelp: 「L R」(区間 [L, R) の素数を求める。2 ≦ L < R ≦ 100000、R − L ≦ 24)。
Presets: 基本の例 (100 124); 小さい区間 (2 26); 大きな数 (99980 100000).
Random: L = Viz.rand(2, 99000), R = L + Viz.rand(10, 24).
Small primes: all primes p with p * p <= R - 1. Only the primes that remove at least one number (start = max(p * p, the first multiple of p that is >= L) < R) get a step; they are the 使う素数.
Views: table '区間の数' (head = the numbers L..R-1 as strings; one row 'ふるい' whose cells are the numbers: removed 'off', removed in this step 'active' (also when it was removed before), from the last step on the remaining numbers 'done'); list '使う素数' (the small primes that remove something, in order; the current one 'cur', the finished ones 'done').
Steps: first at [small] `√(${R - 1}) 以下の素数は ${count} 個 (${the first up to 8 joined with ', '}${count > 8 ? ', …' : ''})。そのうち区間に消す数があるのは ${k} 個。`; per used prime p at [mark] `素数 ${p}: ${start} から ${p} おきに ${numbers joined with ', '} を消す。`; last at [end] `残った ${k} 個が素数: ${primes joined with ', ' or 'なし'}。`
Result: the array of the primes in [L, R).

## 愚直解
input: { L, R }. For every n in [L, R) test primality by trial division. Result: the primes in increasing order.
