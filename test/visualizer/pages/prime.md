title: 素数の列挙 (エラトステネスの篩)
lead: 小さい素数から順に、その倍数を消していく。最後まで消えずに残った数が素数である。
source: Math/prime.hpp
complexity: O(N log log N)

## 定義
1 と自分自身でしか割り切れない 2 以上の整数を素数という。エラトステネスの篩 (ふるい) は、N 以下の素数を全部見つける方法である。

2 から順に見ていき、消えていない数 p は素数なので残し、p の倍数を全部消す。p より小さい数との積 2p, 3p, ... は、もっと小さい素数の倍数としてすでに消えているので、p × p から始めればよい。p × p が N を超えたら、残っている数は全部素数である。

## 疑似コード
init|2 から N までの全部の数に、素数の印をつける
loop|p = 2, 3, 4, ... の順に (p × p ≦ N):
skip|    p の印が消えていれば: 次の p へ
mark|    p は素数。m = p×p, p×p + p, ... の印を消す
end|印が残っている数が素数

## 用語
合成数: 1 より大きく、素数でない整数。必ず √N 以下の素因数を持つ。
調和級数: 全部の p で N / p を足すと N log N になる。素数の p だけなら N log log N で済む。

## 凡例
cell cur: いま見ている p
cell active: いま消した数
cell off: 消えた数 (素数でない)
cell done: 素数

## 問題
- [Library Checker - Enumerate Primes](https://judge.yosupo.jp/problem/enumerate_primes) 大きい N (メモリの節約がいる)
- [ABC170 D - Not Divisible](https://atcoder.jp/contests/abc170/tasks/abc170_d) 倍数に印をつける考え方を使う
- [ABC177 E - Coprime](https://atcoder.jp/contests/abc177/tasks/abc177_e) 素因数を調べる
- [AOJ ALDS1_1_C - Prime Numbers](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_1_C) 素数の個数

## 実装
Input: one integer N, 2 <= N <= 120, else Viz.fail('2〜120 の整数を 1 つ書いてください'). parse returns the number. inputHelp: 整数 N を 1 つ書く (2〜120)。N 以下の素数を全部求める。
Presets: 50 まで (50); 100 まで (100); 120 まで (120).
Random: a random integer 20..120.
Views: main table '2 から N までの数' (no head, rows of 10: row r has the numbers 10r+1..10r+10, name = `${10 * r + 1}〜`; 1 and numbers > N are null; a cell is { v: number, state }: 'off' if crossed out before this step, 'active' if crossed out in this step, 'done' (group 0) if it is known to be prime (p itself after its step, and all remaining numbers at the end), plus 'cur' for p); list '素数' (the primes found so far, state done).
Steps: first at [init] `2 から N までの数を並べる。`; for p = 2, 3, ... while p * p <= N: if crossed out at [loop, skip] `p は消えているので、素数ではない。`; else at [loop, mark] `p は消えていないので素数。p×p = q から p ごとに、c 個の数を消す。` (count only numbers that were not crossed out before; numbers already crossed out stay 'off'); last at [end] `r × r = q は N を超えるので終わり。残った数は全部素数で、c 個ある。` (r is the first p with p * p > N).
Result: the array of the primes.

## 愚直解
input: a number N. Result: the array of all primes up to N, by trial division of every number.
