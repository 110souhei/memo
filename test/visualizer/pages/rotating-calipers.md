title: キャリパー法 (凸多角形の直径)
lead: 凸多角形のいちばん遠い 2 頂点を、2 本の平行な線ではさみながら一周回して O(N) で見つける。
source: Geometry/rotating-calipers.hpp
complexity: O(N)

## 定義
凸多角形の 2 頂点間の距離の最大値 (直径) を求める。いちばん遠い 2 頂点は、多角形を 2 本の平行な線ではさんだとき、両方の線に接する頂点の組 (対蹠点の組) のどれかである。

y が最小の頂点 i と最大の頂点 j から始め、はさむ線を回していく。辺 i → i+1 と辺 j → j+1 の向きを外積で比べ、先に線に当たる方の頂点を次へ進める。i と j が一周する間に、対蹠点の組はすべて現れるので、そのたびに距離を測って最大を覚える。

## 疑似コード
init|i ← y が最小の頂点, j ← y が最大の頂点
loop|i と j が最初の組に戻るまで:
dist|    |p_i - p_j| が最大なら覚える
turn|    辺 i → i+1 と辺 j → j+1 の外積が負なら i を進め、そうでなければ j を進める
end|覚えた最大の距離が直径

## 用語
対蹠点: 2 本の平行な線で多角形をはさんだとき、それぞれの線に接する頂点の組。

## 凡例
point cur: いまの i と j
edge active: いま測った i と j の距離
edge done: いままでで最大の距離
edge now: 比べる 2 本の辺

## 問題
- [AOJ CGL_4_B - Diameter of a Convex Polygon](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_4_B) このページと同じ問題

## 実装
Input: Viz.parsePoints(text, { min: 3, max: 12, lo: 0, hi: 40 }); check that the points are a strictly convex polygon in counter-clockwise order (every consecutive triple has cross > 0 and the total turn is one round: also check that the polygon is simple, e.g. the sum of the exterior angles is 2π) else Viz.fail('反時計回りの凸多角形にしてください (3 点が一直線に並ばないこと)'). parse returns the points. inputHelp: 凸多角形の頂点「x y」を反時計回りに 1 行ずつ (3〜12 個、0〜40)。
Presets: 基本の例 (10 2 / 25 4 / 34 14 / 32 28 / 20 36 / 6 30 / 2 16); 細長い (0 10 / 30 0 / 40 4 / 10 14); 正方形に近い (5 5 / 25 5 / 25 25 / 5 25).
Random: the convex hull (monotone chain, strict) of 9 random points 0..40, repeated until it has >= 3 points; output its vertices in counter-clockwise order.
i0 = the vertex with the smallest (y, x), j0 = the vertex with the largest (y, x). Loop: do { measure dist²(i, j); cross = (p[i+1] - p[i]) × (p[j+1] - p[j]); if cross < 0 then i = i + 1 else j = j + 1 (mod N) } while (i != i0 || j != j0).
Views: plane '凸多角形' (polygon of all points state ''; points with label = index, 'cur' for i and j; lines: the segment i-j 'active', the best segment so far 'done', the two compared edges i→i+1 and j→j+1 'now'); list '最大の距離の 2 乗' (one item).
Steps: first at [init] `i = ${i} (y が最小)、j = ${j} (y が最大) から始める。`; per loop iteration at [loop, dist, turn] `点 ${i} と点 ${j} の距離の 2 乗は ${d}${'。いままでで最大' if improved}。辺 ${i} → ${i1} と辺 ${j} → ${j1} の外積は ${c} なので、${'i' or 'j'} を進める。`; last at [end] `直径は点 ${a} と点 ${b} の間で、距離は ${sqrt to 3 decimals} (2 乗で ${d})。`
Result: the squared diameter.

## 愚直解
input: points. The maximum squared distance over all pairs. Result: that number.
