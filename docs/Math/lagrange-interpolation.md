# ラグランジュ補間

コード: [`Math/lagrange-interpolation.hpp`](../../Math/lagrange-interpolation.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ARC033 D - 見たことのない多項式](https://atcoder.jp/contests/arc033/tasks/arc033_4) (`lagrange_interpolation(A, T)` そのまま。mod 10^9+7)
- [ ] [ABC208 F - Cumulative Sum](https://atcoder.jp/contests/abc208/tasks/abc208_f) (f(n, M) は n の K + M 次多項式。n = 0, ..., K + M での値を累積和で作り、`lagrange_interpolation(y, N)`)
- [ ] [ABC137 F - Polynomial Construction](https://atcoder.jp/contests/abc137/tasks/abc137_f) (x = 0, ..., p - 1 で `polynomial_interpolation`。mod p が実行時に決まる modint が要る)

## 説明

多項式の値から、別の点での値や係数を求める。T は体 (modint など) で、`+ - * /` と、`int` / `long long` からの構築ができること。

- x = 0, 1, ..., n での値から、n 次以下の多項式の任意の x での値を O(n) で求める。「答えが n の多項式になる」ことがわかっている数え上げで、小さい n の答えを DP で作って大きい n に延ばすのに使う。
- 相異なる任意の点 (x_i, y_i) から多項式の係数を O(n^2) で求める。
- Σ_{i=0}^{n-1} i^k を、k + 1 次多項式として k + 2 点から補間して O(k) で求める (i^k は線形篩で素数だけ累乗を計算する)。

## 使い方

- `lagrange_interpolation(y, x)`: `y[i]` = f(i) (i = 0, ..., n、`y.size()` = n + 1) となる n 次以下の多項式 f の f(x)。x は `long long` (負や巨大な値もよい)。y が空なら 0。O(n) (割り算は 1 回)
- `polynomial_interpolation(x, y)`: f(x[i]) = y[i] となる n - 1 次以下の多項式 f の係数 (`res[j]` が X^j の係数、長さ n)。x[i] は相異なること。n = 0 なら空。O(n^2) (割り算は n 回)
- `sum_of_powers<T>(n, k)`: Σ_{i=0}^{n-1} i^k。0^0 = 1 とする (k = 0 なら n)。0 <= n (10^18 までよい)、0 <= k。O(k + π(k) log k)

## 注意

- `lagrange_interpolation` は 1, 2, ..., n の逆元が要る。素体 mod p なら n < p (y の長さ <= p)。`sum_of_powers` は k + 1 < p。
- x は `T(x - i)` (i <= n) として T に渡すので、x - n が `long long` に収まること。
- mod p で x ≡ 0, ..., n だが x 自身は範囲外、という場合も正しく求まる。
- `lagrange_interpolation` は長さ n + 1 の配列を 2 本、`sum_of_powers` はさらに長さ k + 2 の配列を 3 本ほど使う。
- 手元で、mod 998244353 の素体で、`lagrange_interpolation` が n = 10^6 で 0.018 秒、`sum_of_powers` が k = 10^6、n = 10^18 で 0.031 秒、`polynomial_interpolation` が n = 3000 で 0.10 秒。

## テスト

[`test/lagrange-interpolation/`](../../test/lagrange-interpolation/) にジェネレータ・解答・愚直解がある。mod は 998244353 と 10^9+7。愚直解は、1 は差分表から Newton の前進差分公式 Σ C(x, j) Δ^j y_0 で、2 は Vandermonde 行列の連立方程式を掃き出し法で解いて、3 は小さい n なら直接足し、大きい n (k <= 3) は閉じた式で求める。解答側は 2 で求めた多項式が全点を通るかも確かめる。空の入力、点が 1 つ、値が全部同じ・全部 0・低次の多項式の値、x が点の上・負・±10^18 付近・mod p で点に合同、x が 0, ..., n - 1 の並べ替えや負を含む小さい値、n <= k + 2 (補間せずに表から返る範囲とその境目) を含む。
