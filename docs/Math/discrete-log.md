# 離散対数 (Baby-step Giant-step)

コード: [`Math/discrete-log.hpp`](../../Math/discrete-log.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Discrete Logarithm](https://judge.yosupo.jp/problem/discrete_logarithm_mod) (そのまま)
- [ ] [ABC270 G - Sequence in mod P](https://atcoder.jp/contests/abc270/tasks/abc270_g) (漸化式を a^k ≡ c の形に直して `discrete_log`)
- [ ] [ABC222 G - 222](https://atcoder.jp/contests/abc222/tasks/abc222_g) (10^k ≡ 1 (mod 9K/gcd) の最小の k >= 1)

## 説明

x^k ≡ y (mod m) となる最小の k >= 0 を、k = n p - q (n ≈ √m) と分けて半分全列挙する (Baby-step Giant-step)。O(√m)。x と m が互いに素でなくても、gcd で両辺を割ってから求める。

## 使い方

- `discrete_log(x, y, m)`: x^k ≡ y (mod m) となる最小の k >= 0。なければ -1。0^0 = 1 とみなす。m = 1 なら 0

## 注意

- 途中で m 未満どうしの積をとるので、m は 3 × 10^9 程度まで。
- m ≈ 10^9 の 100 回で 0.14 秒 (手元)。`unordered_map` を使うので、ハックのある場では値の偏りに注意。
- 「k >= 1 で最小」が欲しいとき (位数など) は、x と m が互いに素なら、y に x の逆元を掛けてから求めて 1 を足す。

## テスト

[`test/discrete-log/`](../../test/discrete-log/) にジェネレータ・解答・愚直解がある。愚直解は k = 0 から m まで順に試す。m = 1 や 2 の冪 (x と互いに素でない) を含む。
