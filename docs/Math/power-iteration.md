# べき乗法と逆反復法

コード: [`Math/power-iteration.hpp`](../../Math/power-iteration.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

実数対称行列の固有値・固有ベクトルを高速に求める。  
* `power_iteration` は最大絶対値が実数で一意な固有値に対し、最適な固有値・ベクトルを返す。  
* `inverse_iteration` は与えられた `mu` に最も近い固有値とベクトルを求める。  
計算量は行列積一回と LU 分解一回、反復は収束まで。  

## 使い方

- `power_iteration(const vector<vector<double>>& A, double tol = 1e-14, int max_iter = 1000000)`  
  行列 `A`（対称実数、0-indexed）に対し、最大絶対値固有値とその単位ベクトルを返す。  
  反復はベクトルの差が `tol` より小さくなるか `max_iter` になるまで。  
- `inverse_iteration(const vector<vector<double>>& A, double mu, double tol = 1e-14, int max_iter = 10000)`  
  行列 `A` とスカラー `mu` に対し、`mu` に最も近い固有値と単位ベクトルを返す。  
  LU 分解で `A - mu I` を解く。  
- 返り値は `pair<double, vector<double>>` で、第一要素が固有値、第二要素が単位ベクトル（最大絶対値成分を正にしたもの）。

## 注意

- 行列は実対称であることを前提。  
- 1次元では特例扱い。  
- `inverse_iteration` は `A - mu I` が奇異な場合に `mu += 1e-10` で補正。  
- 速度は未計測。  

## テスト

[`test/power-iteration/`](../../test/power-iteration/) にジェネレータ・解答・愚直解がある。  
愚直解は長倍精度 Jacobi で全固有対を求め、最大 |d| と μ に最も近い d を選択。  
gen が含む端のケースは `n = 0`、`mu` が固有値に極めて近いケース、そして `mu` が 0 になるケースである。
