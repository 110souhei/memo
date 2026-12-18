title: GCD 畳み込み
lead: 「d の倍数の添字の和」に直すと、gcd の畳み込みは同じ場所どうしの掛け算になる。変換も逆変換も、素数ごとに値を移すだけ。
source: Math/gcd-convolution.hpp
complexity: O(N log log N)

## 定義
添字 1〜N の数列 a, b について、c[k] = Σ_{gcd(i, j) = k} a[i] × b[j] を求める。

A[d] = (添字が d の倍数の a の和) とする (約数・倍数のゼータ変換)。B も同じように作る。i と j がどちらも d の倍数であることは、gcd(i, j) が d の倍数であることと同じなので、A[d] × B[d] は「gcd が d の倍数の組の和」になり、c を同じように変換した C[d] に等しい。C から c に戻せば答えになる。

変換は素数ごとに行う。素数 q について、i を N/q から 1 へ下げながら a[i] に a[i q] を足す。全部の素数で済ませると、倍数全体の和になる。戻すときは、i を 1 から上げながら a[i] から a[i q] を引く (メビウス変換)。エラトステネスの篩と同じ手間で済む。

添字を「約数が下、倍数が上」の図に並べると、素数 q の段では、q 倍の関係の矢印に沿って値が流れる。

## 疑似コード
zeta|a を変換する: 素数 q ごとに、i = N/q, ..., 1 の順で a[i] += a[i q]
zetab|b も同じように変換する
mul|同じ場所どうしを掛ける: C[d] = A[d] × B[d]
mobius|C を戻す: 素数 q ごとに、i = 1, ..., N/q の順で C[i] −= C[i q]
end|C[k] が、gcd が k になる組の和

## 用語
ゼータ変換: 各 d について、d の倍数 (または約数) 全部の和を求める変換。
メビウス変換: ゼータ変換の逆の変換。

## 凡例
node active: いま値が変わった添字
node range: 値を渡した添字 (i × q)
node done: 答え
edge now: いまの素数の矢印
cell active: いま変わった値

## 問題
- [Library Checker - Gcd Convolution](https://judge.yosupo.jp/problem/gcd_convolution) そのまま解ける
- [Library Checker - Lcm Convolution](https://judge.yosupo.jp/problem/lcm_convolution) 倍数の和の代わりに、約数の和を使う
- [ABC162 E - Sum of gcd of Tuples (Hard)](https://atcoder.jp/contests/abc162/tasks/abc162_e) 「全部が d の倍数の組の個数」から戻すと、gcd がちょうど d の個数になる
- [AGC038 C - LCMs](https://atcoder.jp/contests/agc038/tasks/agc038_c) gcd ごとの積の和を求めて、gcd で割る

## 実装
Input text: exactly 2 lines: a and b with the same length N (2..12), integers 0..5. Write the parser yourself with Viz.fail: 数列を 2 行に書いてください / 1 行に 0〜5 の整数を 2〜12 個書いてください / a と b は同じ長さにしてください. parse returns { a, b } (index 0 of the arrays = the subscript 1). inputHelp: 1 行目に a[1]〜a[N]、2 行目に b[1]〜b[N] (0〜5 の整数、2〜12 個)。
Presets: 基本の例 (1 2 0 3 1 2 / 2 0 1 1 0 3); 全部 1 (1 1 1 1 1 1 1 1 1 1 1 1 / 1 1 1 1 1 1 1 1 1 1 1 1); 1 か所だけ (0 0 0 0 0 1 0 0 / 0 0 0 1 0 0 0 0).
Random: N = 10, values 0..3.
The primes q <= N in ascending order.
Views: graph '約数と倍数' (directed; one node per subscript i = 1..N, node index i - 1, label = i, sub = the current value of the array that is transformed in this step (a in zeta steps, b in the zetab step, C in the mul, mobius and end steps); pos of i: the row by the number om of prime factors of i with multiplicity (om = 0: y = 380, om = 1: y = 270, om = 2: y = 160, om = 3: y = 50), within a row the numbers in ascending order at x = 720 * (position + 1) / (count + 1); an edge from i * q to i for every prime q with i * q <= N, without labels; in a step for the prime q the edges of q 'now'; the nodes i with i * q <= N 'active'; the nodes that are only a source (i * q that is not itself a target) 'range'; in the zetab and the mul step no edge is marked; in the end step all nodes 'done'). The nodes carry `pos` themselves (the presets have no pos); table '計算の表' (head 1..N, rows a, b, A, B, C = A × B, c: rows a and b from the start, A from the first zeta step on (the current values), B from the zetab step on, C from the mul step on, c from the first mobius step on (the current values); null before; the cells changed in this step 'active').
Steps: first at [] `a の添字と b の添字の gcd ごとに、積の和を求める。` (sub = the values of a); per prime at [zeta] `素数 ${q}: 添字 ${floor(N / q), ..., 1 joined with ', '} の順に、${q} 倍の添字の値を足す。`; at [zetab] `b も同じように、倍数の和 B に直す。`; at [mul] `同じ場所どうしを掛ける。C[1] = ${A1} × ${B1} = ${C1}。`; per prime at [mobius] `素数 ${q}: 添字 ${1, ..., floor(N / q) joined with ', '} の順に、${q} 倍の添字の値を引く。`; last at [end] `gcd ごとの和は ${c joined with ', '}。`
Result: the array c (index 0 = the subscript 1).

## 愚直解
input: { a, b } (index 0 = the subscript 1). For all pairs i, j in 1..N add a[i-1] * b[j-1] to c[gcd(i, j) - 1] (Euclid). Result: c.
