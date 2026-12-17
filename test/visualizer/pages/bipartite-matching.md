title: 二部グラフの最大マッチング (増加路)
lead: 左と右の頂点を、重ならないようにできるだけ多く組にする。組み替えの道を探して 1 組ずつ増やす。
source: Graph/bipartite-matching.hpp
complexity: O(V × E) (最短の増加路をまとめて探す Hopcroft-Karp 法なら O(E √V))

## 定義
頂点が左と右の 2 つに分かれ、辺が左と右の間にだけあるグラフを二部グラフという。どの 2 本も端の頂点を共有しない辺の集まりをマッチングと呼び、辺の本数が最大のものを最大マッチングという。

まだ組になっていない左の頂点から出発し、「使っていない辺」と「使っている辺」を交互に通って、組になっていない右の頂点に着く道を増加路という。道の上の辺の使う・使わないを入れ替えると、組が 1 つ増える。増加路がなくなれば最大である。

## 疑似コード
each|左の各頂点 s について: 増加路を探す(s)
|
|増加路を探す(v):
try|    v から出る各辺 v - u (u は右、まだ調べていない) について:
free|        u が組になっていなければ: v と u を組にして成功
move|        u の相手 w を、別の右の頂点へ移せるか調べる: 増加路を探す(w)
swap|            成功したら: v と u を組にして成功
fail|    どの辺でもだめなら: 失敗
end|組の数が最大マッチングの大きさ

## 用語
増加路: 組になっていない頂点から始まり、使っていない辺と使っている辺が交互に並び、組になっていない頂点で終わる道。
最小頂点被覆: すべての辺の少なくとも片方の端を含む、最小の頂点の集まり。二部グラフでは、その大きさが最大マッチングと等しい (König の定理)。

## 凡例
node: 組になっていない
node done: 組になった
node cur: いま相手を探している頂点
edge now: いま調べている辺
edge done: マッチングの辺

## 問題
- [AOJ GRL_7_A - Bipartite Matching](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_7_A) そのまま
- [Library Checker - Matching on Bipartite Graph](https://judge.yosupo.jp/problem/bipartitematching) 大きい入力 (Hopcroft-Karp 法がいる)
- [ABC091 C - 2D Plane 2N Points](https://atcoder.jp/contests/abc091/tasks/arc092_a) 組める点どうしを辺で結ぶ

## 実装
Input text: first line "L R M", then M lines "a b" (a is a left vertex 0..L-1, b a right vertex 0..R-1). L, R in 1..7, M in 0..20. Write the parser in algo.js, with Viz.fail messages: 1 行目は「左の頂点数 右の頂点数 辺数」を整数 3 つで書いてください / 頂点数は左右とも 1〜7 にしてください / 辺数は 0〜20 にしてください / ${line} 行目は「左 右」を整数 2 つで書いてください / ${line} 行目: 頂点の番号が範囲の外です / 辺が ${count} 本あります (1 行目の辺数は ${m}). parse returns { L, R, edges: [{ a, b }] } and drops duplicate edges. inputHelp: 1 行目に「左の頂点数 右の頂点数 辺数」、続けて辺「左 右」を 1 行ずつ (どちらも 0 から数える、7 個ずつまで)。
Presets: 基本の例 (4 4 7 / 0 0 / 0 1 / 1 0 / 1 2 / 2 1 / 2 2 / 3 2); 全部組み替える (4 4 7 / 0 0 / 0 1 / 1 0 / 1 2 / 2 2 / 2 3 / 3 0); 組めない頂点がある (4 3 5 / 0 0 / 1 0 / 2 0 / 2 1 / 3 2).
Random: L, R 4..5, about 8 distinct edges.
Views: graph 'グラフ' (undirected; nodes: left a has index a, right b has index L + b; label `左${a}` is too long, so label = a for the left and String.fromCharCode(65 + b) for the right; pos: left x = 200, right x = 520, y evenly spread: 220 + (i - (count - 1) / 2) * 62; state 'done' when matched, plus 'cur' for the left vertex v of the current call; edge state 'done' group 0 for matching edges, plus 'now' for the edge being looked at); table '左の相手' (head = left vertices, row 相手 = letter of the partner, null if none); list '調べた右の頂点' (letters visited in this search); list '組の数' with one item.
In messages name the left vertices by number and the right ones by letter.
Steps: first at [] `左 L 個、右 R 個、辺 M 本。`; for each left s at [each] `左の s から、増加路を探す。` (visited is cleared); for each edge to an unvisited right u: if u is free at [try, free] `辺 v - U: U は空いているので、v と U を組にする。` (after the change); otherwise at [try, move] `辺 v - U: U は w と組になっている。w を別の頂点へ移せるか調べる。`, then the recursive call for w, and if it succeeded at [swap] `w が移ったので、v と U を組にする。` (after the change); if a call finds nothing at [fail] `v の相手は見つからなかった。`; last at [end] `最大マッチングの大きさは k。`
Result: k.

## 愚直解
input: { L, R, edges: [{ a, b }] }. Result: the size of the maximum matching, by recursion over the left vertices with a bitmask of used right vertices (skip the vertex or use one of its edges).
