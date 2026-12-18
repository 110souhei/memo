title: 商の列挙 (floor(N / i) の値ごとの区間)
lead: floor(N / i) がとる値は O(√N) 種類しかない。同じ値になる i はひとつながりの区間になり、その右端は floor(N / floor(N / i)) で求まる。
source: Math/enumerate-quotients.hpp
complexity: O(√N)

## 定義
i = 1, 2, ..., N について q = floor(N / i) を考える。i ≤ √N の i は √N 個しかなく、i > √N なら q < √N なので、q がとる値は合わせて 2√N 個ほどしかない。

さらに、同じ q になる i はひとつながりの区間 [i, j] になり、その右端は j = floor(N / q) である。そこで「i から始め、q と j を求めて区間 [i, j] をまとめ、i ← j + 1」をくり返すと、Σ f(floor(N / i)) のような和を O(√N) 回の計算で求められる。

## 疑似コード
init|i ← 1
val|q ← floor(N / i)
right|    q になる最後の i は j ← floor(N / q)
group|    区間 [i, j] をまとめて 1 つの値 q とする
next|    i ← j + 1 (i ≤ N の間くり返す)
end|値は約 2√N 種類

## 用語
floor(x): x 以下の最大の整数。

## 凡例
bar active: いまの区間
bar done: まとめ終えた区間 (色は交互)
box active: いまの区間と値

## 問題
- [Library Checker - Enumerate Quotients](https://judge.yosupo.jp/problem/enumerate_quotients) floor(N / i) の値を全部出す
- [ABC230 E - Fraction Floor Sum](https://atcoder.jp/contests/abc230/tasks/abc230_e) 値 × 区間の長さの和
- [ABC172 D - Sum of Divisors](https://atcoder.jp/contests/abc172/tasks/abc172_d) 倍数の個数 floor(N / i) ごとにまとめる

## 実装
Input: Viz.parseArray(text, { min: 1, max: 1, lo: 1, hi: 40 }) = [N]. parse returns N. inputHelp: N を 1 つ (1〜40)。
Presets: 20 (20); 36 (36); 7 (7).
Random: N random in 10..40.
Views: bars 'floor(N / i) (i = 1〜N)' (values: for i = 1..N one bar with v = floor(N / i), label = i; the bars of the current block 'active', the bars of finished blocks 'done' with group = block index % 2; boxes: the current block { from: i - 1, to: j - 1, height: q, state: 'active', label: `${q}` }); list '区間' (items `[${i}, ${j}] → ${q}` for the finished blocks); list 'Σ floor(N / i)' (one item: the running sum).
Steps: first at [init] `N = ${N}。i = 1 から始める。`; per block at [val, right, group, next] `i = ${i}: floor(${N} / ${i}) = ${q}。q になる最後の i は floor(${N} / ${q}) = ${j}。i = ${i} から ${j} は全部 ${q}。`; last at [end] `値は ${k} 種類。Σ floor(N / i) = ${sum}。`
Result: { count: number of blocks, sum: Σ floor(N / i) }.

## 愚直解
input: N. Loop i = 1..N, collect the set of floor(N / i) and the sum. Result: { count: set size, sum }.
