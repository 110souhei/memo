# 素数 (篩・素因数分解・約数)

コード: [`Math/prime.hpp`](../../Math/prime.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ABC177 E - Coprime](https://atcoder.jp/contests/abc177/tasks/abc177_e) (`Sieve::factorize`)
- [ ] [ABC170 D - Not Divisible](https://atcoder.jp/contests/abc170/tasks/abc170_d) (`divisors`)
- [ ] [Library Checker: Enumerate Primes](https://judge.yosupo.jp/problem/enumerate_primes) (N = 5 * 10^8 なのでメモリが厳しいかもしれない)

## 説明

- `Sieve`: N までの線形篩。各数の最小の素因数を持つので、N 以下の数の素因数分解・約数列挙が速い。
- `is_prime` / `factorize` / `divisors` / `euler_phi`: 1 つの数を O(√n) の試し割りで調べる。long long の範囲で使える。

## 使い方

- `Sieve sv(N)`: N までの篩。O(N)
  - `sv.primes`: N 以下の素数 (昇順)。
  - `sv.is_prime(x)`: x が素数か (0 <= x <= N)。O(1)
  - `sv.factorize(x)`: x の素因数分解 `{素数, 指数}` の列 (素数の昇順)。1 <= x <= N。O(log x)
  - `sv.divisors(x)`: x の約数 (昇順)。O(約数の個数 × log)
- `is_prime(n)`: O(√n)
- `factorize(n)`: `{素数, 指数}` の列 (昇順)。n = 1 なら空。O(√n)
- `divisors(n)`: n の約数 (昇順)。O(√n)
- `euler_phi(n)`: 1 から n までで n と互いに素な数の個数。O(√n)

## 注意

- 篩のメモリは int が N + 1 個と素数の個数。N = 10^7 で 40 MB くらい。
- 試し割りは n = 10^12 で 10^6 回なので、クエリが多いときや 10^18 では遅い (Miller-Rabin と Pollard's rho が要る)。
- 関数名 `factorize` / `divisors` / `is_prime` は、篩のメソッドと同名だが別物。

## テスト

[`test/prime/`](../../test/prime/) にジェネレータ・解答・愚直解がある。篩の版と試し割りの版が一致するかを解答側で確かめ、愚直解 (1 から x まで全部試す) と比べる。篩の素数の個数も素朴な篩と比べる。
