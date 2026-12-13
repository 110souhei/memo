# 円と多角形の共通部分の面積

コード: [`Geometry/circle-polygon-intersection.hpp`](../../Geometry/circle-polygon-intersection.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

円と単純多角形の共通領域の面積を計算する。  
各辺ごとに、辺で構成される三角形と円の交差面積を求め、  
それらを合計して絶対値を返す。計算量は `O(N)` で、  
任意の向きの多角形に対応する。  

## 使い方

- `double circle_polygon_area(pair<double,double> c, double r, const vector<pair<double,double>>& P)`  
  円の中心 `c`、半径 `r`、多角形頂点列 `P`（列は順に並べること）を入力し、  
  円と多角形の交差面積を返す。`P` は 3 以上の頂点を持つ単純多角形。  
  時間計算量 `O(N)`。  

## 注意

- `r` は 0 未満に設定できない。  
- `P` の頂点数が 3 未満の場合は 0 を返す。  
- 速度: 手元で `N = 2 × 10^5` の最大ケース (`gen 1 big`) が 0.10 秒 (sol.cpp 全体)。  

## テスト

[`test/circle-polygon-intersection/`](../../test/circle-polygon-intersection/) にジェネレータ・解答・愚直解がある。  
愚直解は多角形の縦線分割と円弧の積分を高精度で行い、  
各スラックの中央点で重なり区間を解析して領域を求める。  
`gen` は円の中心・半径・多角形の頂点座標を整数で生成し、  
円が多角形の内部・外部・接触になるケースを含む。
