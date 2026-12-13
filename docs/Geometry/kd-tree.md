# kd 木 (最近点と長方形内の点の数)

コード: [`Geometry/kd-tree.hpp`](../../Geometry/kd-tree.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

2次元の点集合に対し、最近距離（最小二乗距離）と矩形内点数を高速に求める静的KD木である。  
各ノードは点を保持し、再帰的に分割平面で構築される。  
点数 N,Q は最大 2×10^5、座標は |-10^9| を超えない。  
計算量は構築: `O(N log N)`、クエリ: `O(log N)` と推定される。

## 使い方

- `KDTree(const vector<pair<ll,ll>>& pts)`: **構築**  
  `pts` は 0-indexed、すべての点を含む。O(`N log N`)

- `long long nearest(long long x, long long y)`: **最近距離**  
  点 (x,y) からの最小二乗距離を返す。O(`log N`)

- `int count_rect(long long x1, long long x2, long long y1, long long y2)`: **矩形内点数**  
  矩形 `[x1, x2] × [y1, y2]` 内の点数を返す。半開区間ではなく境界を含む。O(`log N`)

## 注意

- すべての点の座標は 64bit 整数である。  
- `nearest` と `count_rect` は再帰呼び出しで実装されており、最悪でも `O(log N)` の深さになる。  
- 速度: 手元で N=Q=2×10^5、座標 |10^9| 以内の最大ケース (`gen 1 big`) が 2.81 秒 (sol.cpp 全体)。

## テスト

[`test/kd-tree/`](../../test/kd-tree/) にジェネレータ・解答・愚直解がある。  
愚直解は点集合を一次元配列で保持し、クエリごとに全点を走査して正解を計算する。  
gen は端のケースとして小さい N (≤8) と大きい N=200000 の両方を含む。
