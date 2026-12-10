# 商の列挙 (floor(n / i) の区間)・整数の平方根

コード: [`Math/enumerate-quotients.hpp`](../../Math/enumerate-quotients.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Enumerate Quotients](https://judge.yosupo.jp/problem/enumerate_quotients) (値を昇順に出力するので逆順にする)
- [ ] [ABC230 E - Fraction Floor Sum](https://atcoder.jp/contests/abc230/tasks/abc230_e) (値 × 区間の長さの和)
- [ ] [ABC172 D - Sum of Divisors](https://atcoder.jp/contests/abc172/tasks/abc172_d) (i の倍数の個数 floor(N/i) ごとに i の和をまとめる)

## 説明

floor(n / i) (1 <= i <= n) のとる値は約 2√n 種類しかない。値が同じになる i の区間を O(√n) で順に列挙する。Σ f(floor(n / i)) g(i) の形の和を、g の区間和が求まれば O(√n) で計算できる。

## 使い方

- `enumerate_quotients(n)`: `{値 q, l, r}` の列。l <= i < r の i で floor(n / i) = q。i の昇順 (q の降順)。n = 0 なら空
- `isqrt(n)`: floor(√n) (0 <= n <= 2^63 - 1)

```cpp
long long s = 0;   // Σ_{i=1}^{n} floor(n / i)
for (auto [q, l, r] : enumerate_quotients(n)) s += q * (r - l);
```

## 注意

- `sqrtl` の誤差は `__int128` で補正している。

## テスト

[`test/enumerate-quotients/`](../../test/enumerate-quotients/) にジェネレータ・解答・愚直解がある。愚直解は i を 1 から n まで見て同じ値をまとめる方法と、平方根の二分探索。平方数の前後、10^18 付近、2^63 - 1 付近を含む。
