# 二項係数 mod 小さい素数 (Lucas の定理)

コード: [`Math/lucas.hpp`](../../Math/lucas.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ARC117 C - Tricolor Pyramid](https://atcoder.jp/contests/arc117/tasks/arc117_c) (mod 3 の二項係数 `Lucas(3)`)
- [ ] [Library Checker - Binomial Coefficient (Prime Mod)](https://judge.yosupo.jp/problem/binomial_coefficient_prime_mod) (mod が n 以下になりうるケース)

## 説明

素数 p について、n と k を p 進数で n = Σ n_i p^i、k = Σ k_i p^i と書くと C(n, k) ≡ Π C(n_i, k_i) (mod p) となる (Lucas の定理)。p 未満の階乗を前計算して、n が p 以上 (10^18 まで) でも O(log_p n) で求める。

## 使い方

- `Lucas lu(p)`: p は素数。前計算 O(p)
- `lu.C(n, k)`: C(n, k) mod p。k < 0 や k > n なら 0。O(log_p n)

## 注意

- 表の大きさが p なので、p は 10^7 程度まで。
- 素数の冪や合成数の mod には使えない。
- n < p なら普通の階乗の表 (`Math/binomial.hpp` など) と同じ。

## テスト

[`test/lucas/`](../../test/lucas/) にジェネレータ・解答・愚直解がある。n <= 150 はパスカルの三角形 (mod p) と比べる。n が 10^18 までのときは、解答側で C(n, k) = C(n-1, k-1) + C(n-1, k) と C(n, k) = C(n, n-k) を確かめる。p = 2 を含む。
