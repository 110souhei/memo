title: 点の追加ができる凸包
lead: 上側と下側の凸包を x の順に並べて持ち、新しい点の両隣から、へこむ点を取り除いていく。
source: Geometry/dynamic-convex-hull.hpp
complexity: 追加 1 回あたり償却 O(log N)

## 定義
平面に点を 1 つずつ足しながら、そのときまでの点の凸包 (全部の点を含む最小の凸多角形) を保つ。

凸包を、左端の点から右端の点まで上を通る道 (上の凸包) と、下を通る道 (下の凸包) に分け、それぞれを x の順に並べた集合で持つ。上の凸包に点 p を足すときは、まず p の x を挟む 2 点を探す。p がその 2 点を結ぶ線分の上か下側にあれば、凸包は変わらない。そうでなければ p を入れ、右隣と左隣について、へこんでいる (右に曲がらなくなった) 点がなくなるまで取り除く。下の凸包は、上下を逆にして同じことをする。

1 つの点は 1 回しか取り除かれないので、取り除く回数の合計は N 回以下になる。

## 疑似コード
locate|点 p を足す。x の順の集合の中で、p の両隣を探す
inside|  p が両隣を結ぶ線分より内側か、線分の上: 変わらない
insert|  そうでなければ p を入れる
right|    右隣がへこむ間、右隣を取り除く
left|    左隣がへこむ間、左隣を取り除く
end|上の凸包と下の凸包をつなぐと、凸包になる

## 用語
上の凸包: 凸包の周のうち、左端から右端まで上側を通る部分。
下の凸包: 同じく、下側を通る部分。

## 凡例
point cur: いま足す点
point done: 凸包の頂点
point off: 凸包の頂点ではなくなった点
edge use: 上の凸包
edge alt: 下の凸包
cell active: 足した点

## 問題
- [Library Checker - Static Convex Hull](https://judge.yosupo.jp/problem/static_convex_hull) 点を全部足したあとの凸包を出力する
- [AOJ CGL_4_A - Convex Hull](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=CGL_4_A) 辺の上の点も答えに入れるので、並べ方に注意する

## 実装
Input: Viz.parsePoints(text, { min: 1, max: 12, lo: 0, hi: 20 }) in the order of insertion; Viz.fail('同じ点は 1 回だけ書いてください') for duplicates. parse returns the array of [x, y]. inputHelp: 足す順に、点「x y」を 1 行ずつ (12 個まで、0〜20、重複なし)。
Presets: 基本の例 (4 6 / 12 4 / 8 12 / 9 7 / 16 10 / 5 15 / 10 17 / 18 3 / 2 1); 変わらない点がある (2 2 / 18 2 / 10 18 / 10 2 / 10 8 / 14 10 / 1 19); 同じ x (5 5 / 5 12 / 5 2 / 14 8 / 14 15).
Random: 9 distinct random points in 0..20.
Each chain is an array of point indices sorted by x with distinct x. cross(o, a, b) = (a - o) × (b - o). Insert p into the upper chain: 1. If the chain has a point with the same x: if its y >= p.y the chain does not change; otherwise remove that point first (it counts as removed) and go on with step 3. 2. If p has a left and a right neighbor l, r and cross(l, p, r) >= 0 (p is on or below the segment), the chain does not change. 3. Insert p at its place. 4. While p has two points a, b to its right (a nearest) and cross(p, a, b) >= 0 remove a. 5. While p has two points a, b to its left (a nearest) and cross(b, a, p) >= 0 remove a. The lower chain is the same with y replaced by -y (compare with mirrored signs).
Views: plane '点と凸包' (points: the points added so far with label = index ('cur' the current one; 'done cur' if it is also a vertex), the other points with state '' and no label; a point that is in the upper or the lower chain 'done', an added point that is in neither 'off'; lines: consecutive points of the upper chain 'use', of the lower chain 'alt'); list '上の凸包 (x の順)' (items = point indices; the current point 'active'); list '下の凸包 (x の順)' (the same).
Steps: per point p two steps, each after the update of its chain: first for the upper chain, then for the lower chain. Keys: [locate, inside] if the chain does not change, otherwise [locate, insert, right, left]. Message for the upper chain: not changed: `点 ${p} (${x}, ${y}): 上の凸包より下にあるので、上は変わらない。`; changed without removals: `点 ${p} (${x}, ${y}): 上の凸包に入れる。`; with removals: `点 ${p} (${x}, ${y}): 上の凸包に入れ、へこむ点 ${removed joined with ', '} を取り除く。` For the lower chain the same three messages with 下の凸包より上にあるので、下は変わらない / 下の凸包. Last at [end] `凸包の頂点は ${k} 個: ${vertex indices in counter-clockwise order, starting with the leftmost point of the lower chain, joined with ', '}。`
The vertices: the lower chain from left to right, then the upper chain from right to left, without repeating a point that is already there.
Result: an array with one entry per inserted point: the sorted (ascending) array of the indices of all points that are in the upper or the lower chain after this insertion.

## 愚直解
input: array of [x, y] (distinct). For every prefix of the points compute the set of hull vertices: a point p of the prefix is a vertex if it is not in the convex hull of the other points of the prefix, i.e. it is not on a closed segment between two other points and not inside or on the border of a non-degenerate triangle of three other points (exact integer cross products). Result: an array with one entry per prefix: the ascending array of the indices of the vertices.
