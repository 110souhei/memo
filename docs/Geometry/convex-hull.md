# 凸包

コード: [`Geometry/convex-hull.hpp`](../../Geometry/convex-hull.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker: Static Convex Hull](https://judge.yosupo.jp/problem/static_convex_hull)

## 説明

整数座標の点の集合の凸包を Andrew のアルゴリズム (monotone chain) で求める。辺の途中にある点は頂点に含めない。多角形の面積 (の 2 倍) も求められる。

## 使い方

- `convex_hull(ps)`: `vector<pair<ll, ll>>` の点集合の凸包の頂点を、いちばん左下 (x 最小、同じなら y 最小) の点から反時計回りに返す。O(N log N)
  - 重複は除く。異なる点が 1 個なら 1 点、全部一直線上なら両端の 2 点を返す。
- `polygon_area2(ps)`: 多角形 (頂点を順に並べたもの) の符号付き面積の 2 倍 (`__int128`)。反時計回りなら正。O(N)
- `cross3(o, a, b)`: (a - o) と (b - o) の外積 (`__int128`)。正なら o → a → b が左回り。

## 注意

- 座標は long long。外積は `__int128` で計算するので、座標の絶対値が 10^18 程度でも溢れない (面積を long long にするときは収まるか確かめる)。
- 辺上の点も含めたいときは、`cross3(...) <= 0` の `<=` を `<` にするだけでは一直線のケースが壊れるので注意。

## テスト

[`test/convex-hull/`](../../test/convex-hull/) にジェネレータ・解答・愚直解がある。愚直解は「ほかの全点が左側か線分上にある」辺を全部集めてたどる。重複・一直線・10^9 規模の座標を含む。
