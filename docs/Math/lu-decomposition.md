# LU 分解 (部分ピボット選択)

コード: [`Math/lu-decomposition.hpp`](../../Math/lu-decomposition.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

`LU` は実数行列の部分ピボット付き LU 分解を行う。行列が非特異なら `inverse()` で逆行列、`solve(b)` で Ax=b の解を求める。計算量は `O(n^3)`、解の計算は `O(n^2)`。特異性は `1e-12` 未満の主軸で判定する。

## 使い方

- `LU decomp(a)` : `a` をコピーし LU 分解を実行。O(n³)
- `int det_sign() const` : 行列式の符号を返す（特異なら 0）。O(1)
- `double log_abs_det() const` : |行列式| の自然対数を返す。O(1)
- `bool singular() const` : 特異かどうかを判定。O(1)
- `vector<double> solve(const vector<double>& b) const` : Ax=b の解ベクトルを返す。O(n²)
- `vector<vector<double>> inverse() const` : 逆行列を返す。O(n³)（解ベクトルを n 回実行）

## 注意

- 行列 `a` は 0-indexed。`a[i][j]` は 0 行目から順に格納。  
- 行列式が 1e-12 以下の絶対値になると特異とみなす。  
- 速度: 手元で `N = 500` の最大ケース（`gen 1 big`）が 0.24 秒 (sol.cpp 全体)

## テスト

[`test/lu-decomposition/`](../../test/lu-decomposition/) にジェネレータ・解答・愚直解がある。愚直解は Cramer's rule とラプラス展開（全順列列挙）で行列式と逆行列を計算し、解ベクトルはすべての `n <= 6` 用に再現できる。`gen` は対角優位行列（|a[i][i]| > Σ_{j≠i}|a[i][j]|）を生成し、整数範囲 [-9, 9] のオフ対角要素でエッジケースを含む。
