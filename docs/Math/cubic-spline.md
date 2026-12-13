# 3 次スプライン補間

コード: [`Math/cubic-spline.hpp`](../../Math/cubic-spline.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

点列 `(x_i , y_i)` の自然立方スプラインを作る。  
`x_i` は厳密に増加し、N ≧ 2。  
トリディアゴナル系を Thomas 法で解き、二次導関数 `m_i` を求める。  
値と一次導関数は区間を二分探索で決め、線形補間を含め計算する。  
計算量：一次量 `O(N)`（構築）、二分探索で `O(log N)`（評価）。

## 使い方

- `CubicSpline(const vector<double>& x, const vector<double>& y)`:  
  - 引数は 0-indexed。  
  - `x` は厳密に増加、`y` の長さは `x` と同じ。  
  - O(N) で二次導関数を求める。  
- `double operator()(double t) const`:  
  - `t` は実数、`[x_0, x_{N-1})` 以外でも外挿して計算。  
  - 区間外は最初・最後の区間を使う。  
  - O(log N)。  
- `double derivative(double t) const`:  
  - `t` で一次導関数を返す。  
  - 区間外は同様に外挿。  
  - O(log N)。

## 注意

- `x` は `int` であっても `double` に変換される。  
- 二次導関数は端点で 0。  
- N = 2 のときは線形補間のみで `m` は 0。  
- 速度：手元で N = Q = 2 × 10⁵ の最大ケース (`gen 1 big`) が 0.51 秒。

## テスト

[`test/cubic-spline/`](../../test/cubic-spline/) にジェネレータ・解答・愚直解がある。  
愚直解は 4(N‑1) × 4(N‑1) の行列を作りガウス消去で解く。  
gen は端のケース（例: `x` が極端に広がる、`t` が端に近い）を含む。
