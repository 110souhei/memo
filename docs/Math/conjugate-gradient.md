# 共役勾配法 (CSR 疎行列)

コード: [`Math/conjugate-gradient.hpp`](../../Math/conjugate-gradient.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

疎対称正定値行列 `A` とベクトル `b` に対して線形方程式 `Ax = b` を共役勾配法で解く。  
行列は非ゼロ要素を `(i, j, value)` トプルで与える。  
アルゴリズムは CSR (Compressed Sparse Row) 形式で一次行列積を行い、実行時間は `O(nnz)` である。  
収束判定は `||r|| <= tol * ||b||` を用い、最大反復数 `max_iter` を超えたら停止。

## 使い方

- `vector<double> conjugate_gradient(int n, const vector<tuple<int, int, double>>& entries, const vector<double>& b, double tol = 1e-12, int max_iter = 10000)`:  
  `entries` は行列 `A` の非ゼロを `(i, j, value)` で表す。`i` と `j` は 0-indexed。`value` は double。重複する `(i, j)` は積算される。  
  `b` は右辺ベクトル。`n` は行列のサイズ。  
  返り値は解ベクトル `x`。  
  計算量は `O(nnz)`。  

## 注意

- `n == 0` の場合は空ベクトルを返す。  
- 行列が疎である前提。  
- 速度: 手元で `n = 10^5`、5×10^5 非ゼロの場合 `gen 1 big` を実行すると 0.99 秒で解答する。  

## テスト

[`test/conjugate-gradient/`](../../test/conjugate-gradient/) にジェネレータ・解答・愚直解がある。  
愚直解は小規模行列 (`n <= 7`) を密行列として作成し、Cramer's rule を使って正確に解く。  
`gen` は「0-indexed、半開区間なし」のケースを含む。  
テストは `n ≤ 8` の小テストと、`n = 10^5`、5×10⁵ 条項を持つ大テストで構成される。
