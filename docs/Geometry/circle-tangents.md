# 円の接線と円どうしの交点

コード: [`Geometry/circle-tangents.hpp`](../../Geometry/circle-tangents.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

円と点・別円との接線点や交点を求める関数群である。  
`circle_intersection` は2円の交点を、`tangent_points` は点から円への外接点を、  
`common_tangents` は2円に共通の接線の接点ペアを返す。計算量は `O(1)` である。

## 使い方

- `Circle { double x, y, r; }`: 円の中心と半径を持つ構造体。  
- `vector<pair<double, double>> tangent_points(pair<double, double> p, Circle c)`:  
  点 `p` から円 `c` への接点リスト。内側なら空。外側なら2点。上なら1点。O(1)。  
- `vector<pair<double, double>> circle_intersection(Circle a, Circle b)`:  
  円 `a` と `b` の交点リスト。0, 1, 2 点。O(1)。  
- `vector<pair<pair<double, double>, pair<double, double>>> common_tangents(Circle a, Circle b)`:  
  円 `a` と `b` の共通接線の接点ペアリスト。0〜4 本。O(1)。  

## 注意

- 円中心と半径は `double`。誤差許容 `EPS=1e-9` を用いる。  
- 同一円の場合、`circle_intersection` と `common_tangents` は空ベクトルを返す。  
- 内包関係（片円がもう片方に完全に含まれる）では接点は存在しない。  
- 速度は未計測。  

## テスト

[`test/circle-tangents/`](../../test/circle-tangents/) にジェネレータ・解答・愚直解がある。  
愚直解は入力の整数座標・半径を利用し、点と円の距離・角度計算で明示的に接点・交点を求める。  
gen は最大径 `8`、中心 `[-10,10]`、整数点を用いて、内部・外部・接触、重心・同一円、点が円上の場合を含めた多種多様なテストケースを作成する。
