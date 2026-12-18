title: 2 円の共通接線
lead: 接線に垂直な単位ベクトル n を未知数にすると、条件は n との内積 1 つだけになる。外接線 2 本と内接線 2 本が同じ式で求まる。
source: Geometry/circle-tangents.hpp
complexity: O(1)

## 定義
2 つの円の両方に接する直線を全部求める。2 円が接線の同じ側にあるものを共通外接線、反対側にあるものを共通内接線という。2 円の位置によって 0〜4 本になる。

円 1 (中心 c1、半径 r1) と円 2 (中心 c2、半径 r2) の共通接線に垂直な単位ベクトルを n とすると、接点は c1 + r1 n と c2 + s r2 n になる (外接線は s = +1、内接線は s = −1)。2 つの接点を結ぶ向きは n に垂直なので、d = c2 − c1 とおいて n · d = r1 − s r2。

|d|^2 = D とする。長さ 1 の n と d の内積は −√D 以上 √D 以下なので、(r1 − s r2)^2 < D なら n は 2 つ、等しければ 1 つ (2 円が接していて、接点を通る 1 本)、大きければ 0 個になる。

## 疑似コード
init|d = c2 − c1、D = |d|^2
kind|s = +1 (外接線)、−1 (内接線) について: h = r1 − s r2 とし、h^2 と D を比べる
line|  n · d = h となる単位ベクトル n ごとに: 接点は c1 + r1 n と c2 + s r2 n
end|全部の接線が求まった

## 用語
共通外接線: 2 円が直線の同じ側にある接線。
共通内接線: 2 円が直線をはさんで反対側にある接線。

## 凡例
point cur: 2 円の中心
point active: いま求めた接点
point done: 求めた接点
edge now: いま求めた接線
edge done: 求めた接線 (色は外接線と内接線)
cell active: いま比べている値

## 問題
- [AOJ CGL_7_G - Common Tangent](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_7_G) 共通接線の、円 1 の上の接点を全部求める
- [AOJ CGL_7_F - Tangent to a Circle](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_7_F) 点から円への接線 (円 2 の半径が 0 のときと同じ)

## 実装
Input text: exactly 2 lines "x y r" (integers, -10 <= x, y <= 10, 1 <= r <= 8). Write the parser yourself with Viz.fail: 円を「x y 半径」の形で 2 行書いてください / 中心は -10〜10、半径は 1〜8 にしてください / 同じ円だと接線が無数にあるので、違う円にしてください (equal center and equal radius). parse returns { circles: [{ x, y, r }, { x, y, r }] }. inputHelp: 円を「中心の x 中心の y 半径」の形で 2 行 (中心は -10〜10、半径は 1〜8)。
Presets: 離れている (-5 -1 3 / 6 2 2); 交わっている (-2 0 4 / 4 1 3); 外で接している (-3 0 3 / 2 0 2); 中に含む (0 0 6 / 1 1 2).
Random: centers in -8..8, radii 1..5, retried until the circles are different.
Method: d = [x2 - x1, y2 - y1], D = dx^2 + dy^2 (integers). For s of [1, -1]: h = r1 - s * r2. If D = 0 or h^2 > D: no line. Otherwise k = sqrt(D - h^2); for sign of (h^2 = D ? [1] : [1, -1]): n = [(dx * h - sign * dy * k) / D, (dy * h + sign * dx * k) / D], touching points p1 = c1 + r1 * n and p2 = c2 + s * r2 * n. The drawn line: t = [-n[1], n[0]]; let q be the one of p1, p2 with the smaller dot product with t and q' the other one; draw from q - 3t to q' + 3t.
Number format fmt(x): rounded to 2 decimals, without trailing zeros, never '-0'.
Views: plane '2 円と接線' (fitLines: true; circles: both circles, state ''; points: the 2 centers 'cur' with labels 'c1' and 'c2', all touching points found so far 'done' with group 0 for outer and 1 for inner lines, those of the current line 'active'; lines: the lines found so far 'done' with the same group, the current line 'now'); table '接線の本数' (head ['h = r1 − s r2', 'h^2', 'D', '本数'], rows '外接線 (s = +1)' and '内接線 (s = −1)'; all cells null until the row is computed; the row of the current kind 'active').
Steps: first at [init] `中心の差は d = (${dx}, ${dy})、D = ${D}。`; per s at [kind] `${'外接線' or '内接線'}: h = ${h}、h^2 = ${h2}。D = ${D} ${'より小さいので 2 本' or 'と等しいので 1 本' or 'より大きいので 0 本'}。`; per line at [line] `n = (${fmt(nx)}, ${fmt(ny)})。接点は (${fmt(p1x)}, ${fmt(p1y)}) と (${fmt(p2x)}, ${fmt(p2y)})。` (if h^2 = D the two points are equal: `n = (${...}, ${...})。接点は 2 円が接する点 (${...}, ${...})。`); last at [end] `共通接線は ${total} 本 (外接線 ${a} 本、内接線 ${b} 本)。`
Result: { outer: a, inner: b, lines: [[p1x, p1y, p2x, p2y], ...] }.

## 愚直解
input: { circles: [{ x, y, r }, { x, y, r }] }, module.exports = (input, result). D = squared distance of the centers. The number for outer lines must be 2, 1 or 0 if D is greater than, equal to or less than (r1 - r2)^2, for inner lines the same with (r1 + r2)^2. If result.outer or result.inner is different, return a string with the expected numbers. result.lines must have outer + inner entries. For every entry [ax, ay, bx, by]: the distance of (ax, ay) to center 1 must be r1 and that of (bx, by) to center 2 must be r2 (tolerance 1e-6); if the two points are more than 1e-6 apart, (bx - ax, by - ay) must be orthogonal to (ax - x1, ay - y1) and to (bx - x2, by - y2) (tolerance 1e-5). Return a string with the reason if something fails, otherwise result itself.
