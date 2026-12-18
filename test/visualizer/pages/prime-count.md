title: 素数の個数 (Lucy の方法)
lead: N 以下の素数の個数を、素数を全部並べずに求める。⌊N / i⌋ の形の数だけを、まとめてふるいにかける。
source: Math/prime-count.hpp
complexity: O(N^(3/4))

## 定義
N 以下の素数の個数 π(N) を求める。エラトステネスのふるいは N に比例する時間とメモリが要るが、個数だけなら、もっと速く求まる。

S(v, p) を「2〜v の整数のうち、p 以下の素数でふるいをかけたあとに残る数 (素数か、最小の素因数が p より大きい数) の個数」とする。最初は S(v) = v − 1 で、素数 p で新しく消えるのは、最小の素因数がちょうど p の合成数である。それは p × m (m ≤ v / p で、m の素因数が全部 p 以上) の形なので、個数は S(v / p) − S(p − 1) になる。

必要な v は N, ⌊N / 2⌋, ⌊N / 3⌋, … の値だけで、種類は約 2√N しかない。p^2 > v なら S(v) は変わらないので、p は √N まででよい。最後の S(N) が π(N) になる。

## 疑似コード
init|⌊N / i⌋ の形の v 全部について: S(v) = v − 1
prime|p = 2, 3, …, √N の順に: S(p) > S(p − 1) なら p は素数
update|  v ≥ p^2 の v を大きい順に: S(v) −= S(⌊v / p⌋) − S(p − 1)
skip|  素数でなければ何もしない
end|S(N) が答え

## 用語
⌊y⌋: y 以下の最大の整数。

## 凡例
cell active: いま減らした S(v)
cell range: 引く数に使う S
cell done: もう変わらない S(v) (v 以下の素数の個数)

## 問題
- [Library Checker - Counting Primes](https://judge.yosupo.jp/problem/counting_primes) そのまま解ける
- [Library Checker - Sum of Totient Function](https://judge.yosupo.jp/problem/sum_of_totient_function) 同じく ⌊N / i⌋ の値だけを考える

## 実装
Input text: one line with the integer N (2 <= N <= 120). Write the parser yourself with Viz.fail('2〜120 の整数 N を 1 つ書いてください'). parse returns N (a number). inputHelp: 整数 N を 1 つ (2〜120)。
Presets: 基本の例 (50); N = 100 (100); 小さい (12).
Random: N random 30..120.
The values v in decreasing order: N, floor(N/2), floor(N/3), ..., 1 (without repetition). S is a map from v to the count.
Views: table 'S(v)' (head = the values v in decreasing order; rows: 'はじめ' with v - 1, then one row per prime p named `p = ${p}` that starts as a copy of the row before and is updated; in an update step the updated cell of the last row 'active', the cell floor(v/p) and the cell p-1 of the last row 'range' (p - 1 = 1 is the last column for p = 2); cells with v < p'^2, where p' is the next number to examine, are 'done' in the last row; in the last step all cells of the last row 'done'); table '消した数' (head ['p', 'v', '⌊v / p⌋', '消える個数'], the last updates of the current prime, one row each named by 1, 2, ...; empty between primes); list '見つけた素数'.
Steps: first at [init] `v の候補は ${number} 個。最初は、2〜v を全部残して S(v) = v − 1。`; per p = 2, 3, ... while p * p <= N: if p is prime (S(p) > S(p - 1) in the current row): at [prime] `S(${p}) > S(${p - 1}) なので、${p} は素数。`, then per v >= p * p in decreasing order at [update] `S(${v}) から S(${floor(v/p)}) − S(${p - 1}) = ${d} を引いて ${value}。`; otherwise at [skip] `S(${p}) = S(${p - 1}) なので、${p} は素数ではない。何もしない。`; last at [end] `√${N} まで終わった。${N} 以下の素数は ${S(N)} 個。`
Note that p <= √N always is one of the values v.
Result: S(N).

## 愚直解
input: the number N. Count the primes up to N by trial division. Result: the count.
