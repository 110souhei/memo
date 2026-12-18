title: 最小費用流
lead: 残余グラフで費用が最小の道を見つけては流す、をくり返して、決まった量を最小の費用で流す。
source: Graph/min-cost-flow.hpp
complexity: O(F · N M) (最短路を Bellman-Ford 法で求めるとき)

## 定義
有向グラフの各辺に、容量と「1 だけ流したときの費用」がある。始点 s から終点 t へ量 F を流すとき、費用の合計を最小にする問題を最小費用流という。F を流しきれないときは、流せる最大の量まで流す。

流した辺には、同じだけ押し戻せる逆向きの辺 (費用は符号を反対にしたもの) があると考える。これを残余グラフという。残余グラフで s から t への費用が最小の道を見つけ、その道に流せるだけ流す、をくり返すと、各時点で「その量を流す最小の費用」になっている。逆向きの辺の費用は負になるので、ここでは最短路を Bellman-Ford 法で求める (ライブラリはポテンシャルを使い、Dijkstra 法で速くしている)。

## 疑似コード
init|流量 ← 0, 費用 ← 0
path|流量 < F の間: 残余グラフで s から t への費用最小の道を探す
none|    道がなければ: 終わり
push|    d ← min(道の残り容量の最小値, F - 流量) だけ流す。費用 ← 費用 + d × 道の費用
end|流量と費用が答え

## 用語
残余グラフ: 辺にまだ流せる量と、流した分を押し戻せる逆向きの辺を合わせたグラフ。
道の費用: 道の辺の費用の和。逆向きに通る辺は費用の符号が反対になる。

## 凡例
edge use: 流れている辺
edge now: いまの道で通る辺
edge alt: いまの道が逆向きに通る辺 (押し戻す)
node done: 始点と終点
node active: いまの道の頂点

## 問題
- [ACL Practice E - MinCostFlow](https://atcoder.jp/contests/practice2/tasks/practice2_e) コストを「大きい定数 - 値」にして、最大化を最小化に直す
- [Library Checker - Assignment Problem](https://judge.yosupo.jp/problem/assignment) 二部グラフで N だけ流す

## 実装
Input text: first line "N M F" (2 <= N <= 8, 1 <= M <= 14, 1 <= F <= 30), then M lines "u v cap cost" (0 <= u, v < N, u != v, 1 <= cap <= 20, 0 <= cost <= 20). Write the parser yourself with Viz.fail: 1 行目に「頂点数 辺数 流す量」を書いてください / 辺は「u v 容量 費用」の形で ${M} 行書いてください / 頂点の番号は 0 以上 ${N - 1} 以下にしてください / 容量は 1〜20、費用は 0〜20 にしてください. s = 0, t = N - 1. parse returns { n, F, edges: [{ u, v, cap, cost }] }. inputHelp: 1 行目に「頂点数 辺数 流す量」、続けて辺「u v 容量 費用」を 1 行ずつ (0-indexed、有向)。始点は 0、終点は N - 1。
Presets: 基本の例 (4 5 5 / 0 1 4 2 / 0 2 2 2 / 1 2 2 1 / 1 3 3 3 / 2 3 5 1); 押し戻しが起きる (4 5 2 / 0 1 1 1 / 0 2 1 5 / 1 2 1 1 / 1 3 1 5 / 2 3 1 1); 流しきれない (3 2 10 / 0 1 4 1 / 1 2 3 2).
Random: N = 4, M = 5 edges with random u != v, cap 1..3, cost 0..9, F 1..4.
Residual graph: for every input edge i a forward arc (residual cap - flow, cost) and a backward arc (residual flow, -cost). Shortest path: Bellman-Ford from s over the arcs in the order edge 0 forward, edge 0 backward, edge 1 forward, ...; relax only arcs with residual > 0 and strictly smaller distance; repeat until nothing changes. Reconstruct the path from t by the stored previous arc.
Views: graph 'グラフ (流量/容量, 費用)' (directed, the input edges in input order, label `${flow}/${cap}, ${cost}`; edge state 'use' if flow > 0; in a push step the edges of the path 'now' if used forward, 'alt' if used backward (instead of 'use'); node s and t 'done', the inner vertices of the current path 'active'; node sub = the distance from s of the last search, null if unreachable); list '増加路' (vertices of the current path, empty otherwise); list '流量と費用' (two items `流量 ${flow}` and `費用 ${cost}`).
Steps: first at [init] `始点 0 から終点 ${t} へ ${F} 流す。費用が最小の道を探しては流す。`; per augmentation at [path, push] `費用 ${c} の道 ${vertices joined with ' → '} に ${d} 流す。流量は ${flow}、費用は ${cost}。` followed, for every edge used backward, by `辺 ${u} → ${v} は逆向きに通り、${d} だけ押し戻す。`; if no path is left before F is reached at [path, none] `残余グラフに 0 から ${t} への道がない。流せるのは ${flow} まで。`; last at [end] `流量 ${flow}、費用の合計 ${cost}。`
Result: { flow, cost }.

## 愚直解
input: { n, F, edges: [{ u, v, cap, cost }] }, s = 0, t = n - 1. Enumerate every integer flow assignment f_i in 0..cap_i of all edges (the product of (cap + 1) is small); keep the assignments with flow conservation at every vertex other than s and t and net outflow of s between 0 and F; among them take the largest net outflow, and for it the smallest total cost Σ f_i cost_i. Result: { flow, cost }.
