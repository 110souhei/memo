# 高速素数判定 (Miller-Rabin) と素因数分解 (Pollard's rho)

コード: [`Math/pollard-rho.hpp`](../../Math/pollard-rho.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker: Factorize](https://judge.yosupo.jp/problem/factorize)

## 説明

64 ビットの整数 (10^18 程度まで) の素数判定と素因数分解を速く行う。試し割り (`Math/prime.hpp`) では間に合わない大きさに使う。

## 使い方

- `miller_rabin(n)`: n が素数か。n < 2^64 で決定的 (底 7 個)。O(log n) 回の掛け算
- `pollard_factorize(n)`: n (1 <= n) の素因数分解 `{素数, 指数}` の列 (昇順)。n = 1 なら空。期待 O(n^{1/4}) 程度
- `pollard_rho(n)`: 合成数 n の 1 でも n でもない約数を 1 つ (乱択)。
- `mul_mod64(a, b, m)`, `pow_mod64(a, e, m)`: `__int128` を使った 64 ビットの掛け算・累乗の mod。

## 注意

- `Math/prime.hpp` と同時に貼っても名前はぶつからない (`is_prime` / `factorize` とは別名)。
- 乱数のシードは実行ごとに変わる。
- 手元で 10^9 前後の素数 2 つの積を 100 個分解して 0.1 秒くらい。

## テスト

[`test/pollard-rho/`](../../test/pollard-rho/) にジェネレータ・解答・愚直解がある。ジェネレータが試し割りで確かめた素数を掛け合わせて n を作り、その素因数分解を入力に書いておく (愚直解はそれを出すだけ)。10^9 前後の素数 2 つの積、10^12 前後の素数、素数のべきを含む。
