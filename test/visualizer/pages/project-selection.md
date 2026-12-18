title: 燃やす埋める (最小カット)
lead: 0/1 の変数に「x_i = 0 なら a」「x_u = 0 かつ x_v = 1 なら c」のような費用をつけ、合計の最小値を最小カットで求める。
source: Graph/project-selection.hpp
complexity: 最大流 1 回分

## 定義
N 個の変数 x_0, ..., x_{N−1} がそれぞれ 0 か 1 をとり、次の 2 種類の費用の和を最小にしたい。1 つは変数 1 個の費用で、x_i = 0 なら a、または x_i = 1 なら a かかる。もう 1 つは変数 2 個の費用で、x_u = 0 かつ x_v = 1 なら c (c ≥ 0) かかる。

始点 s と終点 t を足し、x_i = 0 を「s の側」、x_i = 1 を「t の側」と読む。「x_i = 1 なら a」は辺 s → i (容量 a)、「x_i = 0 なら a」は辺 i → t (容量 a)、「x_u = 0 かつ x_v = 1 なら c」は辺 u → v (容量 c) にすると、割り当てで切られる辺の容量の和がちょうど費用になる。なので費用の最小値は s-t 最小カット、つまり最大流の値。利益は負の費用として、定数をずらして入れる。

## 疑似コード
build|費用の項を辺にする: x_i = 1 なら a → s → i、x_i = 0 なら a → i → t、(x_u, x_v) = (0, 1) なら c → u → v
flow|残余グラフで s から t への道を探して流す (くり返す)
cut|流せなくなったら、s から行ける頂点を x = 0、残りを x = 1 にする
end|流した量 = 切れる辺の容量の和 = 費用の最小値

## 凡例
edge now: 流す道
edge use: 流れている辺
edge done: 最小カットで切れる辺
node active: x = 0 (s の側) になる変数

## 問題
- [ABC193 F - Zebraness](https://atcoder.jp/contests/abc193/tasks/abc193_f) 市松模様に塗り替えると、同じ色が隣り合う費用になる
- [ABC259 G - Grid Card Game](https://atcoder.jp/contests/abc259/tasks/abc259_g) 行と列を選ぶ。両方選ぶと困る組に大きな費用をつける
- [ARC085 E - MUL](https://atcoder.jp/contests/arc085/tasks/arc085_c) 「i を割ったら倍数も割る」を無限の費用で表す

## 実装
Input: the first line is N (1..5), then the terms "zero i a" (cost a if x_i = 0), "one i a" (cost a if x_i = 1), "pair u v c" (cost c if x_u = 0 and x_v = 1): Viz.parseQueries(text, { forms: ['zero i a', 'one i a', 'pair u v c'], array: { min: 1, max: 1, lo: 1, hi: 5 }, maxQ: 10 }), N = a[0]. Check with Viz.fail: `変数の番号は 0 以上 ${N - 1} 以下にしてください`, '費用は 0〜9 にしてください', 'pair の u と v は違うものにしてください'. parse returns { n: N, terms: queries }. inputHelp: 1 行目に変数の個数 N (1〜5)。2 行目から「zero i a」(x_i = 0 なら a)、「one i a」(x_i = 1 なら a)、「pair u v c」(x_u = 0 かつ x_v = 1 なら c) を 1 行ずつ (費用は 0〜9)。
Presets: 基本の例 (3 / zero 0 5 / one 0 2 / zero 1 1 / one 1 4 / one 2 3 / zero 2 6 / pair 0 1 2 / pair 2 1 3); 一列に並べる (4 / one 0 9 / zero 3 9 / pair 0 1 3 / pair 1 2 1 / pair 2 3 4 / zero 1 2 / one 2 2); 全部よけられる (2 / zero 0 1 / one 1 1).
Random: N = 3, 6 terms of random kinds with random variables and costs 0..9 (pair with u != v).
Network: vertices 0..N-1 are the variables, s = N, t = N + 1; one arc per term in input order (zero i a: i -> t; one i a: s -> i; pair u v c: u -> v), parallel arcs allowed, arcs of capacity 0 are drawn too. Max flow: Edmonds–Karp (BFS from s, arcs in order, shortest augmenting path); each augmentation is one step. After the flow, S = the vertices reachable from s in the residual graph.
Views: graph 'ネットワーク' (directed; nodes: variable i with label `x${i}`, s with label 's', t with label 't'; every node has pos: s [70, 220], t [650, 220], variable i [360, 60 + i * 320 / (N - 1)] (one variable: [360, 220]); edge label `${flow}/${cap}`; edge state 'use' when flow > 0, 'now' for the edges of the path in a flow step, 'done' for the cut edges (from S to the rest) from the cut step on; node state from the cut step on: the variables in S 'active'); list '流した量' (one item: the total flow so far); list '割り当て' (from the cut step on one item per variable `x${i} = ${0 or 1}`, empty before).
Steps: first at [build] `費用の項 ${k} 個を辺にする。`; per augmentation at [flow] `道 ${path joined with ' → ' using 始点, 終点, x0, ...} に ${d} 流す。流した量は ${F}。`; then at [cut] `もう流せない。s から行ける ${variables like 'x0, x2'} を 0、残りを 1 にする。` (when none `もう流せない。s から行ける変数はないので、全部を 1 にする。`); last at [end] `費用の最小値は ${F}。`
Result: the minimum total cost.

## 愚直解
input: { n, queries: [{ kind, args }] }. Try all 2^n assignments; zero i a adds a when x_i = 0, one i a adds a when x_i = 1, pair u v c adds c when x_u = 0 and x_v = 1. Result: the minimum total.
