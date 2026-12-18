title: kd 木 (長方形の中の点を数える)
lead: 点を x と y で交互に真ん中で分けた木を作ると、長方形の中の点を、関係のない部分をまとめて飛ばしながら数えられる。
source: Geometry/kd-tree.hpp
complexity: 前計算 O(N log N)、長方形の問い合わせ O(√N + 答え) (2 次元)

## 定義
平面上の点の集合を、深さが偶数の頂点では x 座標、奇数の頂点では y 座標の真ん中で 2 つに分けていく二分木を kd 木 (2 次元では 2d 木) という。各頂点は真ん中の点を持ち、部分木の点を囲む最小の長方形も覚えておく。

長方形 Q の中の点を数えるときは根から調べる。頂点の長方形が Q と重ならなければ、その部分木は飛ばす。Q に全部入るなら、部分木の点の個数をまとめて足す。どちらでもなければ、頂点の点が Q に入るかを数えて、左右の子を調べる。

## 疑似コード
build|build(点の集合, 深さ): 深さが偶数なら x、奇数なら y で並べ、真ん中の点を頂点にする
split|    前半と後半をそれぞれ左右の子にする (頂点は部分木を囲む長方形を持つ)
query|count(頂点, 長方形 Q):
out|    頂点の長方形が Q と重ならなければ 0
in|    Q に全部入るなら、部分木の点の個数
part|    そうでなければ: 頂点の点が Q に入るかを数え、左右の子を調べる

## 用語
部分木の長方形: 部分木の点をすべて囲む最小の長方形。

## 凡例
point done: 数えた点
point active: いまの頂点の部分木の点
point cur: いまの頂点の点
polygon range: 問い合わせの長方形
polygon active: いまの頂点の部分木の長方形
node done: まとめて数えた頂点
node off: 飛ばした頂点
node cur: いまの頂点

## 問題
- [AOJ DSL_2_C - Range Search (kD Tree)](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DSL_2_C) 長方形の中の点を全部答える

## 実装
Input text: lines "x y" (points, 1..10, 0 <= x, y <= 20) and lines "count x1 y1 x2 y2" (queries, 1..4, 0 <= x1 <= x2 <= 20, 0 <= y1 <= y2 <= 20; the rectangle includes its border). Write the parser yourself with Viz.fail: 点は「x y」、問い合わせは「count x1 y1 x2 y2」の形で書いてください / 座標は 0〜20 にしてください / x1 ≦ x2、y1 ≦ y2 にしてください / 点を 1〜10 個、問い合わせを 1〜4 個書いてください. parse returns { points: [[x, y]...], queries: [[x1, y1, x2, y2]...] }. inputHelp: 点「x y」を 1 行ずつ (10 個まで、0〜20)。問い合わせは「count x1 y1 x2 y2」(長方形 x1 ≦ x ≦ x2、y1 ≦ y ≦ y2 の中の点の個数)。
Presets: 基本の例 (2 3 / 5 4 / 9 6 / 4 7 / 8 1 / 7 2 / 12 9 / 15 5 / count 3 1 9 6 / count 0 0 20 20 / count 10 4 16 10); 一列 (1 5 / 3 5 / 5 5 / 7 5 / 9 5 / count 2 0 6 10); 重ならない (2 2 / 18 18 / 3 17 / count 8 8 12 12).
Random: 8 points 0..20, 2 queries with random corners.
Build: recursive on index arrays; depth even: sort by (x, y, index), odd: by (y, x, index); the node is the point at index floor(len / 2); left = the points before it, right = after. Node ids in preorder (the root is node 0).
Views: plane '平面' (points with label = the point index; 'done' if counted in the current query, else 'active' if in the subtree of the current node, plus 'cur' for the point of the current node; polygons: the query rectangle 'range' (only in query steps) and the rectangle of the current node 'active'; lines: in build steps the splitting line of every built node through its point across its rectangle, state ''); tree 'kd 木' (node = tree node, label = the point index, sub = 'x' or 'y' (the axis); in the current query 'done' for nodes counted as a whole, 'off' for skipped nodes, plus 'cur' for the current node); list '答え' (state done).
Steps: per node in preorder at [build, split] `点 ${i} (${x}, ${y}) で ${'x' or 'y'} を分ける。` ; per query at [query] `長方形 ${x1} ≦ x ≦ ${x2}、${y1} ≦ y ≦ ${y2} の中の点を数える。`; per visited node at [out] `頂点 (点 ${i}) の長方形は重ならないので飛ばす。`, at [in] `頂点 (点 ${i}) の長方形は全部入るので、${s} 個をまとめて数える。合計 ${c}。`, or at [part] `点 ${i} (${x}, ${y}) は${'入る' or '入らない'}。左右の子を調べる。`; per query last at [query] `答えは ${c} 個。`
Result: the array of the answers.

## 愚直解
input: { points, queries }. Count the points with x1 <= x <= x2 and y1 <= y <= y2. Result: the answers.
