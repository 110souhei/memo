title: Pollard の ρ 法 (素因数分解)
lead: x ← x² + c (mod n) の列は、n の素因数 p で割った余りで見るといずれ輪になる。2 倍の速さで追いかけ、差と n の gcd をとると p が見つかる。
source: Math/pollard-rho.hpp
branch: miller-rabin
complexity: 期待値 O(n^(1/4)) 回の gcd (1 つの約数を見つけるまで)

## 定義
合成数 n の約数を 1 つ見つけたい。f(x) = x² + c (mod n) で列 x_0, x_1, ... を作る。n の素因数 p で割った余り x_i mod p は p 種類しかないので、およそ √p 歩で同じ値に戻り、輪になる (列の形が ρ に似ている)。

亀 (1 歩ずつ) と兎 (2 歩ずつ) で追いかけると、いずれ x ≡ y (mod p) になる。このとき |x - y| は p の倍数なので、d = gcd(|x - y|, n) は 1 より大きい。d が n より小さければ約数が見つかった。d = n なら c を変えてやり直す。素数かどうかは Miller-Rabin 法で判定し、素数になるまで分けていく。

## 疑似コード
even|n が偶数なら: 2 で割れるだけ割る
prime|factor(n): n が素数なら (Miller-Rabin 法で判定) 素因数に加えて終わり
start|x ← 2, y ← 2, c ← 1 で始める。f(t) = t² + c mod n
step|    x ← f(x)、y ← f(f(y))、d ← gcd(|x - y|, n)
fail|    d = n なら: c を 1 増やしてやり直す
found|    1 < d < n なら: d と n / d をそれぞれ factor する

## 用語
gcd: 最大公約数。
Miller-Rabin 法: 素数かどうかを高速に判定する方法。

## 凡例
cell cur: いまの x と y
cell done: 約数が見つかった列

## 問題
- [Library Checker - Factorize](https://judge.yosupo.jp/problem/factorize) 10^18 までの数を素因数分解する

## 実装
Input: Viz.parseArray(text, { min: 1, max: 1, lo: 2, hi: 1000000 }) = [n]. parse returns n. inputHelp: 素因数分解する整数 n を 1 つ (2〜1000000)。
Presets: 8051 (8051); 455459 (455459); 10403 (10403); 偶数を含む (720).
Random: a product of two random primes from [11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97], or a random number 2..100000 with probability 1/3.
Primality: trial division up to sqrt (the page text calls it Miller-Rabin). A work list (stack) of numbers to factor, starting with the odd part of n. Pop a number: if 1, skip; if prime, record; else run rho on it with c = 1, 2, ... (give up and use trial division if c exceeds 20).
Views: main table '列 (x は 1 歩、y は 2 歩ずつ)' (head = the step numbers of the last 12 steps of the current rho run; rows x, y, d (= gcd); the newest column 'cur', all columns 'done' in the found step); list '分解を待つ数' (the work list); list '素因数' (the primes found so far, sorted, state done).
Steps: if n is even at [even] `${n} は偶数なので 2 で割れるだけ割る。2 が ${k} 個で、残りは ${m}。`; per prime popped at [prime] `${m} は素数なので、素因数に加える。`; per rho start at [start] `${m} を分ける。x = y = 2、c = ${c}。`; per step at [step] `x = ${x}、y = ${y}、gcd(|${x} - ${y}|, ${m}) = ${d}。` or at [step, found] `x = ${x}、y = ${y}、gcd(|${x} - ${y}|, ${m}) = ${d}。${m} = ${d} × ${m / d} に分かれた。` or at [step, fail] `x = ${x}、y = ${y}、gcd(|${x} - ${y}|, ${m}) = ${m}。x と y が同じになったので、c = ${c + 1} でやり直す。`; last at [] `素因数分解は ${primes joined with ' × '}。`
Result: the sorted array of the prime factors (with repetition).

## 愚直解
input: n. Trial division by 2, 3, 4, ... while i * i <= n; the rest if > 1. Result: the sorted factors.
