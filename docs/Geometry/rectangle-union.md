# 長方形の和集合の面積

コード: [`Geometry/rectangle-union.hpp`](../../Geometry/rectangle-union.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Area of Union of Rectangles](https://judge.yosupo.jp/problem/area_of_union_of_rectangles) (入力の `l d r u` をそのまま `{l, d, r, u}` にして `rectangle_union_area`)
- [ ] [ABC318 B - Overlapping sheets](https://atcoder.jp/contests/abc318/tasks/abc318_b) (`A B C D` を `{A, C, B, D}` にして `rectangle_union_area`)
- [ ] [AWC0007 D - 広告エリアの重複調査](https://atcoder.jp/contests/awc0007/tasks/awc0007_d) (マスの範囲 r1..r2, c1..c2 を `{r1, c1, r2 + 1, c2 + 1}` にし、高橋君の和集合 + 青木君の和集合 - 全部の和集合)

## 説明

軸に平行な長方形の和集合の面積を求める。長方形の左右の辺をイベントにして x の小さい順に走査し、y を座標圧縮したセグメント木で「いまの x での縦線のうち覆われている長さ」を持ち、次のイベントまでの x の幅を掛けて足す。

セグメント木は遅延伝播をしない。区間への +1 / -1 は分解した節点の枚数 `cnt` を変えるだけで子に伝えず、各節点では「その節点以下の `cnt` だけで j 枚以上覆われた長さ」を j = 1..k について持つ (`cnt >= j` なら区間全体、そうでなければ子の (j - `cnt`) 枚以上の長さの和)。長方形ごとに +1 と -1 は同じ節点に分かれるので `cnt` は負にならない。

和集合 (k = 1) は O(N log N)。k 枚以上重なる部分の面積は O(N k log N)、メモリ O(N k)。

## 使い方

- 長方形は `array<long long, 4>` の `{xl, yl, xr, yr}` で、[xl, xr) × [yl, yr) を表す (Library Checker の `l d r u` と同じ並び)。xl >= xr か yl >= yr の空の長方形は無視する
- `rectangle_union_area(rects, k = 1)`: k 枚以上重なる部分の面積。k = 1 なら和集合の面積。k は 1 以上で、空でない長方形の数より大きければ 0。O(N k log N)
- `rectangle_cover_areas(rects, k)`: 長さ k + 1 の `vector<long long>`。`res[j]` は j 枚以上重なる部分の面積 (1 <= j <= k)、`res[0]` は 0。1 回の走査でまとめて求める。O(N k log N)
- ちょうど j 枚重なる部分の面積は `res[j] - res[j + 1]` (k を 1 つ大きくして呼ぶ)

## 注意

- 面積は `long long` で計算する。x の幅 (最大 - 最小) と y の幅の積が `long long` に収まること。座標が 0〜10^9 なら最大 10^18、±10^9 でも 4 × 10^18 で収まる。
- 辺の上は面積 0 なので、閉区間 [l, r] で与えられても同じ。マスを数えるときは r1..r2 を [r1, r2 + 1) にする。
- k 枚以上は節点ごとに k 個の値を持つので、k に比例して遅くなりメモリも増える。全ての枚数についてちょうど何枚かの面積が欲しい (k = N) ときは O(N^2 log N) で向かない。座標が小さければ 2 次元いもす法を使う。
- 手元で N = 2 × 10^5 (座標 0〜10^9 のランダムな長方形) が k = 1 で 0.21 秒、k = 2 で 0.24 秒。N = 5 × 10^5 (Library Checker の最大) が k = 1 で 0.68 秒。

## テスト

[`test/rectangle-union/`](../../test/rectangle-union/) にジェネレータ・解答・愚直解がある。愚直解は、座標の絶対値が 20 以下なら 1 × 1 のマスを塗って数え、それ以外は x, y を座標圧縮した格子のマスごとに、覆う長方形の枚数を全部の長方形を見て数える。小さい座標、同じ長方形ばかり (重なりが多い)、入れ子、格子に沿って辺や角で接するもの、座標 0〜1000 で n が 60 程度まで、±10^9 の座標を混ぜ、空の長方形、n = 0、k > n を含む。解答側では `rectangle_cover_areas` と `rectangle_union_area(rects, j)` が一致するかも確かめる。
