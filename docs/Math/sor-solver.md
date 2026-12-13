# SOR 法とヤコビ法による反復解法

コード: [`Math/sor-solver.hpp`](../../Math/sor-solver.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

線形方程式 `A x = b` を反復法で解くヘルパーである。  
Gauss–Seidel（`omega = 1.0`）や一般化オーバーリラクセーション（`omega` で調整）、Jacobi 法が利用できる。  
対角優位行列に対して収束が保証され、計算量は `O(n² · iter)`。  
`n ≤ 2000` の密行列では 0.38 秒で十分である。

## 使い方

- `vector<double> sor(const vector<vector<double>>& A, const vector<double>& b, double omega = 1.0, double tol = 1e-13, int max_iter = 100000)`:  
  `A` は `n × n` 行列。`b` は長さ `n` ベクトル。`omega` はオーバーリラクセーション係数。  
  収束判定は更新量の最大ノルムが `tol` 以下になると終了。`max_iter` を超えるまで繰り返し。計算量は `O(n²)`。  
- `vector<double> jacobi_iteration(const vector<vector<double>>& A, const vector<double>& b, double tol = 1e-13, int max_iter = 100000)`:  
  Jacobi 法を実装。更新は一次ステップで同時に行う。`sor` と同じ引数と収束判定を使用。計算量は `O(n²)`。  

## 注意

- `A` の対角要素は `|off-diagonal|` の和＋1〜5 の整数で、符号は `A_{ii}` の符号。  
- 連立方程式は 0‑index で扱い、行列・ベクトルは 1行に並べるように入力する。  
- 最小 `n = 0` の場合は空ベクトルを返す。  
- 速度：手元で `n = 2000` (密、対角優位) の最大ケース (`gen 1 big`) が 0.38 秒 (sol.cpp 全体)。  

## テスト

[`test/sor-solver/`](../../test/sor-solver/) にジェネレータ・解答・愚直解がある。  
愚直解は部分ピボット付きガウス消去（`long double`）により正確解を求める。  
ジェネレータは `n` を 1〜8 のランダム（小型）と、`big` を付けると `n = 2000` の密行列を出力。対角優位が保証される。
