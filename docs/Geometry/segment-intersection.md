# 線分の交差判定 (Shamos-Hoey)

コード: [`Geometry/segment-intersection.hpp`](../../Geometry/segment-intersection.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

任意の 2D 線分集合に対し、少なくとも 1 つが交差しているかを `O(N log N)` で判定する。  
線分は端点が同一でないことを前提とし、接触や共線重複も交差とみなす。  
スイープラインのイベントを x 座標でソートし、現在交差中の線分を `std::set` で管理する。

## 使い方

- `any_segments_intersect(const vector<array<long long,4>>& segs)`  
  入力：`segs[i] = {x1, y1, x2, y2}`（端点は異なる）  
  出力：`true`（交差あり） / `false`（交差なし）  
  計算量：`O(N log N)`

## 注意

- 入力座標は `long long`（-10^9〜10^9）であること。  
- 同じ点を持つ端点、または完全に重なる線分は除外される。  
- 速度：手元で `N = 2 × 10^5`、座標最大 `10^9` のケース（`gen 1 big`）で 0.10 秒。  

## テスト

`test/segment-intersection/` にジェネレータ・解答・愚直解がある。  
愚直解は全ペアを `orientation` テストで調べるだけの `O(N^2)` 実装で、  
`gen` は端点が接触・重複・垂直になるケースを多く含む。
