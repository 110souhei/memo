# 形式的べき級数 (FPS)

コード: [`Math/fps.hpp`](../../Math/fps.hpp) (要 [`Math/modint.hpp`](../../Math/modint.hpp))

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker: Convolution](https://judge.yosupo.jp/problem/convolution_mod)
- [ ] [Library Checker: Inv of Formal Power Series](https://judge.yosupo.jp/problem/inv_of_formal_power_series)
- [ ] [Library Checker: Log of Formal Power Series](https://judge.yosupo.jp/problem/log_of_formal_power_series)
- [ ] [Library Checker: Exp of Formal Power Series](https://judge.yosupo.jp/problem/exp_of_formal_power_series)
- [ ] [Library Checker: Pow of Formal Power Series](https://judge.yosupo.jp/problem/pow_of_formal_power_series)
- [ ] [Library Checker: Division of Polynomials](https://judge.yosupo.jp/problem/division_of_polynomials)
- [ ] [ACL Practice F - Convolution](https://atcoder.jp/contests/practice2/tasks/practice2_f)
- [ ] [ABC392 G - Fine Triplets](https://atcoder.jp/contests/abc392/tasks/abc392_g) (畳み込み)
- [ ] [ABC300 Ex - Fibonacci: Revisited](https://atcoder.jp/contests/abc300/tasks/abc300_h) (`nth_term`)
- [ ] [ABC345 G - Sugoroku 5](https://atcoder.jp/contests/abc345/tasks/abc345_g) (`pow`)

## 説明

係数を `ModInt` で持つ形式的べき級数 (多項式)。NTT による畳み込みと、それを使った逆元・log・exp・累乗・多項式の割り算、線形漸化式の第 N 項 (Bostan-Mori) ができる。

`vector<M>` を継承しているので、`f[i]`, `f.size()`, `f.resize(n)` などはそのまま使える。

## 使い方

```cpp
using fps = FPS<mint>;   // mint = ModInt<998244353>
fps f = {1, 2, 3}, g(n);
fps h = f * g;           // 畳み込み
```

- `f + g`, `f - g`, `f * g` (畳み込み), `f * c` (定数倍)、それぞれの `+=` など。`-f`
- `f.pre(n)`: 先頭 n 項。足りなければ 0 で埋める。
- `f.diff()`, `f.integral()`: 微分、積分 (定数項 0)。
- `f.inv(n)`: 1/f の先頭 n 項。f[0] != 0。O(n log n)
- `f.log(n)`: log f の先頭 n 項。f[0] == 1。O(n log n)
- `f.exp(n)`: exp f の先頭 n 項。f[0] == 0。O(n log n)
- `f.pow(k, n)`: f^k の先頭 n 項。k >= 0 (10^18 でもよい)。f の先頭が 0 でもよい。O(n log n)
- 上の 4 つは n を省略すると `f.size()`。
- `f.divmod(g)`: 多項式として割った `{商, 余り}`。g の最後の要素 (最高次の係数) は 0 でないこと。余りの長さは `g.size() - 1`、f の方が短ければ `{空, f}`。O(n log n)
- `f.eval(x)`: f(x) の値。O(n)
- `fps::nth_term(P, Q, N)`: P(x)/Q(x) の x^N の係数。Q[0] != 0。O(d log d log N) (d は P, Q の長さ)
  - 線形漸化式 a_i = c_1 a_{i-1} + ... + c_d a_{i-d} の第 N 項: Q = 1 - c_1 x - ... - c_d x^d、P = (a_0, ..., a_{d-1}) と Q の積の先頭 d 項。
- `fps::convolution(a, b)`: 畳み込み。短い方が 32 以下なら愚直に計算する。

## 注意

- 法は NTT ができる素数 (998244353 など、原始根 3 で 2 べきの位数がとれるもの) に限る。任意の法の畳み込みには対応していない。
- 長さ 5 * 10^5 で、手元では inv 0.25 秒、log 0.4 秒、exp 0.8 秒、pow 1.1 秒くらい。
- `size()` は `int` を返すように上書きしている。

## テスト

[`test/fps/`](../../test/fps/) にジェネレータ・解答・愚直解がある。愚直解は O(N^2) の漸化式 (逆元、log、exp)、二分累乗、筆算の割り算、級数の展開で計算する。NTT を通るように長さは 200 まで、累乗の指数は 10^18 まで、先頭が 0 の場合を含む。
