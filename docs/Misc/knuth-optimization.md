# Knuth-Yao 高速化 (区間 DP)

コード: [`Misc/knuth-optimization.hpp`](../../Misc/knuth-optimization.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

区間DP `dp[i][j] = min over i < k < j of (dp[i][k] + dp[k][j]) + w(i,j)` を Knuth ループ最適化で `O(N^2)` で計算する。  
`w` は四角形不等式と単調性（`opt[i][j-1] ≤ opt[i][j] ≤ opt[i+1][j]`）を満たす必要がある。  
実装は `template <class W> long long knuth_dp(int n, W w)` が `dp[0][n]` を返す。  
計算量は `O(N^2)`、メモリは `O(N^2)`。

## 使い方

- `template <class W> long long knuth_dp(int n, W w)`:  
  `n` は配列長。`w(i,j)` を呼び出す関数オブジェクト `W` を渡す。`w` は `int i, int j` を取り `long long` を返す。  
  `w` の範囲は `[0, n]`。帰り値は `dp[0][n]`。O(`N²`)。

## 注意

- `w` は四角形不等式 (`w(a,c)+w(b,d) ≤ w(a,d)+w(b,c)`) と単調性 (`opt[i][j-1] ≤ opt[i][j] ≤ opt[i+1][j]`) を満たさないと正しく動かない。  
- `n = 0` の場合は 0 を返す。  
- 配列要素は 0-indexed。区間は半開 `[i, j)`。  
- 速度: 手元で `n = 5000` の最大ケース (`gen 1 big`) が 0.33 秒 (sol.cpp 全体)。

## テスト

[`test/knuth-optimization/`](../../test/knuth-optimization/) にジェネレータ・解答・愚直解がある。愚直解は `O(N^3)` の DP を行い、石をまとめる Merge Stones 問題を解く。`gen` は `N` を 0 から 8（big 時は 5000）まで生成し、端のケースも含む。
