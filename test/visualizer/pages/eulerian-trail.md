title: オイラー路 (Hierholzer 法)
lead: すべての辺をちょうど 1 回ずつ通る一筆書きの道を、行き止まりから逆に並べて作る。
source: Graph/eulerian-trail.hpp
complexity: O(N + M)

## 定義
グラフのすべての辺をちょうど 1 回ずつ通る道をオイラー路、出発点に戻ってくるものをオイラー閉路という。一筆書きのことである。

無向グラフにオイラー路があるのは、辺のある頂点が全部つながっていて、次数 (つながる辺の本数) が奇数の頂点が 0 個か 2 個のときに限る。2 個のときは、その一方から始めてもう一方で終わる。Hierholzer 法は、行けるだけ進み、行き止まりになった頂点から順に答えに加える。途中で残した寄り道も、戻るときに自然につながる。

## 疑似コード
check|次数が奇数の頂点が 0 個か 2 個でなければ: 存在しない
start|次数が奇数の頂点 (なければ辺のある頂点) を S に積む
top|S が空でない間: v ← S の一番上
go|    v に使っていない辺 v - u があれば: 辺を使い、u を S に積む
back|    なければ: v を S から取り出し、答えに加える
end|全部の辺を使っていれば、答えの逆順がオイラー路

## 用語
次数: 頂点につながる辺の本数。道の途中の頂点では、入る辺と出る辺が組になるので偶数になる。
S: いま歩いている道。行き止まりから戻るときに、上から取り出していく。

## 凡例
node active: S の中
node cur: いまいる頂点 (S の一番上)
edge now: いま通った辺
edge use: 通った辺
edge done: 答えに入った辺

## 問題
- [Library Checker - Eulerian Trail (Undirected)](https://judge.yosupo.jp/problem/eulerian_trail_undirected) そのまま
- [Library Checker - Eulerian Trail (Directed)](https://judge.yosupo.jp/problem/eulerian_trail_directed) 有向グラフ
- [ABC286 G - Unique Walk](https://atcoder.jp/contests/abc286/tasks/abc286_g) 縮約してからオイラー路の条件を調べる

## 実装
Input: parseGraph maxN 10, maxM 16 (undirected). inputHelp: 1 行目に「頂点数 辺数」、続けて辺「u v」を 1 行ずつ (0-indexed、無向)。
Presets: 基本の例 (家の形) (5 8 / 0 1 / 0 2 / 0 3 / 1 2 / 1 3 / 2 3 / 2 4 / 3 4, pos 0(230,380) 1(490,380) 2(230,200) 3(490,200) 4(360,60)); 閉路になる (6 8 / 0 1 / 1 2 / 2 0 / 2 3 / 3 4 / 4 2 / 4 5 / 5 4); 存在しない (4 6 / 0 1 / 0 2 / 0 3 / 1 2 / 1 3 / 2 3).
Random: make a random walk of 9 steps on 6 vertices without repeating an edge (u != v, choose a random vertex that is not joined to the current one by a used edge; stop if there is none); output its edges in shuffled order, each with random direction.
Views: graph 'グラフ' (undirected; node sub = number of unused edges at the vertex; state 'active' if it is in S, plus 'cur' for the top of S; edges: 'use' when used, 'done' (group 0) when it connects two consecutive vertices of the answer, i.e. its upper end was already moved to the answer; remember for every entry of S the edge it came by: that edge becomes 'done' when the entry is popped; 'now' in the step it is walked); list 'S (右が上)'; list '答え (取り出した順)' (state done).
Steps: first at [check] `次数が奇数の頂点は a, b の 2 個。オイラー路がありうる。` or `次数が奇数の頂点はない。オイラー閉路がありうる。` or `次数が奇数の頂点が c 個あるので、オイラー路は存在しない。` (then stop; result null); at [start] `頂点 s から始める。` (s = the smallest odd vertex, else the smallest vertex with an edge, else vertex 0); at [top, go] `辺 v - u を通って u へ進む。` (use the unused edge with the smallest index); at [top, back] `v には使っていない辺がないので、答えに加えて戻る。`; last at [end] `全部の辺を使った。オイラー路は a → b → ... 。` (the answer reversed) or, if edges are left, `使っていない辺が残っている。辺がつながっていないので、オイラー路は存在しない。` (result null).
Result: the trail as an array of vertices, or null.

## 愚直解
(input, result). input: { n, edges: [{ u, v }] } (undirected, parallel edges possible), result: an array of vertices or null. Decide the existence by a backtracking search over unused edges that tries every start vertex (a trail that uses every edge exactly once; with no edges the trail [0] exists); to be fast first return impossible when the number of odd-degree vertices is not 0 or 2, or when the vertices with edges are not connected; otherwise it exists (Euler's theorem), no search needed. If no trail exists the valid result is null. If one exists, result must be an array of edges.length + 1 vertices whose consecutive pairs, as unordered pairs, are exactly the multiset of the edges.
