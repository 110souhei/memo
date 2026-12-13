# 分割数 (オイラーの五角数定理)

コード: [`Math/partition-number.hpp`](../../Math/partition-number.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Partition Function](https://judge.yosupo.jp/problem/partition_function) (partition_numbers(N)を呼び出し、返ってくるベクトルをそのまま出力すればよい。)

## 説明

整数 `n` を正の整数の和として表す方法の数 `p(n)` を Euler の五角数定理を利用して計算する。  
計算量は `O(n √n)` で、`n = 10^5` まで高速に求められる。  
返り値は `p(0)` から `p(n)` までを 998244353 で剰余した配列である。

## 使い方

- `vector<long long> partition_numbers(int n)`  
  `p(0)` から `p(n)` までの配列を返す。  
  O(`n √n`)

## 注意

- `n` は 0 以上の整数。  
- 計算結果は 998244353 で剰余される。  
- 速度: 手元で `n = 10^5` の最大ケース（`gen 1 big`）が 0.07 秒 (sol.cpp 全体)。

## テスト

[`test/partition-number/`](../../test/partition-number/) にジェネレータ・解答・愚直解がある。  
愚直解は単純 DP（`p[i] += p[i - k]`）で計算している。  
ジェネレータは小さいケース（`n` は通常 0〜16）と大きいケース (`n = 100000`) を含む。
