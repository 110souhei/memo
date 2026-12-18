title: 点から凸多角形への接線
lead: 外の点 Q から見て一番右の頂点と一番左の頂点を、周を二分探索して O(log N) で見つける。
source: Geometry/convex-polygon-tangent.hpp
complexity: O(log N)

## 定義
凸多角形と、その外にある点 Q がある。Q から多角形に引いた 2 本の接線が、多角形に触れる頂点を求める。Q から見て、全部の頂点が接線の片側にある。

頂点 a と b のどちらが左に見えるかは、外積 (a − Q) × (b − Q) の符号でわかる。正なら b の方が左にある。全部の頂点を調べれば O(N) で見つかる。

凸多角形の周を反時計回りに 1 周すると、Q から見た方向は、ある頂点から左へ動き続け、折り返して右へ動き続ける。このように山が 1 つなので、二分探索が使える。真ん中の頂点 m で「次の頂点がどちらに見えるか」を調べ、範囲の左端 lo とも比べれば、頂上が lo〜m と m〜hi のどちらにあるかが決まる。

接線は、凸包に 1 点を加えるときや、凸な障害物をよけて進む最短経路で使う。

## 疑似コード
start|lo = 0、hi = N とする。頂点 0 が頂上なら終わり
mid|lo + 1 < hi の間: m = (lo + hi) / 2。m が頂上なら終わり
up|  lo から次の頂点へ左に動き、m が lo より右か、m から先で右に動くなら、頂上は手前: hi = m
down|  そうでなければ、頂上は先: lo = m
end|左端が決まった。左右を逆にして、右端も同じように求める

## 用語
外積: 2 つのベクトル (a, b) と (c, d) の a d − b c。正なら、2 つ目が 1 つ目の左側にある。
頂上: 両隣の頂点より、探している側に見える頂点。

## 凡例
point cur: 点 Q
point active: いま調べる頂点 m
point range: 探す範囲の頂点
point done: 見つかった接点
edge now: Q から m への線
edge done: 接線
polygon range: 凸多角形

## 問題
- [ABC286 Ex - Don't Swim](https://atcoder.jp/contests/abc286/tasks/abc286_h) 凸多角形をよけて進む最短の道が、接線と周の一部になる

## 実装
Input text: the first line "qx qy" (integers 0..60), then 3..14 lines "x y" (integers 0..60), the vertices of a strictly convex polygon in counter-clockwise order. Write the parser yourself with Viz.fail: 1 行目に点 Q「x y」を 0〜60 の整数で書いてください / 頂点は「x y」の形で 3〜14 行書いてください (0〜60 の整数) / 頂点は凸多角形になるように、反時計回りに書いてください (every other vertex is strictly on the left of every edge) / Q は多角形の外の、どの辺の延長の上でもない所にしてください (no edge line contains Q, and Q is strictly on the right of at least one edge). parse returns { q: [x, y], poly: [[x, y], ...] }. inputHelp: 1 行目に点 Q「x y」、続けて凸多角形の頂点「x y」を反時計回りに 1 行ずつ (3〜14 個、0〜60 の整数)。
Presets: 基本の例 (4 5 / 22 14 / 32 10 / 43 13 / 51 22 / 53 33 / 48 44 / 38 51 / 27 50 / 18 42 / 15 30 / 17 20); 三角形 (55 50 / 10 10 / 40 12 / 20 45); 上から (33 59 / 10 12 / 25 5 / 42 8 / 52 20 / 50 34 / 36 42 / 18 38 / 9 25).
Random: 12 points round(30 + r cos t), round(30 + r sin t) with r = 20 and t = 30 degrees * i + random(0..24) degrees, the strict convex hull of them (counter-clockwise), Q a random point with integer coordinates 0..60; retry until the polygon has at least 8 vertices and Q satisfies the conditions.
Search extreme(dir), dir = +1 for the left end, -1 for the right end (all indices modulo n): cmp(a, b) = dir * sign(cross(P[a] - Q, P[b] - Q)) (> 0: b lies further on the wanted side than a); top(i) = cmp(i + 1, i) >= 0 && cmp(i, i - 1) < 0. If top(0) return 0. lo = 0, hi = n; while lo + 1 < hi: m = floor((lo + hi) / 2); if top(m) return m; ls = cmp(lo + 1, lo), ms = cmp(m + 1, m); if (ls < ms || (ls === ms && ls === cmp(lo, m))) hi = m; else lo = m. Return lo.
Views: plane '平面' (points: Q 'cur' with label 'Q', all vertices with label = the index: the vertices lo..hi-1 of the remaining range 'range', the examined one 'active', found ones 'done' (wins); polygons: the polygon 'range'; lines: from Q to the examined vertex 'now', from Q through every found vertex up to 1.15 times the distance 'done'); table '探索' (head ['lo', 'hi', 'm', '結果'], one row per comparison of the current search named 1, 2, ..., 結果 is '頂上' / '手前' / '先'; emptied when the second search starts); list '接点' (items `左端: ${i}` and `右端: ${j}`).
Steps: per search: first at [start] `${左 or 右}端を探す。頂点 0 は` followed by `頂上なので、これで決まる。` or `頂上ではない。範囲は 0〜${n - 1}。`; per m at [mid] `頂点 ${m} が頂上。` or at [mid, up] `頂点 ${m} は頂上ではない。頂上は手前にある。` or at [mid, down] `頂点 ${m} は頂上ではない。頂上は先にある。` (the state after the update of lo / hi); at [end] `${左 or 右}端の接点は頂点 ${i}。`
Result: [the index of the right end, the index of the left end].

## 愚直解
input: { q, poly }. With cross(u, v) of the vectors from q: the right end is the index i with cross(P[i] - q, P[k] - q) >= 0 for all k, the left end is the index j with cross(P[j] - q, P[k] - q) <= 0 for all k. Result: [i, j].
