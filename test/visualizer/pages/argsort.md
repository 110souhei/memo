title: 偏角ソート
lead: 角度を計算せず、上下どちらの半分にあるかと、外積の符号だけで、点を原点のまわりの角度順に並べる。
source: Geometry/argument-sort.hpp
complexity: O(N log N)

## 定義
原点から見た点の向きの角度 (偏角) の小さい順に点を並べる。偏角は −π より大きく π 以下とする。atan2 で角度を計算してもよいが、誤差が出る。整数だけで正確に比べられる。

まず、点を下半分 (偏角が −π より大きく 0 以下) と上半分 (0 より大きく π 以下) に分ける。下半分が先になる。同じ半分の中では角度の差が π 未満なので、外積 cross(a, b) = ax × by − ay × bx の符号で決まる。正なら b は a より反時計回りの側にあり、a が先になる。0 なら同じ向きである。

この比べ方を、ふつうのソート関数に渡す。このページでは、比べる様子がわかるように挿入ソートを使う。

## 疑似コード
half|各点を、下半分 (y < 0、または y = 0 かつ x > 0) と上半分に分ける
pick|点 b を 1 つずつ、並べ終えた列に入れる
diff|  列の後ろの点 a から順に: 半分が違えば、下半分の方が先
cross|  半分が同じなら: cross(a, b) ≥ 0 のとき a が先 (b はここに入る)
end|並べ終えた

## 用語
偏角: 原点から見た向きを、x 軸の正の向きから反時計回りに測った角度。
外積: cross(a, b) = ax × by − ay × bx。b が a の反時計回りの側にあると正になる。

## 凡例
point done: 半分が決まった点 (色は下半分と上半分)
point cur: いま入れる点 b
point range: 比べる点 a
edge now: b への線分
edge alt: a への線分
cell active: いま入れた点
cell range: 比べる点 a

## 問題
- [Library Checker - Sort Points by Argument](https://judge.yosupo.jp/problem/sort_points_by_argument) そのまま解ける
- [ABC442 E - Laser Takahashi](https://atcoder.jp/contests/abc442/tasks/abc442_e) 偏角順に並べて、角度の範囲にある点を数える
- [ABC225 E - 7](https://atcoder.jp/contests/abc225/tasks/abc225_e) 角度の区間を端の偏角順に並べて、貪欲に選ぶ
- [ABC139 F - Engines](https://atcoder.jp/contests/abc139/tasks/abc139_f) 偏角順に並べると、使うベクトルは連続した区間になる

## 実装
Input: Viz.parsePoints(text, { min: 1, max: 10, lo: -10, hi: 10 }); Viz.fail('原点 (0, 0) には向きがないので、入れないでください') if a point is (0, 0). parse returns the array of [x, y]. inputHelp: 点「x y」を 1 行ずつ (10 個まで、-10〜10、原点以外)。
Presets: 基本の例 (6 5 / -7 3 / 4 -6 / -5 -5 / 2 8 / 8 -2); 同じ向き (2 1 / -3 4 / 6 3 / 4 2 / 0 -5); 軸の上 (5 0 / 0 6 / -7 0 / 0 -4 / 3 3).
Random: 7 distinct random points in -9..9 without the origin.
half(p) = (y > 0 || (y === 0 && x < 0)) ? 1 : 0. Insertion sort: for b = 0, 1, ..., N-1: position = the end of the sorted list; while position > 0: a = the list item before the position; if half(a) !== half(b): a is before b iff half(a) < half(b); otherwise a is before b or equal iff cross(a, b) >= 0. If a is before or equal, stop; otherwise position - 1. Insert b at the position.
Views: plane '点と向き' (points: the origin with label 'O' and state '', then the points with label = index, 'done' with group = half from the first step on; b also 'cur', the compared a also 'range' (with 'done' removed); lines: from the origin to every point with state '', for b 'now', for the compared a 'alt'; polygons: none); list '並べ終えた列' (items = point indices; the item just inserted 'active'; in a compare step b is not yet in the list and the compared a is 'range'); table '比べ方' (head ['a', 'b', 'a の半分', 'b の半分', 'cross(a, b)'], one row '値'; in a compare step the indices, '下' or '上', and the cross product (null if the halves are different); all cells null in the other steps).
Steps: first at [half] `下半分は ${indices joined with ', ' or 'なし'}、上半分は ${indices or 'なし'}。下半分が先になる。`; per b: at [pick] only if the sorted list is empty: `点 ${b} を列に入れる。`; otherwise per comparison at [pick, diff] (halves differ) `点 ${a} は${'下' or '上'}半分、点 ${b} は${'下' or '上'}半分。点 ${first} が先。` or at [pick, cross] `点 ${a} と点 ${b}: 外積は ${c}。${c > 0: `点 ${a} が先。` / c === 0: '同じ向きなので、入力の順のまま。' / c < 0: `点 ${b} が先。`}`; after the comparisons at [pick] `点 ${b} を ${position + 1} 番目に入れる。`; last at [end] `偏角の小さい順は ${indices joined with ', '}。`
Result: the array of the point indices in sorted order (points with the same direction keep the input order).

## 愚直解
input: array of [x, y] (never the origin). Compute Math.atan2(y, x) for every point (for y === 0 use 0 if x > 0, otherwise Math.PI), sort the indices by this angle; if two angles differ by less than 1e-9 the smaller index comes first. Result: the array of the indices.
