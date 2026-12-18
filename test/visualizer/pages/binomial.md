title: 二項係数 (階乗の前計算)
lead: 階乗とその逆元を表にしておくと、C(n, k) mod p が掛け算 2 回で求まる。
source: Math/binomial.hpp
complexity: 前計算 O(N)、質問 O(1)

## 定義
素数 p で割った余りで、二項係数 C(n, k) = n! / (k! (n − k)!) を何回も求める。n は p より小さいとする。

割り算は逆元 (掛けると 1 になる数) の掛け算に直す。0! から N! までの階乗と、その逆元を先に表にしておけば、1 つの質問は表を 3 か所見て掛けるだけで済む。

逆元を 1 つずつ計算すると、1 個につき O(log p) かかる。そこで、まず N! の逆元だけをフェルマーの小定理 (a^(p−2) が a の逆元) で求める。(i − 1)! の逆元は i! の逆元に i を掛けたものなので、残りは後ろから順に掛けるだけで求まる。

## 疑似コード
fact|i = 1, ..., N の順に: i! = (i − 1)! × i
inv|N! の逆元を (N!)^(p − 2) で求める
back|i = N, ..., 1 の順に: (i − 1)! の逆元 = i! の逆元 × i
query|C(n, k) = n! × (k! の逆元) × ((n − k)! の逆元)

## 用語
逆元: a に掛けると p で割った余りが 1 になる数。

## 凡例
cell active: いま求めた値
cell range: 計算に使う値
cell done: 質問で掛ける 3 つの値

## 問題
- [Library Checker - Binomial Coefficient (Prime Mod)](https://judge.yosupo.jp/problem/binomial_coefficient_prime_mod) そのまま解ける
- [ABC145 D - Knight](https://atcoder.jp/contests/abc145/tasks/abc145_d) 移動の回数を決めると、1 つの二項係数になる
- [ABC156 D - Bouquet](https://atcoder.jp/contests/abc156/tasks/abc156_d) n が大きいときは、k 個の積で求める
- [ABC034 C - 経路](https://atcoder.jp/contests/abc034/tasks/abc034_c) 格子の道の数

## 実装
Input text: the first line is "N p" (1 <= N <= 14, p a prime with N < p <= 31), then 1..4 lines "n k" (0 <= k <= n <= N). Write the parser yourself with Viz.fail: 1 行目に「N p」を書いてください (N は 1〜14) / p は N より大きい 31 以下の素数にしてください / 質問は「n k」の形で 1〜4 行書いてください / 0 ≦ k ≦ n ≦ ${N} にしてください. parse returns { N, p, queries: [[n, k], ...] }. inputHelp: 1 行目に「N p」(N は 14 まで、p は N より大きい 31 以下の素数)、続けて質問「n k」を 1 行ずつ (4 行まで)。
Presets: 基本の例 (8 11 / 8 3 / 6 2 / 5 5); p が小さめ (10 13 / 10 4 / 9 1 / 7 3); 長い表 (14 17 / 14 7 / 12 5).
Random: N random 6..12, p a random prime from 13, 17, 19, 23, 3 random queries.
Views: table '階乗と逆元' (head = i = 0..N, rows 'i!' and 'i! の逆元', null until computed; the cell computed in this step 'active'; the cell it was computed from 'range'; in a query step the three cells n!, inverse of k!, inverse of (n-k)! 'done'); list '答え' (vertical, items `C(${n}, ${k}) = ${value}`).
Steps: 0! = 1 is already there in the first step. Per i = 1..N at [fact] `${i}! = ${previous} × ${i} = ${value} (mod ${p})。`; at [inv] `${N}! = ${f} の逆元は ${f}^${p - 2} = ${value}。`; per i = N..1 at [back] `${i - 1}! の逆元 = ${inverse of i!} × ${i} = ${value}。`; per query at [query] `C(${n}, ${k}) = ${a} × ${b} × ${c} = ${value} (mod ${p})。`
Result: the array of the answers.

## 愚直解
input: { N, p, queries: [[n, k], ...] }. For every query compute the exact binomial coefficient with Pascal's triangle, then the remainder modulo p. Result: the array of these numbers.
