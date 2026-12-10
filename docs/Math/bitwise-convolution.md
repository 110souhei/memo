# ビット演算の畳み込み (ゼータ・メビウス変換、アダマール変換)

コード: [`Math/bitwise-convolution.hpp`](../../Math/bitwise-convolution.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Bitwise And Convolution](https://judge.yosupo.jp/problem/bitwise_and_convolution) (`and_convolution`)
- [ ] [Library Checker - Bitwise Xor Convolution](https://judge.yosupo.jp/problem/bitwise_xor_convolution) (`xor_convolution`)
- [ ] [Library Checker - Subset Convolution](https://judge.yosupo.jp/problem/subset_convolution) (`subset_convolution`)
- [ ] [ABC212 H - Nim Counting](https://atcoder.jp/contests/abc212/tasks/abc212_h) (`walsh_hadamard` してから各点で等比数列の和)
- [ ] [ABC367 G - Sum of (XOR^K or 0)](https://atcoder.jp/contests/abc367/tasks/abc367_g) (`walsh_hadamard` で各成分を求める)

## 説明

添字を集合 (ビット列) とみて、部分集合・上位集合の和をとる変換 (ゼータ変換) と、その逆 (メビウス変換)、xor のためのアダマール変換をその場で O(N log N) で行う。変換後の各点の積を戻すと and / or / xor の畳み込みになる。部分集合の大きさごとに分けて変換すると、互いに素な集合どうしの畳み込み (subset convolution) を O(N log^2 N) で求められる。

## 使い方

型 `T` は `+= -= *=` と、`walsh_hadamard` の逆変換で `/=` が使えること (`long long` なら割り切れる、modint なら逆元)。サイズはすべて 2 の冪 N。

- `subset_zeta(f)` / `subset_mobius(f)`: f[S] ← Σ_{T ⊆ S} f[T] とその逆
- `superset_zeta(f)` / `superset_mobius(f)`: f[S] ← Σ_{T ⊇ S} f[T] とその逆
- `walsh_hadamard(f, inverse = false)`: アダマール変換。`inverse` なら最後に N で割る
- `and_convolution(a, b)`, `or_convolution(a, b)`, `xor_convolution(a, b)`: c[k] = Σ_{i op j = k} a[i] b[j]。O(N log N)
- `subset_convolution(a, b)`: c[S] = Σ_{T ⊆ S} a[T] b[S \ T]。O(N log^2 N)

## 注意

- a と b のサイズは同じであること。
- `subset_convolution` は (log N + 1) × N の配列を 2 つ持つ。N = 2^20 の modint で 0.8 秒、約 180 MB (手元)。
- ゼータ変換は `+=` で書いている。max などで集めたいとき (ARC100 E など) は書き換える。

## テスト

[`test/bitwise-convolution/`](../../test/bitwise-convolution/) にジェネレータ・解答・愚直解がある。負の値を含む `long long` で、愚直解は全ての組 (i, j) を足し込む。解答側では、各変換を逆変換で戻すと元に戻るかも確かめる。N = 1 を含む。
