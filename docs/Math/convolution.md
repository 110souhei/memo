# 畳み込み (NTT、任意 mod)

コード: [`Math/convolution.hpp`](../../Math/convolution.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Convolution](https://judge.yosupo.jp/problem/convolution_mod) (`convolution(a, b)`)
- [ ] [Library Checker - Convolution (mod 1,000,000,007)](https://judge.yosupo.jp/problem/convolution_mod_1000000007) (`convolution(a, b, 1000000007)`)
- [ ] [ALPC F - Convolution](https://atcoder.jp/contests/practice2/tasks/practice2_f) (そのまま)
- [ ] [ATC001 C - 高速フーリエ変換](https://atcoder.jp/contests/atc001/tasks/fft_c) (`convolution_ll`)
- [ ] [ABC392 G - Fine Triplets](https://atcoder.jp/contests/abc392/tasks/abc392_g) (集合の指示関数を自分自身と `convolution_ll`)

## 説明

数論変換 (NTT) で 2 つの数列の畳み込み c[k] = Σ a[i] b[k-i] を O((N + M) log(N + M)) で求める。mod が 998244353 以外のときや整数そのものが欲しいときは、3 つの素数 (998244353, 167772161, 469762049) で NTT をして、Garner 法で元の値に戻す。modint に頼らない単体のファイル。

## 使い方

- `convolution(a, b, m = 998244353)`: 畳み込みを mod m で。m は任意 (素数でなくてもよい)。a, b は `vector<long long>` (負や m 以上でもよい)
- `convolution_ll(a, b)`: 整数としての畳み込み。負の値もよい。結果の各項の絶対値が `long long` に収まること
- どちらも、片方が空なら空を返す。短いほうが 32 以下なら愚直に計算する

## 注意

- 任意 mod は、m 未満の値どうしの積の和が P1 P2 P3 ≈ 7.7 × 10^25 未満であることが必要。m が 2^31 程度なら長さ 10^6 でも大丈夫。
- `convolution_ll` は真の値の絶対値が P1 P2 P3 / 2 未満なら正しく戻り、さらに `long long` に収まる必要がある。
- 長さの合計は 2^23 (998244353 の 2 冪の上限) まで。
- 手元で N = M = 5 × 10^5 が、mod 998244353 で 0.07 秒、mod 10^9+7 で 0.22 秒。
- modint 版の FPS (`Math/fps.hpp`) には別に NTT がある。

## テスト

[`test/convolution/`](../../test/convolution/) にジェネレータ・解答・愚直解がある。愚直解は全ての組を `__int128` で足す。mod が 998244353、10^9+7、2、ランダムなもの、整数 (負を含む) を混ぜ、NTT を使う長さ (33 以上) と空の数列を含む。
