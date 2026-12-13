# コレスキー分解

コード: [`Math/cholesky.hpp`](../../Math/cholesky.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

実数対称行列 A の Cholesky 分解 `A = L L^T` を行う。  
正定値行列に対してのみ有効で，非正定値の場合は `ok()` が false を返す。  
計算量は `O(n^3)`。  
分解結果から方程式 `A x = b` を解くことができ，行列式の対数を高速に求められる。

## 使い方

- `Cholesky(const vector<vector<double>>& a)`: 行列 A を受け取って分解を行う。O(n^3)
- `bool ok() const`: 分解が成功したか確認する。O(1)
- `vector<vector<double>> L() const`: 分解後の下三角行列 L を取得。O(n^2)
- `vector<double> solve(const vector<double>& b) const`: 方程式 `A x = b` を解く。O(n^2)
- `double log_det() const`: `2 × Σ log L[i][i]` を返す。O(n)

## 注意

- `L[i][i] ≤ 1e-9` のとき分解は失敗し `ok()` は false になる。  
- 行列 A は実数対称行列であることを前提とする。  
- 速度: 手元で n = 500 の最大ケース (`gen 1 big`) が 0.05 秒（sol.cpp 全体）。

## テスト

[`test/cholesky/`](../../test/cholesky/) にはジェネレータ・解答・愚直解がある。  
愚直解は Sylvester の判定で正定値かを判定し，クレマの規則で `x` と `det(A)` を求める。  
gen が含む端のケースは `n = 1, 2, 6` のランダム行列と `n = 500` の大行列がある。
