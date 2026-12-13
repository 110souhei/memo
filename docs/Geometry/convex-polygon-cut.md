# 凸多角形の直線による切断

コード: [`Geometry/convex-polygon-cut.hpp`](../../Geometry/convex-polygon-cut.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

指定した凸多角形を、ある有向直線 `a → b` の左側（辺を含む）に切る関数と、面積・重心を計算する関数を提供する。凸多角形は反時計回りに並べられた頂点集合として与える。アルゴリズムはシンプルな貪欲切断で実装され、一回の走査で `O(N)` で完了する。面積・重心は座標の単純な和で `O(N)` で求められる。

## 使い方

- `static vector<Pt> convex_cut(const vector<Pt>& P, Pt a, Pt b)`: `P` を `a → b` の左側に切り、残る凸多角形の頂点列を返す。入力 `P` は反時計回り。出力はもともとの頂点順に従う。O(`N`)  
- `static double polygon_area(const vector<Pt>& P)`: `P` の面積を計算する。`P` は反時計回り。O(`N`)  
- `static Pt polygon_centroid(const vector<Pt>& P)`: 面積が正の `P` の重心を計算する。O(`N`)

### 例

```cpp
using Pt = pair<double,double>;
vector<Pt> poly = {{0,0},{4,0},{4,3},{0,3}};   // 円錐形
Pt a = {1,1};
Pt b = {3,1};
auto cut = convex_cut(poly, a, b);
double area = polygon_area(cut);
auto cen  = polygon_centroid(cut);
```

## 注意

- 直線と頂点がほぼ同一 (`< 1e-12`) の場合は頂点を結合する。
- 入力多角形は凸であること、頂点は逆時計回りになることが前提。
- `polygon_centroid` は面積がゼロの多角形に対して `{0,0}` を返す。
- 速度: N = 2 × 10^5 の最大ケース（big モード）を 0.07 秒で処理できる（`sol.cpp` 全体）。

## テスト

[`test/convex-polygon-cut/`](../../test/convex-polygon-cut/) にジェネレータ・解答・愚直解がある。愚直解は、元の凸多角形とすべての切断直線で得られる候補点（頂点と交叉点）を列挙し、左側にある点の凸包を作りその面積と重心を求める。本テストでは整数座標 [-10,10] のランダム点で生成した凸多角形に対し、1〜3 本の切断線で `big` モードを含む端ケースを網羅している。
