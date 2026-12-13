# 線形篩 (Linear Sieve)

コード: [`Math/linear-sieve.hpp`](../../Math/linear-sieve.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

`LinearSieve` は `n` 以下のすべての素数、最小素因数 `spf`、Euler のトーテント関数 `phi`、モビウス関数 `mu` を `O(n)` で算出する。  
さらに `factorize(int x)` により `1 ≤ x ≤ n` の素因数分解（素数,指数）を返す。  
実装は既知の線形 Sieve を用いており、計算量は `O(n)` である。

## 使い方

- `LinearSieve ls(n)`: `n` を上限として構築する。`ls.primes` は `n` 以下全素数、`ls.spf[i]` は `i` の最小素因数、`ls.phi[i]` は `φ(i)`、`ls.mu[i]` は `μ(i)`。O(n)
- `vector<pair<int,int>> ls.factorize(x)`: `x (1 ≤ x ≤ n)` の素因数分解を返す。O(log x)

## 注意

- `spf[0] = 0, spf[1] = 1`、`phi[0] = 0, phi[1] = 1`、`mu[0] = 0, mu[1] = 1`。  
- `n` は正整数。`n = 1` のときは `primes` は空、`spf[1] = 1` が設定される。
- `factorize` は `x > 1` のみ実行可能。`x ≤ 1` なら空ベクタ返却。  
- 速度: 手元で `N = 10^7` の最大ケース (`gen 1 big`) が 0.23 秒 (sol.cpp 全体)

## テスト

[`test/linear-sieve/`](../../test/linear-sieve/) にジェネレータ・解答・愚直解がある。愚直解は試し割り法で完全に素因数分解している。`gen` が含む端のケースは `n = 1` と `n = 10^7` である。
