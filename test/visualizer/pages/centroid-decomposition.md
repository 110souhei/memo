title: 重心分解
lead: 木を真ん中 (重心) で切ることをくり返す。どの部分も半分以下になるので、深さは log N で済む。
source: Graph/centroid-decomposition.hpp
category: Tree
complexity: O(N log N)

## 定義
木の頂点のうち、それを取り除いたときに残る部分が、どれも元の頂点数の半分以下になるものを重心という。どんな木にも重心は 1 個か 2 個ある。

重心を取り除き、残った部分の重心をまた取り除くことを、頂点がなくなるまで続けるのが重心分解である。部分の重心を、元の重心の子とみなすと、深さが O(log N) の木 (重心木) ができる。木のパスを「どの重心を最初に切ったときに切れるか」で分けると、パスの数え上げなどが速く解ける。

## 疑似コード
start|分解(木全体, 親なし)
|
|分解(部分 C, 親 p):
size|    C の頂点数 n と、各頂点の部分木の大きさを求める
walk|    v ← C のどれか。大きさが n/2 より大きい子がある間: その子へ進む
cut|    v は重心。重心木で v の親を p にし、v を C から取り除く
rec|    残った各部分 D について: 分解(D, v)
end|全部の頂点が重心木に入った

## 用語
重心木: 重心の親子関係を表す木。元の木とは辺が違う。
深さが O(log N) の理由: 1 段下がるごとに、部分の頂点数が半分以下になる。

## 凡例
node: まだ取り除いていない
node range: いま分解している部分
node cur: 重心を探している位置
node done: 取り除いた重心 (色は重心木の深さ)
edge skip: 重心を取り除いて切れた辺

## 問題
- [ABC291 Ex - Balanced Tree](https://atcoder.jp/contests/abc291/tasks/abc291_h) 重心木そのもの
- [Library Checker - Frequency Table of Tree Distance](https://judge.yosupo.jp/problem/frequency_table_of_tree_distance) 距離ごとのパスの本数 (畳み込みも使う)

## 実装
Input: parseGraph maxN 15, maxM 14; then Viz.fail('木にしてください (辺は頂点数 - 1 本で、全部つながっていること)') if m != n - 1 or it is not connected. parse returns { n, edges }. inputHelp: 1 行目に「頂点数 辺数」、続けて辺「u v」を 1 行ずつ (0-indexed)。木だけを受け付ける。
Presets: 基本の例 (10 9 / 0 1 / 0 2 / 1 3 / 1 4 / 4 5 / 4 6 / 6 7 / 2 8 / 8 9); 一本道 (7 6 / 0 1 / 1 2 / 2 3 / 3 4 / 4 5 / 5 6); 星形 (7 6 / 0 1 / 0 2 / 0 3 / 0 4 / 0 5 / 0 6).
Random: randomGraph with n 10..12, m n-1, connected, simple.
Process: a recursive function decompose(start, p, depth) with removed[]; start = the smallest vertex of the part; sizes by a DFS from start inside the part; keep the DFS parent of every vertex. The walk from start goes only to DFS children (never back to the DFS parent, or it would loop for ever).
Views: tree '元の木' (rooted at vertex 0, nodes in vertex order; state 'done' with group = depth for removed centroids, else 'range' if it is in the current part, plus 'cur' for the position v; sub = the subtree size inside the current part while this part is processed, '' otherwise; edgeState 'skip' if one of its ends is removed); tree '重心木' (one node per removed centroid in the order of removal, label = the vertex, parent = index of the node of its centroid parent or -1, state 'done' with group = depth). Before the first centroid this tree has no nodes: then give it one node { parent: -1, label: '?' }.
Steps: first at [start] `木全体を分解する。`; per part: at [size] `頂点 {a, b, ...} の部分 (n 個) で、頂点 start から見た部分木の大きさを求める。` (cur = start); for every move at [walk] `頂点 v の子 u の大きさ x は n/2 = y より大きいので、u へ進む。` (cur = u); at [walk, cut] `頂点 v のどの方向も n/2 = y 以下なので、v が重心。取り除く。`; if the part has more parts after the removal at [rec] `残りは k 個の部分に分かれた。それぞれを分解する。`; last at [end] `全部の頂点が重心木に入った。重心木の深さは d。` (the root has depth 1).
Result: array par: for every vertex its parent in the centroid tree, -1 for the root.

## 愚直解
(input, result). input: { n, edges: [{ u, v }] } (a tree), result: par, an array of n integers, the parent of every vertex in a centroid tree, -1 for the root. Valid if: exactly one -1; following the parents from every vertex reaches the root without a cycle; for every vertex c let S(c) be the set of its descendants in the centroid tree including c: S(c) must be connected in the original tree, and after removing c from S(c) every connected part of the original tree inside S(c) has at most floor(|S(c)| / 2) vertices and is exactly S(d) for one child d of c. Return result if valid.
