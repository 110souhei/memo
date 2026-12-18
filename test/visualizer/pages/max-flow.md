title: 最大流 (増加路)
lead: 出発点から終点へ、辺の容量を超えずにどれだけ流せるかを、流す・押し戻すをくり返して求める。
source: Graph/max-flow.hpp
complexity: 最短の増加路を選ぶと O(V E^2)。段ごとにまとめて流す Dinic 法なら O(V^2 E)

## 定義
各辺に容量のある有向グラフで、始点 s から終点 t へ流せる量の最大値を求める。途中の頂点では、入る量と出る量が等しくなければならない。

いまの流れに対して、「まだ流せる量 (容量 - 流量)」と「押し戻せる量 (流量)」を辺とみなしたグラフを残余グラフという。残余グラフに s から t への道 (増加路) があれば、その道でいちばん小さい余裕の分だけ流量を増やせる。増加路がなくなったとき、流量は最大になっている。

このとき、残余グラフで s から届く頂点と届かない頂点の間の辺は、全部いっぱいまで流れている。その容量の合計は、s と t を切り離すのに必要な最小の容量 (最小カット) に等しい。

## 疑似コード
init|すべての辺の流量 ← 0
bfs|残余グラフで、s から t への最短の道を BFS で探す
push|    あれば: 道の余裕の最小値 f だけ流し、探すのに戻る
none|    なければ: いまの流量が最大
cut|s から届く頂点と届かない頂点の間の辺が最小カット

## 用語
残余グラフ: いまの流れから、あとどれだけ変えられるかを表すグラフ。
逆向きに通る: すでに流した分を押し戻し、別の道へ回すこと。
最大流最小カット定理: 最大流の値と、最小カットの容量は等しい。

## 凡例
node active: いまの増加路の頂点
node done: 最後に s から届く頂点
edge now: いまの増加路の辺
edge use: 流れている辺
edge done: 最小カットの辺

## 問題
- [ALPC D - Maxflow](https://atcoder.jp/contests/practice2/tasks/practice2_d) マス目を市松模様に分けて流す
- [ABC010 D - 浮気予防](https://atcoder.jp/contests/abc010/tasks/abc010_4) 最小カット
- [ABC205 F - Grid and Tokens](https://atcoder.jp/contests/abc205/tasks/abc205_f) 行と列の間に流す
- [ABC239 G - Builder Takahashi](https://atcoder.jp/contests/abc239/tasks/abc239_g) 頂点を切る最小カット

## 実装
Input: parseGraph weighted, maxN 8, maxM 16, minW 1, maxW 50 (directed, weight = capacity, s = 0, t = n - 1); Viz.fail('頂点は 2 個以上にしてください') if n < 2. inputHelp: 1 行目に「頂点数 辺数」、続けて辺「u v 容量」を 1 行ずつ (0-indexed、有向、8 頂点まで)。始点は 0、終点は最後の頂点。
Presets: 基本の例 (6 9 / 0 1 10 / 0 2 8 / 1 2 3 / 1 3 5 / 2 4 9 / 4 3 4 / 3 5 10 / 4 5 6 / 1 4 2, pos 0(80,220) 1(250,90) 2(250,350) 3(470,90) 4(470,350) 5(640,220)); 押し戻しが起きる (6 7 / 0 1 1 / 0 2 1 / 1 3 1 / 1 4 1 / 2 3 1 / 3 5 1 / 4 5 1, pos 0(80,220) 1(250,90) 2(250,350) 3(470,350) 4(470,90) 5(640,220)); 届かない (4 3 / 0 1 5 / 2 3 4 / 1 0 2).
Random: n 6, m 9, weights 1..10.
BFS over the residual graph in vertex order of discovery; for every vertex try the edges in index order, first as a forward edge (u = v, flow < cap), then as a backward edge (v = v, flow > 0).
Views: graph 'グラフ (流量/容量)' (directed, edge label `${flow}/${cap}`; during a push step the path vertices are 'active' and the path edges have 'now'; every edge with flow > 0 has 'use'; in the last step the vertices reachable from s in the residual graph are 'done' and the edges from a reachable to an unreachable vertex are 'done' instead of 'use'); list '増加路' (vertices of the path, empty if none); list '流量の合計' (one item).
Steps: first at [init] `始点は 0、終点は ${t}。どの辺もまだ流れていない。`; per augmenting path one step at [bfs, push], after the update: `道 ${path joined with ' → '} に ${f} だけ流す。合計は ${total}。` and, if the path uses edges backwards, add ` 辺 ${e.u} → ${e.v} は逆向きに通り、${f} だけ押し戻す。` for each of them; at [bfs, none] `0 から ${t} への道はもうない。最大流は ${total}。`; last at [cut] `0 から届く頂点は ${list}。最小カットの容量は ${capacities joined with ' + '} = ${total}。` (if there is no cut edge: `0 から届く頂点は ${list}。切る辺はなく、最小カットの容量は 0。`)
Result: total.

## 愚直解
input: { n, edges: [{ u, v, w }] } (directed, w = capacity). Result: the minimum over all sets S of vertices that contain 0 and not n - 1 of the sum of w over the edges with u in S and v not in S (enumerate all bitmasks).
