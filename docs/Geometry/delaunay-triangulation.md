# ドロネー三角形分割

コード: [`Geometry/delaunay-triangulation.hpp`](../../Geometry/delaunay-triangulation.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

点集合の Delaunay 三角剖分を求める。  
入力は整数座標の点集合で、三点が共線でなく、四点が共円でない（一般位置）とする。  
Bowyer–Watson 法を実装し、`O(N^2)` の計算量で三角形リストを返す。  
出力は点番号の昇順三角形で、全体も昇順にソートされる。

## 使い方

- `vector<array<int,3>> Delaunay::delaunay(const vector<pair<long long,long long>>& ps)`  
  ps は 0-indexed。返値は三角形ごとに頂点番号を昇順に配置した配列。計算量は `O(N^2)`。  
- `cross(a,b,c)` は点 a, b, c の外積を `__int128` で返し、`>0` なら CCW。  
- `incircle(a,b,c,p)` は点 p が三角形 (a,b,c) の円周内にあるかを `__int128` で判定。  
  入力三角形は CCW を仮定している。  
- `delaunay` 内で super triangle を用い、重複した辺を排除した境界辺から新しい三角形を作る。  
- 最終的に super triangle を含む三角形は除去され、残った三角形だけを返す。

## 注意

- 点集合は N >= 3、すべて整数座標。  
- 三点共線、四点共円は入力で排除される。  
- 座標範囲は |coord| <= 10^6。  
- 速度: 手元で N = 3000, 10^6 座標の最大ケース (gen 1 big) が 0.20 秒 (sol.cpp 全体)。  

## テスト

[`test/delaunay-triangulation/`](../../test/delaunay-triangulation/) にジェネレータ・解答・愚直解がある。  
愚直解は「すべての三角形 (i,j,k) が非共線かつ他の点がその外接円に入らないかをチェック」を行い、正しい三角形リストを生成する。  
gen は端のケースとして小規模テスト（N <= 9, 座標 [-30,30]）と、一般ケース（N = 3000, 座標 [-10^6,10^6]）を含む。
