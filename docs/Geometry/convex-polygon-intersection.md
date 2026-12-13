# 凸多角形の共通部分の面積

コード: [`Geometry/convex-polygon-intersection.hpp`](../../Geometry/convex-polygon-intersection.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

凸多角形 2 つの交差領域を求める。  
Sutherland‑Hodgman クリップにより \(O(NM)\) で交差ポリゴンを生成し、その面積を計算する。  
入力の多角形はすべて凸で頂点数が 0 以上 である。  
面積は空集合の場合 0 を返す。

## 使い方

- `convex_clip(const vector<pair<double, double>>& P, const vector<pair<double, double>>& Q)`  
  `P` を `Q` のすべての辺でクリップした結果を頂点順に返す。  
  O(`P.size()` × `Q.size()`)

- `double convex_intersection_area(const vector<pair<double, double>>& P, const vector<pair<double, double>>& Q)`  
  交差ポリゴンの面積を返す。  
  空集合または 2 点以下の場合 0。  
  O(`P.size()` × `Q.size()`)

## 注意

- `P` と `Q` は順序が逆の場合も内部に判定するため、逆順なら自動的に順序を逆転する。  
- 交点計算は `fabs(denom) < EPS` で平行を検出し、平行時は最初の点を返す。  
- 面積は長さ 2 の面積を半分にした絶対値で求める。  
- 速度: 手元で `N = M = 2000` の最大ケース (`gen 1 big`) が 0.08 秒 (sol.cpp 全体)

## テスト

[`test/convex-polygon-intersection/`](../../test/convex-polygon-intersection/) にジェネレータ・解答・愚直解がある。  
愚直解はすべての頂点・辺交点を列挙しそれらの凸包の面積を計算する。  
gen が含む端のケース:  
- 一つの多角形がもう一つに完全に内包されているケース  
- 完全に離れたケース  
- 共有辺または共有頂点を持つケース  
- 空多角形 (頂点数 0) を含むケース  
- 1 点または 2 点だけの多角形
