title: 畳み込み (数論変換)
lead: 多項式を 2^k 個の点での値に直し、値どうしを掛けて、多項式に戻す。値への変換は、偶数番と奇数番に分けて O(N log N) でできる。
source: Math/convolution.hpp
complexity: O(N log N)

## 定義
数列 a, b の畳み込み c[k] = Σ_{i + j = k} a[i] × b[j] を求める。多項式 A(x) = Σ a[i] x^i と B(x) の積の係数と同じ。定義どおりに計算すると O(N^2) かかる。

積の次数より大きい 2 のべき乗 L をとり、1 の原始 L 乗根 ω (L 乗して初めて 1 になる数) を使って、A と B の x = ω^0, ω^1, ..., ω^(L−1) での値を求める。値どうしを掛ければ、積の多項式の値になる。値から係数に戻す変換も、ω の代わりに ω の逆数を使い、最後に L で割るだけで、同じ計算になる。

値を求めるところは、A(x) = (偶数番の項) + x × (奇数番の項) と分けると、半分の長さの変換 2 つになる。下の段から順に、2 個組、4 個組、… とまとめていく。1 つの組では、u と w × v から u + w v と u − w v を作る (バタフライ演算)。

実数の代わりに、素数 p で割った余りで計算するので誤差が出ない。p − 1 が L の倍数なら ω がある。競技プログラミングでは p = 998244353 をよく使う。このページでは p = 97、L = 8、ω = 64 とする。

## 疑似コード
pad|a, b の後ろに 0 を足して、長さ L にそろえる
rev|添字の 2 進表記を逆にした順に並べ替える
fly|段 len = 2, 4, ..., L: 組ごとに (u, v) → (u + w v, u − w v)。w は 1 の len 乗根のべき乗
mul|値どうしを掛ける: C[i] = A[i] × B[i]
inv|w を逆数にして同じ変換をし、L で割ると c になる

## 用語
1 の原始 L 乗根: L 乗して初めて 1 になる数。
バタフライ演算: 2 つの数 u, v から u + w v と u − w v を作る計算。

## 凡例
cell active: いま計算した値
cell range: 計算に使った値
cell done: 答え

## 問題
- [Library Checker - Convolution](https://judge.yosupo.jp/problem/convolution_mod) そのまま解ける (p = 998244353)
- [ATC001 C - 高速フーリエ変換](https://atcoder.jp/contests/atc001/tasks/fft_c) 主菜と副菜の値段の和ごとに、組の個数を数える
- [ABC392 G - Fine Triplets](https://atcoder.jp/contests/abc392/tasks/abc392_g) 集合を 01 の列にして自分自身と畳み込む

## 実装
Input text: exactly 2 lines: a and b, each 1..5 integers 0..4, with a.length + b.length - 1 <= 8. Write the parser yourself with Viz.fail: 数列を 2 行に書いてください / 1 行に 0〜4 の整数を 1〜5 個書いてください / 長さの合計は 9 以下にしてください. parse returns { a, b }. inputHelp: 1 行目に数列 a、2 行目に数列 b (0〜4 の整数を 1〜5 個、長さの合計は 9 以下)。
Presets: 基本の例 (1 2 3 / 4 0 1 2); 1 だけの列 (1 1 1 1 / 1 1 1 1); 長さ 1 (3 / 1 4 2 0 1).
Random: a with 4 values 0..4, b with 5 values 0..4.
p = 97, L = 8, root of order 8: 64 (64^8 = 1, 64^4 = 96 = -1 mod 97); root of order len: wl = 64^(8 / len) mod 97. Forward transform: bit-reversal permutation of 3 bits (0 4 2 6 1 5 3 7), then len = 2, 4, 8: for every block start s and k = 0..len/2-1: w = wl^k, u = x[s + k], v = x[s + k + len/2] * w mod 97, x[s + k] = (u + v) mod 97, x[s + k + len/2] = (u - v + 97) mod 97. Inverse: the same with wl replaced by its modular inverse, then every value times 85 (the inverse of 8 mod 97).
Views: table '計算の表 (mod 97)' (head 0..7; 16 rows, null until computed: 'a', 'a 並べ替え', 'a 2 個組', 'a 4 個組', 'a 8 個組 = A', 'b', 'b 並べ替え', 'b 2 個組', 'b 4 個組', 'b 8 個組 = B', 'C = A × B', 'C 並べ替え', 'C 2 個組', 'C 4 個組', 'C 8 個組', 'c = C / 8'; the cells computed in this step 'active', the cells they were computed from 'range'; in the last step the first a.length + b.length - 1 cells of the row c 'done'); list 'いまの w' (in a fly step the values w of the step; otherwise empty); list '答え c' (empty until the last step, then the a.length + b.length - 1 numbers).
Steps: at [pad] `長さを 8 にそろえる。c の長さは ${a.length + b.length - 1}。` (rows a and b are filled, the b rows below stay null); for a at [rev] `a を、添字の 2 進表記を逆にした順に並べ替える。`; for a per len and per block at [fly] `a の ${len} 個組: ${s}〜${s + len - 1} 番目をまとめる。w は ${w values joined with ', '}。` (4 + 2 + 1 steps; only the cells of this block are filled); for b at [rev] `b も同じように並べ替える。`, then per len one step at [fly] `b の ${len} 個組を全部まとめる。`; at [mul] `同じ場所の値を掛ける。C[0] = ${A[0]} × ${B[0]} = ${C[0]} (mod 97)。`; at [inv, rev] `C を並べ替える。ここからは w の代わりに逆数を使う。`; per len one step at [inv, fly] `C の ${len} 個組を全部まとめる。`; last at [inv] `8 で割る (8 の逆数 85 を掛ける)。c = ${c joined with ', '}。`
Result: the array c of length a.length + b.length - 1 (all values are smaller than 97, so they are the true values).

## 愚直解
input: { a, b }. c[i + j] += a[i] * b[j] for all pairs. Result: c (length a.length + b.length - 1).
