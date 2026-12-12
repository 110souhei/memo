name: rectangle-union
path: Geometry/rectangle-union.hpp
perf: N = 2 × 10^5
problems: area_of_union_of_rectangles
---
- 内容: 軸に平行な長方形 [xl, xr) × [yl, yr) (整数座標、long long) の和集合の面積を、x で走査し y を座標圧縮したセグメント木 (区間に +1/-1、0 でない部分の長さ) で O(N log N) で求める関数。セグメント木は中に自前で持つ。空の長方形 (xl >= xr など) は無視する。できれば「ちょうど k 枚以上重なる部分の面積」も (無理なら docs に未対応と書く)。
- 愚直解: 小さい座標 (0〜10) でマスを塗って数える。大きい座標のケースは座標圧縮した格子で数える愚直解でもよい。
