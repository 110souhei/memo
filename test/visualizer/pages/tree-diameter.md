title: 木の直径
lead: 木の中でいちばん遠い 2 頂点を、「いちばん遠い頂点を探す」ことを 2 回するだけで見つける。
source: Graph/tree-diameter.hpp
branch: tree
category: Tree
complexity: O(N)

## 定義
木の 2 頂点の間の距離 (パスの辺のコストの和) の最大値を、木の直径という。

適当な頂点から、いちばん遠い頂点 a を見つける。次に、a からいちばん遠い頂点 b を見つける。すると a と b の距離が直径になる。どの頂点から始めても、いちばん遠い頂点は必ず、ある直径の端になっているからである (辺のコストが 0 以上のとき)。

## 疑似コード
first|頂点 0 から全頂点への距離を求める
a|a ← 距離がいちばん大きい頂点
second|a から全頂点への距離を求める
b|b ← 距離がいちばん大きい頂点
end|a と b の距離が直径

## 用語
木: 閉路のない連結なグラフ。2 頂点を結ぶパスは 1 通りしかない。

## 凡例
node active: 距離がわかった頂点
node cur: いま見ている頂点
node done: 直径の端と、直径のパス
edge now: いま通った辺
edge done: 直径のパスの辺

## 問題
- [Library Checker - Tree Diameter](https://judge.yosupo.jp/problem/tree_diameter) パスも出力する
- [典型 90 問 003 - Longest Circular Road](https://atcoder.jp/contests/typical90/tasks/typical90_c) 直径に 1 本足して閉路にする
- [ABC361 E - Tree and Hamilton Path 2](https://atcoder.jp/contests/abc361/tasks/abc361_e) 全部の辺を往復し、直径だけ片道にする
- [ABC267 F - Exactly K Steps](https://atcoder.jp/contests/abc267/tasks/abc267_f) 直径の端へ向かえば、いちばん遠くまで行ける

## 実装
Input: parseGraph weighted, maxN 12, maxM 11, minW 1, maxW 30; then Viz.fail('木にしてください (辺は頂点数 - 1 本で、全部つながっていること)') if m != n - 1 or it is not connected. parse returns { n, edges }. inputHelp: 1 行目に「頂点数 辺数」、続けて辺「u v コスト」を 1 行ずつ (0-indexed)。木だけを受け付ける。
Presets: 基本の例 (9 8 / 0 1 2 / 0 2 3 / 1 3 4 / 1 4 1 / 4 5 6 / 2 6 2 / 6 7 3 / 2 8 7); 一本道 (6 5 / 0 1 3 / 1 2 1 / 2 3 4 / 3 4 1 / 4 5 5); 星形 (7 6 / 0 1 4 / 0 2 2 / 0 3 7 / 0 4 1 / 0 5 5 / 0 6 3).
Random: randomGraph with n 8..9, m n-1, weights 1..9, connected, simple.
Both searches are a BFS (queue, neighbours in edge index order) that stores dist and the edge by which a vertex was reached. On equal distances take the smallest vertex.
Views: graph '木' (undirected, edge label = w, node sub = dist of the current search or null; 'active' if its distance is known, plus 'cur' for the vertex just reached; the edge by which it was reached 'now'; from step a on the vertex a is 'done'; in step b also b; in the last step all vertices and edges of the path 'done' and the others ''); table '距離' (head = vertices, rows '0 から' and 'a から', null if unknown).
Steps: first at [first] `頂点 0 から距離を求める。`; per reached vertex at [first] `辺 ${v} - ${u} (コスト ${w}) を通って、${u} までの距離は ${d}。`; at [a] `いちばん遠いのは頂点 ${a} (距離 ${d})。これを a とする。`; at [second] `今度は頂点 ${a} から距離を求める。` (all distances of the second search start unknown except a), per reached vertex at [second] the same message as above; at [b] `いちばん遠いのは頂点 ${b} (距離 ${d})。これを b とする。`; last at [end] `直径は ${d}。パスは ${vertices joined with ' → '}。`
Result: the diameter.

## 愚直解
input: { n, edges: [{ u, v, w }] } (a tree, w >= 1). Result: the largest distance between two vertices, by Floyd-Warshall (0 if n = 1).
