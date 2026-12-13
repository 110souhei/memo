# Strassen の行列積

コード: [`Math/strassen.hpp`](../../Math/strassen.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

行列積を Strassen 法で実装した関数 `strassen` を提供する。入力行列は 0-indexed で、任意のサイズ（`n × m` と `m × k`）を受け取り、内部で 2 の倍数に切り上げられた正方行列にパディングして計算し、結果は元のサイズに切り捨てる。演算は 998244353 でモジュロ演算する。計算量は `O(N^log₂7)` で、`cutoff` 以下のサイズは立方法で計算する。

## 使い方

- `strassen(const vector<vector<long long>>& A, const vector<vector<long long>>& B, int cutoff = 64)`:  
  `A` は `n × m`、`B` は `m × k` 行列である。`cutoff` は再帰の底限で、`<= cutoff` のサイズは乗算を直接行う。O(`(max(n,m,k))^log₂7`)  
- `add(const vector<vector<long long>>& X, const vector<vector<long long>>& Y)`:  
  対応する要素の和を計算。O(`n·m`)  
- `sub(const vector<vector<long long>>& X, const vector<vector<long long>>& Y)`:  
  対応する要素の差を計算。O(`n·m`)  
- `mul_cubic(const vector<vector<long long>>& A, const vector<vector<long long>>& B)`:  
  3 重ループで行列積を計算。O(`n·m·k`)  

## 注意

- 入力要素は `0 ≤ val < 998244353` を前提とする。  
- 行列が空の場合はサイズ 0 の行列を返す。  
- `cutoff` は正の整数である。  
- 実装は 64-bit signed 整数で計算し、モジュロ時に負数対策を行う。  
- 速度: 手元で `n = 1024` の最大ケース（`gen 1 big`）が 0.96 秒（`sol.cpp` 全体）。

## テスト

[`test/strassen/`](../../test/strassen/) にジェネレータ・解答・愚直解がある。愚直解は `n × m` と `m × k` 行列の triple-loop で乗算している。`gen` は `n=m=k=8` をランダムに生成し、`cutoff` を 1〜4 で決定する（`big` のときは 1024、`cutoff=64`）。端のケースは `n`・`m`・`k` が 1 のときおよびゼロ行列が入力されたときである。
