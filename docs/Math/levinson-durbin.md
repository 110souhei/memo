# Levinson 法 (Toeplitz 行列の連立一次方程式)

コード: [`Math/levinson-durbin.hpp`](../../Math/levinson-durbin.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

対称正定値テプリッツ行列 `T[i][j] = r[|i-j|]` の連立方程式 `T x = y` を正規表現を使わない O(`N²`) で解くライブラリである。  
また、自動回帰モデルの係数 `a₁ … a_p` と推定誤差を求める `levinson_durbin` 関数も提供する。  
計算は双曲線反射係数（reflection coefficient）の更新により行われる。

## 使い方

- `toeplitz_solve(const vector<double>& r, const vector<double>& y)`  
  `r` は第一列、`y` は右辺。返り値は解ベクトル `x` である。O(`N²`)

- `levinson_durbin(const vector<double>& r, int p, double* err = nullptr)`  
  第 `k` 行目までの反射係数を求め、`p` 個の係数ベクトルを返す。  
  `*err` が `nullptr` でなければ最後の推定誤差 `σ` を格納する。O(`p²`)（最大 `p = N-1`）

  - `p <= 0` の場合は空ベクトルを返し、`err` に `r[0]` を代入する。  
  - `r[0]` は 0 でないものを前提とする。  
  - `p = 0` 時は AR 係数は出力されない。

## 注意

- `r[0]` は 0 であってはならない。ゼロだと分母が０になる。  
- 入力ベクトルは 0-indexed で、長さは同じである必要がある。  
- `toeplitz_solve` は内部で `long double` を用いるが、最終的には `double` で返す。  
- 速度は実測していない。

## テスト

[`test/levinson-durbin/`](../../test/levinson-durbin/) にジェネレータ・解答・愚直解がある。  
愚直解は完全に密行列を作ってガウス消去する `naive.cpp` で実装している。  
ジェネレータは端のケースとして `N = 1` と `N = 8`、大きいケースとして `N = 5000` を含む。
