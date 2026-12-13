# オフライン静的矩形和

コード: [`DataStructure/rectangle-sum.hpp`](../../DataStructure/rectangle-sum.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Rectangle Sum](https://judge.yosupo.jp/problem/rectangle_sum) (ポイントとクエリをそれぞれ [x,y,w] / [l,d,r,u] の配列にして `rectangle_sum(pts, qs)` を呼び出すだけで、必要な区間和が得られます。)

## 説明

点集合と半開区間矩形クエリを与えると、矩形内に入る点の重み合計を求める。  
x 方向でソートし、y 方向に Fenwick ツリーで管理することで  
`O((N + Q) log N)` で処理できる。  

## 使い方

- `vector<long long> rectangle_sum(const vector<array<long long, 3>>& pts, const vector<array<long long, 4>>& qs)`  
  `pts` には `(x, y, w)` が格納される。0-indexed の座標を想定し、`x, y` は半開区間で扱う。  
  `qs` には `(l, d, r, u)` が入る。矩形は `l <= x < r && d <= y < u` と解釈する。  
  `O((N + Q) log N)`

## 注意

- 坐標は 0 から 10⁹ を想定し、`long long` で安全に保持できる。  
- 0 個のクエリの場合は空ベクターを返す。  
- 重みは整数とし、合計は `long long` の範囲に収まることを仮定する。  
- 速度: N = Q = 2 × 10⁵、座標 up to 10⁹ の最大ケースで (`gen 1 big`) 0.42 秒 (sol.cpp 全体)

## テスト

[`test/rectangle-sum/`](../../test/rectangle-sum/) にジェネレータ・解答・愚直解がある。  
愚直解は全点を全クエリで走査し、矩形内にあるか判定して重みを合計する。  
`gen` では `N, Q` が 0 から 10 までの小テストと、 `N=Q=2×10^5`、座標 0〜10⁹ の大テストが含まれる。
