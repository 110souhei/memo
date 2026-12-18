title: 分割数 (オイラーの五角数定理)
lead: n を正の整数の和に分ける方法の数は、五角数だけ前の値を、符号を 2 つずつ変えながら足し引きすると求まる。
source: Math/partition-number.hpp
complexity: O(N√N)

## 定義
正の整数 n を、順番を区別せずに正の整数の和で表す方法の数を分割数 p(n) という。たとえば 4 = 3 + 1 = 2 + 2 = 2 + 1 + 1 = 1 + 1 + 1 + 1 なので p(4) = 5。p(0) = 1 とする。

「1 から順に、使う数を増やす」DP では O(N^2) かかる。オイラーの五角数定理 (1 − x)(1 − x^2)(1 − x^3)… = 1 − x − x^2 + x^5 + x^7 − x^12 − x^15 + … を使うと、もっと速い。左辺の逆数が分割数の母関数 Σ p(n) x^n なので、両辺を比べて次の式になる。

p(n) = p(n − 1) + p(n − 2) − p(n − 5) − p(n − 7) + p(n − 12) + p(n − 15) − …

出てくる 1, 2, 5, 7, 12, 15, … は、i = 1, 2, 3, … に対する i(3i − 1)/2 と i(3i + 1)/2 で、一般五角数という。符号は i が奇数なら +、偶数なら −。n 以下の五角数は O(√n) 個しかない。

## 疑似コード
pent|N 以下の五角数 g = i(3i − 1)/2, i(3i + 1)/2 と、その符号を並べる
init|p(0) = 1
sum|n = 1, 2, ..., N の順に: g ≤ n の五角数について、符号 × p(n − g) を足す
end|p(0), ..., p(N) が求まった

## 用語
五角数: 点を正五角形の形に並べたときの個数 1, 5, 12, 22, …。負の i でも同じ式を使うと、間の 2, 7, 15, … も出る。

## 凡例
cell active: いま求めた p(n)
cell done: 足す項 p(n − g)
cell range: 引く項 p(n − g)
cell cur: いま使う五角数

## 問題
- [Library Checker - Partition Function](https://judge.yosupo.jp/problem/partition_function) そのまま解ける (答えは素数で割った余り)

## 実装
Input text: one integer N (1..25). Write the parser yourself with Viz.fail('1〜25 の整数を 1 つ書いてください'). parse returns the number N. inputHelp: N を 1 つ (1〜25)。p(0)〜p(N) を求める。
Presets: 基本の例 (15); 小さい N (5); 大きい N (25).
Random: a random integer 8..25.
Views: table 'p(n)' (head 0..N (at most 26 columns), row p: null until computed; in the sum step of n: cell n 'active', the cells n - g with sign + 'done', with sign − 'range'); table '五角数' (head = 1, 2, 3, ... for the pentagonal numbers g <= N in ascending order, rows i, g, 符号 ('+' or '−'); the columns with g <= n in the sum step of n 'cur'); list '足し引き' (in the sum step the terms as `+${p}` or `−${p}`; otherwise empty).
Steps: at [pent] `${N} 以下の五角数は ${g joined with ', '}。`; at [init] `p(0) = 1 (何も足さない 1 通り)。`; per n at [sum] `p(${n}) = ${terms with indices, e.g. p(5) + p(4) − p(1)} = ${value}。` (the first term without a sign, the others joined with ' + ' or ' − '); last at [end] `${N} を和で表す方法は ${p(N)} 通り。`
Result: the array p(0), ..., p(N).

## 愚直解
input: the number N. Unbounded knapsack: ways[0] = 1; for part = 1..N: for s = part..N: ways[s] += ways[s - part]. Result: the array ways (length N + 1).
