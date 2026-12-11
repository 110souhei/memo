# GCD 畳み込み・LCM 畳み込み (約数・倍数のゼータ・メビウス変換)

コード: [`Math/gcd-convolution.hpp`](../../Math/gcd-convolution.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Gcd Convolution](https://judge.yosupo.jp/problem/gcd_convolution) (a_1..a_N をサイズ N + 1 の配列に入れて `gcd_convolution`)
- [ ] [Library Checker - Lcm Convolution](https://judge.yosupo.jp/problem/lcm_convolution) (同じく `lcm_convolution`)
- [ ] [ABC162 E - Sum of gcd of Tuples (Hard)](https://atcoder.jp/contests/abc162/tasks/abc162_e) (f[d] = (K / d)^N を `multiple_mobius` すると gcd がちょうど d の個数)
- [ ] [AGC038 C - LCMs](https://atcoder.jp/contests/agc038/tasks/agc038_c) (a[x] = x × (x の個数) を自分自身と `gcd_convolution` し、Σ c[k] / k から対角を引いて 2 で割る)

## 説明

添字を正の整数とみて、倍数の和・約数の和をとる変換 (ゼータ変換) とその逆 (メビウス変換) を、素数 p ごとに添字 i と i p の間で足し引きしてその場で O(N log log N) で行う。倍数のゼータ変換をした後の各点の積を戻すと gcd の畳み込み、約数のゼータ変換をした後の各点の積を戻すと lcm の畳み込みになる。「gcd がちょうど d になる組の数」を「gcd が d の倍数になる組の数」(数えやすい) から出す問題でよく使う。

## 使い方

型 `T` は `+= -= *=` と `T(0)` が使えること (`long long`、modint など)。配列は添字 1..N を使い、サイズは N + 1。添字 0 は変換では触らない (どんな値でもよい)。

- `multiple_zeta(f)` / `multiple_mobius(f)`: f[d] ← Σ_{d | m, m ≤ N} f[m] とその逆。O(N log log N)
- `divisor_zeta(f)` / `divisor_mobius(f)`: f[n] ← Σ_{d | n} f[d] とその逆。O(N log log N)
- `gcd_convolution(a, b)`: c[k] = Σ_{gcd(i, j) = k} a[i] b[j] (1 ≤ i, j ≤ N)。O(N log log N)
- `lcm_convolution(a, b)`: c[k] = Σ_{lcm(i, j) = k} a[i] b[j] (1 ≤ k ≤ N。lcm が N を超える組は捨てる)。O(N log log N)
- 畳み込みはサイズが違えば大きいほうに合わせて 0 を足す。返す配列のサイズも同じで、c[0] = 0。空の配列なら空を返す
- `zeta_primes(n)`: n 以下の素数 (中で使う篩)。変換を呼ぶたびに作り直す

## 注意

- `long long` では、ゼータ変換の後の値どうしの積があふれないこと (gcd 畳み込みなら (Σ |a|) (Σ |b|) 程度、lcm 畳み込みは約数の和どうしの積)。大きければ modint を使う。
- 和を `+=` で書いている。max や min で集めたいときは書き換える。
- 手元で N = 10^6 が、modint (mod 998244353) で gcd・lcm それぞれ 0.016 秒、`long long` で 0.02 秒。

## テスト

[`test/gcd-convolution/`](../../test/gcd-convolution/) にジェネレータ・解答・愚直解がある。負の値を含む `long long` で、愚直解は畳み込みでは全ての組 (i, j) を足し込み、変換では約数・倍数を全部見て試し割りのメビウス関数で足す。解答側では、逆変換で元に戻るか、添字 0 に入れた値が無視されるかも確かめる。N = M = 0、N = 1、a と b の長さが違うもの、同じ値ばかりのものを含む。
