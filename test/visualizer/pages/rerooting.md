title: 全方位木 DP (各頂点からの距離の和)
lead: 「全部の頂点を根にしたときの木 DP の値」を、下からと上からの 2 回の計算でまとめて求める。
source: Graph/rerooting.hpp
category: Tree
complexity: O(N)

## 定義
木 DP は、根を 1 つ決めて葉から順に値をまとめる。根を N 通り変えて全部の値がほしいとき、毎回やり直すと O(N^2) かかる。全方位木 DP は、根を隣の頂点に移したときの変化だけを計算して、全部を O(N) で求める。

ここでは「頂点 v から全頂点への距離の和 ans[v]」を求める。根を v から子 u へ移すと、u の部分木の size[u] 個の頂点は 1 ずつ近く、残りの N - size[u] 個は 1 ずつ遠くなる。

## 疑似コード
root|頂点 0 を根にする
down|葉から根へ、各頂点 v について:
down|    size[v] ← 1 + (子の size の合計)
down|    sum[v] ← (子 u の sum[u] + size[u] の合計)
first|ans[0] ← sum[0]
up|根から葉へ、各頂点 v の子 u について:
up|    ans[u] ← ans[v] - size[u] + (N - size[u])
end|ans[v] が、v を根にしたときの値

## 用語
size[v]: v を根とする部分木の頂点の個数。
sum[v]: v から、その部分木の頂点への距離の和。
一般の場合: 引き算ができない DP でも、子の値の左からと右からの累積を使えば、1 つの子を除いた値が作れる。ライブラリはこの方法を使っている。

## 凡例
node cur: いま計算している頂点
node active: size と sum がわかった
node done: ans がわかった
edge now: 値を送る辺

## 問題
- [ABC220 F - Distance Sums 2](https://atcoder.jp/contests/abc220/tasks/abc220_f) そのまま
- [ABC348 E - Minimize Sum of Distances](https://atcoder.jp/contests/abc348/tasks/abc348_e) 頂点に重みがある
- [EDPC V - Subtree](https://atcoder.jp/contests/dp/tasks/dp_v) 引き算 (割り算) ができない場合

## 実装
Input: parseGraph maxN 14, maxM 13; then Viz.fail('木にしてください (辺は頂点数 - 1 本で、全部つながっていること)') if m != n - 1 or it is not connected. parse returns { n, edges }. inputHelp: 1 行目に「頂点数 辺数」、続けて辺「u v」を 1 行ずつ (0-indexed)。木だけを受け付ける。
Presets: 基本の例 (8 7 / 0 1 / 0 2 / 1 3 / 1 4 / 2 5 / 5 6 / 5 7); 一本道 (6 5 / 0 1 / 1 2 / 2 3 / 3 4 / 4 5); 星形 (7 6 / 0 1 / 0 2 / 0 3 / 0 4 / 0 5 / 0 6).
Random: randomGraph with n 8..10, m n-1, connected, simple.
Compute parent, children and a BFS order from vertex 0.
Views: tree '木 (根は頂点 0)' (node sub = ans[v] if known, else sum[v] if known; state 'done' if ans is known, else 'active' if sum is known; plus 'cur'; edgeState 'now' on the edge from u to its parent in the up steps for u, and on the edges to all children of v in the down step of v); table '値' (head = vertices, rows size, sum, ans; null when unknown).
Steps: first at [root] `頂点 0 を根にして、葉から順に計算する。`; for v in reverse BFS order at [down], after the computation: for a leaf `頂点 v は葉なので、size = 1、sum = 0。`, else `頂点 v: 子は a, b。size = x、sum = y。`; at [first] `根の答えは ans[0] = sum[0] = x。`; for every other vertex u in BFS order with parent v at [up] `根を v から u へ移す: ans[u] = ans[v] - size[u] + (N - size[u]) = a - b + c = x。`; last at [end] `全部の頂点を根にしたときの距離の和が求まった。最小は頂点 v の x。` (smallest index on ties).
Result: the array ans.

## 愚直解
input: { n, edges: [{ u, v }] } (a tree). Result: for every vertex the sum of the distances to all vertices, with one BFS per vertex.
