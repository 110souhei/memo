title: 整数の K 乗根
lead: x を K 乗しても A を超えない最大の整数 x を、二分探索で求める。小数の計算に頼らないので、誤差がない。
source: Math/kth-root.hpp
complexity: O(K log A) (べき乗を 2 乗のくり返しで求めれば O(log K log A))

## 定義
整数 A と K について、x^K ≤ A となる最大の整数 x (⌊A^(1/K)⌋) を求める。

小数の関数 pow(A, 1.0 / K) を使うと、誤差のせいで答えが 1 ずれることがある。たとえば 64 の 3 乗根が 3.9999… になり、切り捨てると 3 になってしまう。

x^K は x について増えていくので、「x^K ≤ A か」は、ある x を境に、はい から いいえ に変わる。この境目を二分探索で探せば、整数の計算だけで正確に求まる。途中の積が A を超えたら、そこで計算を打ち切れば桁あふれもしない。

ライブラリは、小数で求めた近い値から始めて、正しくなるまで 1 ずつ直す方法を使う。確かめ方は同じである。

## 疑似コード
init|lo = 0 (必ず条件を満たす)、hi = 大きい値 (必ず満たさない)
mid|hi − lo > 1 の間: x = (lo + hi) / 2 について、x^K を掛け算で求める
ok|  x^K ≤ A なら lo = x
ng|  x^K > A なら hi = x
end|lo が答え

## 用語
⌊y⌋: y 以下の最大の整数。

## 凡例
cell cur: いま調べる x
cell done: 条件を満たすとわかった x
cell off: 大きすぎるとわかった x

## 問題
- [Library Checker - Kth Root (Integer)](https://judge.yosupo.jp/problem/kth_root_integer) そのまま解ける
- [ABC400 C - 2^a b^2](https://atcoder.jp/contests/abc400/tasks/abc400_c) 平方根を正確に求める
- [ABC361 F - x = a^b](https://atcoder.jp/contests/abc361/tasks/abc361_f) べき乗で書ける数を、K 乗根で数える

## 実装
Input text: one line "A K" (1 <= A <= 10^9, 2 <= K <= 9, and 24^K > A). Write the parser yourself with Viz.fail: 「A K」を 1 行に書いてください (A は 1〜1000000000、K は 2〜9) / 答えが 23 以下になるように、A を 24 の K 乗より小さくしてください. parse returns { A, K }. inputHelp: 「A K」を 1 行に (K は 2〜9。A は 10 億までで、24 の K 乗より小さい数)。
Presets: 基本の例 (500 2); ちょうど 3 乗 (4913 3); 1 だけ足りない (9999 4); K が大きい (1000000 7).
Random: K random 2..5, A random 10..24^K - 1 (at most 10^9).
lo = 0, hi = 24.
Views: table 'x と x^K' (head = x = 0..24, rows 'x^K' (null until it is computed; the exact value if x^K <= A, otherwise the text '超' ; the cell x = 0 shows 0 from the start) and '条件' ('○' for every x <= lo, '×' for every x >= hi, null between); in both rows the cells x <= lo 'done', x >= hi 'off', the x tested in this step 'cur' (added)); table '区間' (head ['lo', 'hi', 'x'], one row per test named `${i} 回目` with the values of lo and hi before the test); list '計算' (the partial products of this test: x, x^2, ... until the K-th power or the first value above A; empty in the first and the last step).
Steps: first at [init] `lo = 0 は条件を満たす。hi = 24 は 24^${K} が ${A} より大きいので満たさない。`; per test (after the update of lo or hi) at [mid, ok] `${x}^${K} = ${value} は ${A} 以下。lo = ${x}。` or at [mid, ng] `${x} を ${j} 回掛けると ${value} になり、${A} を超える。hi = ${x}。` (j = the number of factors when the product exceeds A); last at [end] `${A} の ${K} 乗根を切り捨てると ${lo}。`
Result: lo.

## 愚直解
input: { A, K }. Try x = 0, 1, 2, ... with BigInt powers while x^K <= A. Result: the last such x as a Number.
