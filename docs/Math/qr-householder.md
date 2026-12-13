# ハウスホルダー変換による QR 分解

コード: [`Math/qr-householder.hpp`](../../Math/qr-householder.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

実数行列 `A` (m 行 n 列, m ≥ n) を Householder 反射を用いて QR 分解する。  
`A = Q R` の形で `R` は上三角行列である。  
最小二乗問題 `A x = b` の解を `least_squares` で求め、`r_diag_abs` で `R` の対角絶対値を返す。計算量は `O(m n^2)`。

## 使い方

- `HouseholderQR(vector<vector<double>> a)` `a` をそのまま受け取り分解を行う。O(`m n^2`)  
- `vector<double> least_squares(const vector<double>& b)` 最小二乗解を求める。O(`m n`)  
- `vector<double> r_diag_abs()` `R` の対角絶対値を返す。O(`n`)

## 注意

- 行列は 0-indexed。  
- `A` の列数 `n` は行数 `m` 未満であること。  
- `A` がフル列ランクである必要がある。  
- 速度: 0-indexed, 半開区間処理。手元で `m = 1000, n = 300` の最大ケースでは `gen 1 big` が 0.15 秒で解く。  
- `tau` と `v0s` を内部に保持し、`A` も上三角形に更新される。  
- 逆行列は計算しない。  
- すべての計算は倍精度実数で行う。

## テスト

[`test/qr-householder/`](../../test/qr-householder/) にジェネレータ・解答・愚直解がある。  
愚直解は正規方程式 `(A^T A) x = A^T b` を解き、`|R[i][i]| = sqrt(D_i / D_{i-1})`（`D_i` は `A^T A` の先頭 i×i ブロックの行列式）で `R` の対角絶対値を求める。  
`gen` は m, n を 1〜6 の範囲でランダムに選び、-5〜5 の整数を使用。`big` を指定すると `m = 1000, n = 300` の最大ケースを出力する。
