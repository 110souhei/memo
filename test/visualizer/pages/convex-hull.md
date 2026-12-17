title: 凸包 (Andrew の方法)
lead: 平面上の点を全部囲む、最小の凸多角形を求める。左から右へ 2 回なぞるだけで済む。
source: Geometry/convex-hull.hpp
complexity: O(N log N)

## 定義
平面上の点の集合に対して、その全部を含む最小の凸多角形を凸包という。点を釘と見て、外側から輪ゴムをかけたときの形になる。

Andrew の方法は、点を x 座標 (同じなら y 座標) の順に並べ、左から右へなぞって下側を、右から左へなぞって上側を作る。新しい点を加えるたびに、左に曲がっていない角を取り除く。

## 疑似コード
sort|点を (x, y) の小さい順に並べる
start|H ← 空のスタック
add|下側: 左から右へ、各点 p について:
pop|    H の末尾 2 点 a, b と p が左に曲がらない間: b を捨てる
add|    p を H に積む
turn|上側: 右から左へ、同じことをする (下側の点は捨てない)
end|H が凸包の頂点 (反時計回り)

## 用語
左に曲がる: 外積 (b - a) × (p - a) が正になること。0 なら一直線、負なら右に曲がっている。
計算量: 並べ替えに O(N log N)。なぞる部分は、どの点も積むのと捨てるのが高々 2 回ずつなので O(N)。

## 凡例
point: まだ見ていない点
point cur: いま加える点
point done: H の中の点
point off: 捨てた点
edge use: 作っている途中の辺
edge alt: 左に曲がっていない角

## 問題
- [Library Checker - Static Convex Hull](https://judge.yosupo.jp/problem/static_convex_hull) そのまま
- [AOJ CGL_4_A - Convex Hull](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_4_A) 辺の上の点も含める

## 実装
Input: parsePoints min 3, max 24, lo -50, hi 50; remove duplicate points; Viz.fail('異なる点を 3 個以上書いてください') if fewer than 3 remain. inputHelp: 1 行に 1 点、「x y」を整数で書く。
Presets: 基本の例 (points -40 -10 / -30 20 / -22 -25 / -15 5 / -8 -32 / -5 28 / 2 -5 / 8 12 / 15 -28 / 20 25 / 28 -8 / 38 8); 一直線に並ぶ点を含む (0 0 / 10 0 / 20 0 / 30 0 / 30 10 / 30 20 / 20 20 / 10 20 / 0 20 / 0 10 / 15 10); 三角形と内側の点 (-40 -30 / 40 -30 / 0 35 / -5 -10 / 8 -15 / 0 5 / -12 -20).
Random: 12 distinct points with coordinates -45..45.
After sorting, name the points by their sorted index. Cross product (b - a) x (p - a). Remove b while cross <= 0. Upper hull: go over the sorted points from the second last to the first, never pop below the size the stack had at the end of the lower hull; at the end remove the last point (equal to the first).
Views: plane '点と凸包' (points with label = sorted index; state done (group 0) if in H, off if it was discarded and is not in H, cur for p; lines: the consecutive points of H as 'use'; while testing a corner, the two lines a-b and b-p are added as 'alt'; in the last step a polygon 'done' of the hull and no lines); list 'H (右が末尾)' with the point indices.
Steps: first at [], `N 個の点。`; at [sort, start] `x 座標の小さい順に 0 から番号を付ける。H は空。`; for each point: for each discarded corner one step before popping, at [pop], `a → b → p は左に曲がらない (外積 = x)。b を捨てる。` (b has state 'range' there), then at [add] `点 p を H に積む。`; at the start of the upper part at [turn] `下側ができた。今度は右端から左へなぞって上側を作る。`; last at [end] `左端に戻ったので完成。凸包の頂点は k 個。`
Result: the hull as an array of [x, y], counterclockwise from the leftmost (then lowest) point.

## 愚直解
input: an array of distinct points [x, y] (at least 3, not necessarily sorted). Result: the vertices of the convex hull without points in the middle of an edge, as an array of [x, y], counterclockwise starting from the point with the smallest x (then the smallest y); if all points are on one line only the two extreme points in (x, y) order. Use gift wrapping: from the current point p choose q such that no point r has cross(q - p, r - p) < 0, and among collinear candidates the farthest one; stop when back at the start.
