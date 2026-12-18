title: K 番目までの最短路 (Eppstein の考え方)
lead: 最短路から外れる辺の「遠回りの量」を求めておくと、歩道の長さは、最短の長さに遠回りの量を足したものになる。
source: Graph/k-shortest-walk.hpp
complexity: O((N + M) log N + K log K)

## 定義
重みつき有向グラフで、s から t への歩道の長さを短い順に K 個求める。歩道は、同じ頂点や辺を何度通ってもよい。

各頂点から t までの最短距離 d を求め、最短路の次の辺を 1 本ずつ選んで木 (最短路木) にする。木にない辺 u → v を通ると、最短の場合より δ = w + d[v] − d[u] (0 以上) だけ長くなる。s から t への歩道は、途中で通る「木にない辺」の列と 1 対 1 に対応し、その長さは d[s] + δ の和になる。木にない辺の間は、木の辺をたどるしかないからである。

そこで、木にない辺の列を δ の和の小さい順に取り出していく。優先度付きキューから列を 1 つ取り出したら、その続きに 1 本加えた列を入れる。

ライブラリは、頂点ごとに「木をたどる途中で使える辺」のヒープを永続化して持ち、1 回に入れる候補を 4 個以下にしている。このページでは、加えられる辺を全部入れる簡単な形で見せる。

## 疑似コード
dist|全部の頂点から t への最短距離 d と、最短路木を求める
delta|木にない辺 u → v の遠回りの量 δ = w + d[v] − d[u]
push0|空の列 (最短路) を、長さ d[s] でキューに入れる
pop|K 回: 長さが最小の列を取り出す。これが次に短い歩道
push|  最後に入った頂点から木をたどる途中の、木にない辺それぞれを列に加えて、キューに入れる
end|取り出した順に、短い歩道が並ぶ

## 用語
歩道: 辺をつないだ道。同じ頂点や辺を何度通ってもよい。
最短路木: 各頂点について、t への最短路の次の辺を 1 本選んだもの。

## 凡例
edge use: 最短路木の辺
edge now: 取り出した歩道の辺
edge alt: 取り出した歩道が通る、木にない辺
node active: 取り出した歩道の頂点
cell active: いまキューに入れた列

## 問題
- [Library Checker - K-Shortest Walk](https://judge.yosupo.jp/problem/k_shortest_walk) そのまま解ける
- [ABC123 D - Cake 123](https://atcoder.jp/contests/abc123/tasks/abc123_d) ケーキ 1 個を多重辺 1 本にすると、K 番目までの歩道になる

## 実装
Input text: first line "N M s t K" (2 <= N <= 7, 1 <= M <= 12, 1 <= K <= 8), then M lines "u v w" (directed, u != v, 1 <= w <= 9, parallel edges allowed). Write the parser yourself with Viz.fail: 1 行目に「N M s t K」を書いてください (N は 2〜7、M は 1〜12、K は 1〜8) / s と t は 0〜${N - 1} にしてください / 辺は「u v 重み」の形で ${M} 行書いてください / 頂点は 0〜${N - 1}、自己ループはなし、重みは 1〜9 にしてください. parse returns { n, s, t, k, edges: [{ u, v, w }] }. inputHelp: 1 行目に「頂点数 辺数 s t K」、続けて有向辺「u v 重み」を 1 行ずつ (0-indexed、7 頂点、12 辺、K は 8 まで)。
Presets: 基本の例 (5 8 0 4 6 / 0 1 2 / 0 2 5 / 1 2 1 / 1 3 4 / 2 3 2 / 2 4 6 / 3 4 1 / 3 1 3, pos [[80,220],[250,90],[250,350],[470,90],[620,300]]); 閉路を回る (3 3 0 2 5 / 0 1 1 / 1 2 2 / 1 0 1, pos [[120,220],[360,220],[600,220]]); 足りない (4 4 0 3 5 / 0 1 2 / 0 2 3 / 1 3 4 / 2 3 1, pos [[90,220],[340,90],[340,350],[600,220]]).
Random: n = 6, 10 edges from Viz.randomGraph({ n: 6, m: 10, weighted: true, minW: 1, maxW: 7 }) (only its edge lines), s = 0, t = 5, K = 6.
Distances: Dijkstra (or Bellman–Ford) on the reversed graph from t; d = Infinity if t cannot be reached. next[u] for u != t with finite d: the edge u → v with the smallest index and w + d[v] = d[u]. Tree edges = the next edges. Non-tree edges with d[v] finite are usable; their δ = w + d[v] - d[u].
A candidate = { len, side: [edge indices], last }, last = the vertex after the last side edge (s for the empty list). Extension of a candidate: walk from last along the next edges up to and including t; for every vertex on the way, every usable non-tree edge that starts there gives a new candidate (len + δ, side + edge, the head of the edge). Queue order: len, then the order of insertion.
The walk of a candidate: cur = s; for every side edge e: follow the tree edges from cur until cur = the start vertex of e, then take e; at the end follow the tree edges to t.
Views: graph 'グラフ' (directed, edge label `${w}`, node sub `d${d[v]}` or '∞' from the dist step on (null before); tree edges 'use' from the dist step on; in a pop step and the push step after it the vertices of the walk 'active', its tree edges 'use now', its side edges 'alt now'); table '木にない辺' (head = `${u}→${v}` for every edge index in order, row δ: null before the delta step, then δ for usable non-tree edges, null for the tree edges and unusable edges); list 'キュー (長さ: 加えた辺)' (vertical; every waiting candidate in the order of the queue as `${len}: ${side edges as `${u}→${v}` joined with ', ', or '最短路' for the empty list}`, at most the first 8 items; the candidates pushed in this step 'active'); list '短い順の長さ' (the lengths found so far).
Steps: at [dist] `各頂点から ${t} への最短距離を求める。${s} からは ${d[s]}。` (if t cannot be reached from s: `${s} から ${t} へは行けないので、歩道はない。` and then directly the last step); at [delta] `木にない辺を通ったときの遠回りの量 δ を求める。${u}→${v} なら ${w} + ${d[v]} − ${d[u]} = ${δ}。` for the first usable non-tree edge (none: `木にない辺で、使えるものはない。`); at [push0] `最短路を長さ ${d[s]} でキューに入れる。`; per round at [pop] `${i} 番目に短い歩道は長さ ${len}: ${vertices of the walk joined with ' → '}。`, then (not after the K-th one) at [push] `木にない辺を 1 本加えた列を ${c} 個、キューに入れる。` (c = 0: `加えられる、木にない辺はない。`); last at [end] `K = ${K} 個見つかった。` or, if the queue was empty before, `キューが空になった。歩道は全部で ${count} 個。`
Result: the array of the lengths found (at most K numbers).

## 愚直解
input: { n, s, t, k, edges: [{ u, v, w }] } (directed, 1 <= w <= 9). cnt[L][v] = the number of walks of total length exactly L from s to v (as edge sequences; cnt[0][s] = 1), cnt[L][v] = sum over the edges u → v of cnt[L - w][u], capped at 1000, for L = 0..700. Go through L in ascending order and append L min(cnt[L][t], remaining) times until k lengths are collected. Result: the array of at most k lengths.
