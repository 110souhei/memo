# 三重対角行列の連立一次方程式

コード: [`Math/tridiagonal-solver.hpp`](../../Math/tridiagonal-solver.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

線形方程式 `a[i] x[i-1] + b[i] x[i] + c[i] x[i+1] = d[i]`  
（`a[0]` と `c[n-1]` は無視）を `O(n)` で解くヘルパーを提供する。  
周期境界（`a[0] * x[n-1] + c[n-1] * x[0]` を含む）にはシャーマン・モリソン法を用い、  
2 × 2 行列を解くだけで解を求める。

## 使い方

- `vector<double> solve_tridiagonal(vector<double> a, vector<double> b, vector<double> c, vector<double> d)`  
  三重対角系を解く。入力配列はコピーしてもよいが、  
  返される解は `0-indexed`。O(`n`)  
- `vector<double> solve_cyclic_tridiagonal(vector<double> a, vector<double> b, vector<double> c, vector<double> d)`  
  周期境界付き系を解く。`n >= 3` が前提。O(`n`)

## 注意

- `|b[i]| >= |a[i]| + |c[i]| + 1` を満たすと正解が保証される  
- `a[0]` と `c[n-1]` はそれぞれ `y[0]` と `y[n-1]` を除去した解に用いられる  
- 周期境界付きの場合、行列 `B` の決定係数は 0 にならない（整数系で保証）  
- 速度: 手元で `N = 10^6` の最大ケース（`gen 1 big`）が 0.78 秒 (sol.cpp 全体)

## テスト

[`test/tridiagonal-solver/`](../../test/tridiagonal-solver/) にジェネレータ・解答・愚直解がある。  
愚直解は行列を密に作って Cramer's rule を用いる。  
`gen` は端のケースを含む。 9 桁小数で解を出力する。
