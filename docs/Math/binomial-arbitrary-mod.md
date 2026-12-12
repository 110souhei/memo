# 二項係数 (任意の mod)

コード: [`Math/binomial-arbitrary-mod.hpp`](../../Math/binomial-arbitrary-mod.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Binomial Coefficient](https://judge.yosupo.jp/problem/binomial_coefficient) (そのまま。m <= 10^6、n <= 10^18)
- [ ] [ARC012 D - Don't worry. Be Together](https://atcoder.jp/contests/arc012/tasks/arc012_4) (mod が 10^9 程度の任意の値。座標を 45 度回すと 1 人につき二項係数 2 つの積になる。`BinomialArbitraryMod b(modulo, T)`)

## 説明

素数とは限らない m を法とする二項係数 C(n, k) を、n, k が 10^18 まで求める。

m を素因数分解し、素数冪 p^q ごとに求めて中国剰余定理で合わせる。n! から p の倍数の因子を除いた積は、n 以下で p の倍数でない数の積 (mod p^q で周期 p^q) を n, n/p, n/p^2, ... について掛けたものになるので、p^q 個の表だけで計算できる。C(n, k) が p で割れる回数は、p 進数で k + (n-k) を足すときの繰り上がりの回数 (Granville の定理)。

似たライブラリとの使い分け:

- mod が素数で n < mod: 普通の階乗の表 (`Math/binomial.hpp`)。1 回 O(1)
- mod が小さい素数で n がそれ以上: `Math/lucas.hpp`。1 回 O(log_p n)
- mod が素数とは限らない: これ

## 使い方

- `BinomialArbitraryMod b(m)`: m >= 1。前計算 O(√m + Σ p^q) (m の素因数分解に出てくる素数冪の和)
- `BinomialArbitraryMod b(m, max_n)`: n <= max_n でしか使わないとき。表の大きさが素数冪ごとに min(p^q, max_n + 1) になり、m が int の範囲で大きくても使える
- `b.C(n, k)`: C(n, k) mod m。k < 0 や k > n なら 0。m = 1 なら常に 0。O(Σ log_p n)

## 注意

- `max_n` を渡さないときは、m に含まれる最大の素数冪の大きさの `int` の表を 2 本持つ。m が 10^7 程度の素数なら 80 MB。
- `max_n` を渡したら n <= max_n で呼ぶ (表の範囲外を読む)。
- 手元で n が 10^18 付近、クエリ 2 × 10^5 回のとき、前計算とクエリを合わせて m = 999983 (素数) で 0.03 秒、m = 2^19、10^6、510510、720720 で 0.3 秒ほど (途中で 0 と決まって打ち切れることがない入力)。m = 9999991 (素数) の前計算は 0.17 秒。

## テスト

[`test/binomial-arbitrary-mod/`](../../test/binomial-arbitrary-mod/) にジェネレータ・解答・愚直解がある。愚直解は n <= 200 でパスカルの三角形 (mod m)、n <= 10^5 で C(n, k) の素因数分解、n <= 10^18 で min(k, n-k) <= 100 なら分子と分母の約分で求める。それより大きいときは、解答側で C(n, k) = C(n-1, k-1) + C(n-1, k) と C(n, k) = C(n, n-k) を確かめる。m は 1、素数、素数冪 (2, 4, 8, ..., 2^19 など)、合成数のほか、`max_n` を渡すときは int の上限近くまで。k < 0 や k > n も含む。
