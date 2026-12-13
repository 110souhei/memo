# ルンゲ＝クッタ法 (RK4 と Dormand-Prince)

コード: [`Math/runge-kutta.hpp`](../../Math/runge-kutta.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

y′ = f(t, y) の初期値問題を解く数値積分器である。  
固定ステップの 4 次 Runge–Kutta (RK4) と、Dormand–Prince 5(4) の適応ステップ（RK45）を提供する。  
計算量はステップ数×f の評価数で、RK45 はステップ幅を自動で調整して目標誤差 tol を満たす。

## 使い方

- `vector<double> rk4(F f, double t0, vector<double> y0, double t1, int steps)`  
  4 次固定ステップ RK4。引数は `f(t, y)` を返す関数、開始時刻 t0、開始ベクトル y0、終了時刻 t1、ステップ数 steps。出力は y(t1)。 O(`steps·n`)  
- `vector<double> rk45(F f, double t0, vector<double> y0, double t1, double tol = 1e-11)`  
  Dormand–Prince 5(4) 適応 RK45。引数は `f(t, y)`、開始・終了時刻、初期ベクトル、許容誤差 tol。出力は y(t1)。 O(`Nsteps·n`)（Nsteps は適応により決まる）

## 注意

- t は実数、y は `vector<double>`。  
- f は `vector<double> f(double t, const vector<double>& y)` を返す。  
- 0-indexed、時間は連続。  
- 大規模・高次元には不向き。  
- 速度は未計測。

## テスト

[`test/runge-kutta/`](../../test/runge-kutta/) にジェネレータ・解答・愚直解がある。愚直解は線形 ODE 系 𝑦′ = M 𝑦 に対し、行列指数 `exp(M·t1)` をスケーリング・平方と 30 項 タイラー級数で計算する長倍精度実装である。  
gen が含む端のケースは次の通り  
- n = 1, 2, 3  
- M[i][j] は -2〜2 の整数  
- y0[i] は -3〜3 の整数  
- t1 は 0.01〜2.00（小数第二位まで）  

テストは `sol.cpp` が RK4（4000 ステップ）と RK45（デフォルト tol）を出力し、`naive.cpp` と一致することを確認する。
