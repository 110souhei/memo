title: オイラー関数の和
lead: φ(1) + φ(2) + … + φ(N) を、全部の φ を求めずに計算する。「商が同じところ」をまとめるのが鍵になる。
source: Math/totient-sum.hpp
complexity: O(N^(2/3))

## 定義
φ(n) は、1〜n のうち n と互いに素な整数の個数。その和 Φ(N) = φ(1) + … + φ(N) を求める。N が 10^10 くらいだと、φ を 1 つずつ求めていては間に合わない。

1 ≤ a ≤ b ≤ n の組 (a, b) を、最大公約数 i で分ける。最大公約数が i の組は、両方を i で割ると、互いに素な組で b が n / i 以下のものになり、その個数は Φ(⌊n / i⌋) である。組は全部で n (n + 1) / 2 個あるので、Σ Φ(⌊n / i⌋) = n (n + 1) / 2 となる。i = 1 の項を残して移項すると、Φ(n) = n (n + 1) / 2 − Σ (i ≥ 2) Φ(⌊n / i⌋) になる。

⌊n / i⌋ の値は約 2√n 種類しかないので、同じ値になる i をまとめて計算する。出てくる値は、どれも ⌊N / j⌋ の形になるので、覚えておけば 1 回ずつで済む。小さい n の分をふるいで先に求めておくと、O(N^(2/3)) になる。

## 疑似コード
sieve|K 以下の φ をふるいで求め、その和 Φ(1), ..., Φ(K) を表にする
start|K より大きい ⌊N / j⌋ を、小さい順に n とする:
all|  Φ(n) = n (n + 1) / 2 から始める
group|  ⌊n / i⌋ が同じ値 v になる i の範囲ごとに、(個数) × Φ(v) を引く
end|Φ(N) が答え

## 用語
⌊y⌋: y 以下の最大の整数。
互いに素: 最大公約数が 1 であること。

## 凡例
cell active: いま求めている Φ(n)
cell range: いま引く Φ(v)
cell done: 求まった Φ

## 問題
- [Library Checker - Sum of Totient Function](https://judge.yosupo.jp/problem/sum_of_totient_function) そのまま解ける
- [ABC239 Ex - Dice Product 2](https://atcoder.jp/contests/abc239/tasks/abc239_h) ⌊N / i⌋ が同じところをまとめて覚える考え方が同じ

## 実装
Input text: one line with the integer N (1 <= N <= 200). Write the parser yourself with Viz.fail('1〜200 の整数 N を 1 つ書いてください'). parse returns N (a number). inputHelp: 整数 N を 1 つ (1〜200)。
Presets: 基本の例 (50); N = 100 (100); 大きめ (200); ふるいだけで終わる (8).
Random: N random 30..200.
K = min(N, 12). The large values: all different floor(N / j) > K in increasing order.
Views: table '小さい n (ふるい)' (head 1..K, rows 'φ(n)' and 'Φ(n)'; the cell Φ(v) used in a group step 'range'; the others 'done'); table '大きい n' (head = the large values, rows 'n (n + 1) / 2' and 'Φ(n)' (the current partial value while it is computed, null before); the current cell 'active', finished ones 'done', a finished one that is used in a group step 'range'); table '引いたもの' (head ['i', '⌊n / i⌋', '個数', '引く数'], one row per group of the current n named 1, 2, ...; i as `${l}〜${r}` or `${l}`; emptied when the next n starts; the newest row 'active').
If there are no large values the second table has no columns: leave that view and the third one out.
Steps: first at [sieve] `${K} 以下の φ とその和を、ふるいで求める。`; per large n at [start, all] `Φ(${n}) を求める。組は全部で ${n} × ${n + 1} / 2 = ${total} 個。`; per group (l from 2, v = floor(n / l), r = floor(n / v)) at [group] `i = ${l or l〜r} では商が ${v}。${r - l + 1} × Φ(${v}) = ${product} を引く。`; last at [end] `Φ(${N}) = ${value}。`
Result: Φ(N).

## 愚直解
input: the number N. Count for every b = 1..N the numbers a = 1..b with gcd(a, b) = 1 with Euclid's algorithm. Result: the total count.
