title: and / or / xor の畳み込み (ゼータ変換とアダマール変換)
lead: 添字をビットの集合とみて、部分集合の和をとる変換 (ゼータ変換) をすると、or の畳み込みが各点の積になる。and と xor も同じ形の変換でできる。
source: Math/bitwise-convolution.hpp
complexity: O(N log N) (N = 2^n)

## 定義
長さ 2^n の数列 f, g について、h[k] = Σ_{i op j = k} f[i] g[j] (op は and, or, xor) を求める。そのまま計算すると O(4^n)。

or の場合、F[S] = Σ_{T ⊆ S} f[T] (部分集合の和、ゼータ変換) とすると、H[S] = F[S] G[S] が成り立つ (i | j ⊆ S は、i ⊆ S かつ j ⊆ S と同じなので)。ゼータ変換は 1 ビットずつ「そのビットが 1 の添字に、0 にした添字の値を足す」ことで O(n 2^n)。逆の変換 (メビウス変換) は足すかわりに引く。and は上位集合の和で同じことをする。xor はアダマール変換 (ビットごとに組 (x, y) を (x + y, x − y) にする) で積になり、逆変換は同じ操作のあと 2^n で割る。

## 疑似コード
trans|f と g を変換する: ビット b ごとに、b 桁目だけが違う添字の組を処理する
mul|各添字で掛ける: H[S] = F[S] × G[S]
inv|H を逆変換する: ビット b ごとに、変換と逆の操作をする
end|H が畳み込みの結果

## 用語
ゼータ変換: 各集合 S について、S の部分集合 (または上位集合) にわたる和をとる変換。

## 凡例
cell active: 書き換えた値
cell range: 組になった相手

## 問題
- [Library Checker - Bitwise And Convolution](https://judge.yosupo.jp/problem/bitwise_and_convolution) and の畳み込み
- [Library Checker - Bitwise Xor Convolution](https://judge.yosupo.jp/problem/bitwise_xor_convolution) xor の畳み込み
- [ABC212 H - Nim Counting](https://atcoder.jp/contests/abc212/tasks/abc212_h) xor の畳み込みのべき乗を使う

## 実装
Input text: line 1 the operation (and / or / xor), line 2 f, line 3 g, both of the same length 2, 4 or 8, values 0..9. Write the parser yourself with Viz.fail: 1 行目は and、or、xor のどれかにしてください / 2 行目に f、3 行目に g を書いてください / f と g は同じ長さ (2, 4, 8 のどれか) にしてください / 値は 0〜9 にしてください. parse returns { op, f, g }. inputHelp: 1 行目に演算 (and、or、xor)、2 行目に f、3 行目に g (長さ 2, 4, 8、0〜9)。
Presets: 基本の例 (or / 1 2 0 3 / 2 1 1 0); xor (xor / 1 0 2 1 3 0 1 2 / 0 1 1 0 2 0 0 1); and (and / 3 1 4 1 / 5 9 2 6).
Random: op at random, length 4 or 8, values 0..5.
Transform per bit b = 0..n-1, for every pair (i, j = i + 2^b) with bit b of i equal to 0: or: f[j] += f[i]; and: f[i] += f[j]; xor: (f[i], f[j]) = (f[i] + f[j], f[i] - f[j]). Inverse on h per bit: or: h[j] -= h[i]; and: h[i] -= h[j]; xor: the same as forward, and after the last bit divide every value by 2^n.
Views: table '配列 (添字は 2 進数)' (head = the indices as n-digit binary strings; rows f, g, h (h null until the mul step); in a trans step the written cells 'active' and their partners 'range' in rows f and g; in an inv step the same in row h); list '演算' (one item: op).
Steps: first at [] `f と g の ${op} の畳み込みを求める。`; per bit at [trans]: or `ビット ${b}: ${b} 桁目が 1 の添字に、そこを 0 にした添字の値を足す (f と g の両方)。`, and `ビット ${b}: ${b} 桁目が 0 の添字に、そこを 1 にした添字の値を足す (f と g の両方)。`, xor `ビット ${b}: ${b} 桁目だけが違う組 (x, y) を (x + y, x − y) にする (f と g の両方)。`; at [mul] `各添字で掛ける: h = ${values joined with ' '}。`; per bit at [inv]: or `逆変換 ビット ${b}: ${b} 桁目が 1 の添字から、そこを 0 にした添字の値を引く。`, and `逆変換 ビット ${b}: ${b} 桁目が 0 の添字から、そこを 1 にした添字の値を引く。`, xor `逆変換 ビット ${b}: 組 (x, y) を (x + y, x − y) にする。`; for xor after the last bit at [inv] `${2^n} で割る。`; last at [end] `h = ${values joined with ' '} が ${op} の畳み込み。`
Result: h.

## 愚直解
input: { op, f, g }. h[i op j] += f[i] * g[j] for all i, j (op: & for and, | for or, ^ for xor). Result: h.
