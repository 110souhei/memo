# 区間篩 (Segmented Sieve)

コード: [`Math/segmented-sieve.hpp`](../../Math/segmented-sieve.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

与えられた区間 `[L, R)` 内の全素数を列挙する.  
`R` が `10^12` まで, 区間長が `10^7` を超えない範囲で使用できる.  
基本素数は `sqrt(R)` までを通常のエラトステネス法で求め,  
その後, その素数で `[L, R)` を分割して除外する.  
計算量は `O((R-L) log log R)` で実行できる.

## 使い方

- `vector<long long> primes_in_range(long long L, long long R)`  
  `L, R` は 0-indexed、`[L, R)` を示す半開区間.  
  `L >= 0`, `L < R`, `R <= 10^12`, `R-L <= 10^7`.  
  O((R-L) log log R)

## 注意

- `R <= 2` の場合は空ベクタを返す.  
- `L` が `0` でも `2` 未満の数は除外される.  
- 速度: 手元で `R = 10^12`, `R-L = 10^7` の最大ケース (`gen 1 big`) が 0.03 秒 (sol.cpp 全体)

## テスト

[`test/segmented-sieve/`](../../test/segmented-sieve/) にジェネレータ・解答・愚直解がある。  
愚直解は各数について Miller–Rabin で素数判定を行い、区間内の素数を列挙する。  
gen は端のケースとして `L=0`, `R=2`, `L=10^12-10^7` などを含む.
