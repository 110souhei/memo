# 二項係数 (階乗テーブル)

コード: [`Math/binomial.hpp`](../../Math/binomial.hpp) (要 [`Math/modint.hpp`](../../Math/modint.hpp))

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ABC034 C - 経路](https://atcoder.jp/contests/abc034/tasks/abc034_c)
- [ ] [ABC145 D - Knight](https://atcoder.jp/contests/abc145/tasks/abc145_d)
- [ ] [ABC202 D - aab aba baa](https://atcoder.jp/contests/abc202/tasks/abc202_d) (mod なしの二項係数が要るので、このライブラリは使えないかも)
- [ ] [Library Checker: Binomial Coefficient (Prime Mod)](https://judge.yosupo.jp/problem/binomial_coefficient_prime_mod) (法が入力で決まるので、そのままでは使えない)

## 説明

階乗と階乗の逆元の表を持ち、二項係数などを O(1) で求める。表は必要な大きさまで自動で伸ばす (倍々にする)。

既存の [`Math/factorial.hpp`](../../Math/factorial.hpp) (グローバル配列で階乗を持つ) の modint 版。

## 使い方

- `Binomial<M> bn(n = 0)`: M は `ModInt<p>` (p は素数)。n まで前計算しておく (省略してもよい)。
- `bn.C(n, k)`: 二項係数。範囲外 (n < 0, k < 0, k > n) は 0。
- `bn.P(n, k)`: 順列 n! / (n-k)!。範囲外は 0。
- `bn.H(n, k)`: 重複組合せ (n 種類から k 個)。H(0, 0) = 1。
- `bn.catalan(n)`: カタラン数。
- `bn.fact(n)`, `bn.inv_fact(n)`, `bn.inv(n)` (n >= 1)。
- 表を伸ばすとき以外は O(1)。伸ばすときは O(新しい大きさ)。

## 注意

- 階乗を使うので、n は法 p 未満であること。
- メソッドは表を伸ばすことがあるので const ではない。

## テスト

[`test/binomial/`](../../test/binomial/) にジェネレータ・解答・愚直解がある。法 998244353 と 10^9+7 の両方で、パスカルの三角形と定義どおりの積と比べる。負の引数を含む。
