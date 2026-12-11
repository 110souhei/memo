# 素数の個数・和 (Lucy DP)

コード: [`Math/prime-count.hpp`](../../Math/prime-count.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Counting Primes](https://judge.yosupo.jp/problem/counting_primes) (`prime_count(N)`)
- [ ] [ABC383 D - 9 Divisors](https://atcoder.jp/contests/abc383/tasks/abc383_d) (M = floor(√N) として `PrimeCount pc(M)`。p^2 q^2 型は p ≤ √M ごとに `pc(M / p) - pc(p)` を足し、p^8 型は p^4 ≤ M の素数を数える)

## 説明

Lucy DP で、N 以下の素数の個数 π(N) と素数の和を O(N^{3/4} / log N) で求める。途中で floor(N / i) の形の全ての値 v (約 2√N 個) について v 以下の素数の個数・和が求まるので、それを構造体で持っておき、あとから引ける。π(N / p) を素数 p ごとに使う問題 (p q ≤ N となる素数の組を数えるなど) で使う。

## 使い方

- `prime_count(n)`: n 以下の素数の個数 (`long long`)。n ≥ 0
- `prime_sum(n)`: n 以下の素数の和 (`__int128`、正確な値)。n ≥ 0
- `PrimeCount pc(n)`: floor(n / i) の形の全ての v について π(v) を前計算する。`pc(v)` で π(v) を返す。v は floor(n / i) の形 (1 ≤ i ≤ n) か floor(√n) 以下 (0 も可) であること。O(1)
- `PrimeSum ps(n)`: 同じく v 以下の素数の和。`ps(v)` は `__int128`
- `pc.lo[v]` (0 ≤ v ≤ `pc.sq`) が π(v)、`pc.hi[i]` (1 ≤ i ≤ `pc.sq`) が π(floor(n / i))。`pc.sq` は floor(√n)
- 中身は `LucyDP<T, K>` (素数 p の p^K の和、K = 0 か 1) で、`PrimeCount = LucyDP<long long, 0>`、`PrimeSum = LucyDP<__int128, 1>`

## 注意

- 素数の和は `__int128` で正確に持つ。N = 10^11 で約 2 × 10^20 (`long long` に収まらない)、途中の値は N^2 / 2 程度で、N ≤ 10^18 まで `__int128` に収まる。mod が欲しいときは結果に `% mod` をとる。出力するときは `__int128` を文字列にする関数が要る。
- floor(√n) より大きく floor(n / i) の形でない v を `pc(v)` に渡すと、v 以上で最小の floor(n / i) での値が返る (π(v) とは限らない)。
- 手元 (`-O2`) で N = 10^11 が個数 0.14 秒、和 0.21 秒。N = 10^12 は個数 0.84 秒、和 1.2 秒。メモリは N = 10^11 で個数 5 MB、和 10 MB 程度。
- π(10^11) = 4118054813、10^11 以下の素数の和 201467077743744681014 (OEIS A046731) と合うことを確かめた。

## テスト

[`test/prime-count/`](../../test/prime-count/) にジェネレータ・解答・愚直解がある。愚直解はエラトステネスの篩で、全ての v ≤ max N の π(v) と素数の和を前計算する。π(N)、素数の和に加え、全ての floor(N / i) での値をハッシュにして比べる。N は 10^6 以下で、0〜4 などの小さい値、平方数 (素数の平方を含む) とその ±1、素数とその ±1、上限 10^6 を含む。
