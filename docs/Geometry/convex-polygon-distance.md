# 凸多角形間の距離

コード: [`Geometry/convex-polygon-distance.hpp`](../../Geometry/convex-polygon-distance.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

2 つの単位凸多角形 (CCW, 3 点以上) の最小距離を求めるライブラリである。  
交差または接触している場合は距離 0 を返す。  
Minkowski 和を角度順に結合し、原点からその凸多角形への距離を計算することで O(N+M) で実装している。  

## 使い方

- `ConvexPolygonDistance::convex_polygon_distance(const vector<P>& P, const vector<P>& Q)`  
  `P` と `Q` は頂点を CCW で並べた整数座標のベクタである。  
  返り値は 0 以上の距離。  
  O(N+M)  

## 注意

- 入力多角形は交差していないことを保証しない。  
- 頂点座標は整数で、範囲 `-10^9` から `10^9`。  
- 速度: N = M = 2×10^5, 座標 ≤ 10^9 のケースで 0.09 秒 (sol.cpp 全体)。  

## テスト

[`test/convex-polygon-distance/`](../../test/convex-polygon-distance/) にジェネレータ・解答・愚直解がある。  
愚直解は全辺・頂点ペアを列挙し、最小距離を直接計算している。  
gen には `small` (nP,nQ ≤ 8) と `big` (nP=nQ=200000) の端のケースが含まれる。
