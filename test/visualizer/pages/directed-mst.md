title: 最小全域有向木 (Chu–Liu/Edmonds 法)
lead: 各頂点に入る最小の辺を選び、閉路ができたら 1 つの頂点に縮めて選び直す。閉路がなくなるまでくり返す。
source: Graph/directed-mst.hpp
complexity: O(M log N) (このページは素直な O(NM))

## 定義
有向グラフと根 r について、r からすべての頂点へ行ける全域木 (r 以外の各頂点に入る辺がちょうど 1 本) のうち、重みの和が最小のものを求める。無向グラフと違って、辺を重みの順に貪欲に選ぶだけでは求まらない。

まず r 以外の各頂点に入る最小の辺を選ぶ。閉路がなければそれが答え。閉路があれば、閉路を 1 つの頂点に縮め、閉路に入る辺 x → v の重みから「v に入る辺として選んでいた重み」を引く。縮めたグラフで選び直すと、閉路のどこか 1 か所で入り方を取り替えた差額を払うことになる。これを閉路がなくなるまでくり返す。ライブラリは入る辺を併合できるヒープで持ち、O(M log N) にする。

## 疑似コード
minin|根以外の各頂点に入る、重み最小の辺を選び、その重みを答えに足す
none|  入る辺がない頂点があれば、全域有向木はない
cycle|選んだ辺に閉路があれば、閉路を 1 つの頂点に縮める
reweight|  閉路に入る辺 x → v の重みから、v で選んだ辺の重みを引く
done|閉路がなければ終わり
end|足した重みの合計が答え

## 凡例
edge use: 各頂点に入る最小の辺 (いまの段階)
edge off: 縮めた頂点の内側の辺
node done: 1 つに縮めた頂点 (色でまとまりを区別)
node active: 根

## 問題
- [Library Checker - Directed MST](https://judge.yosupo.jp/problem/directedmst) このページと同じ問題 (使う辺も答える)
- [ABC256 E - Takahashi's Anguish](https://atcoder.jp/contests/abc256/tasks/abc256_e) 各頂点から出る辺が 1 本だけのグラフで、閉路ごとに最小の辺を捨てる

## 実装
Input: Viz.parseGraph(text, { maxN: 8, maxM: 16, weighted: true, minW: 0, maxW: 20 }) (directed); root = 0. parse returns { n, edges }. inputHelp: 1 行目に「頂点数 辺数」、続けて有向辺「u v 重み」を 1 行ずつ (0-indexed、重みは 0〜20)。根は 0。
Presets: 基本の例 (5 8 / 0 1 5 / 0 2 9 / 1 2 2 / 2 3 3 / 3 1 1 / 3 4 4 / 0 4 10 / 4 2 6); 閉路が 2 つ (6 9 / 0 1 8 / 1 2 1 / 2 1 2 / 0 3 7 / 3 4 1 / 4 3 1 / 2 5 3 / 5 4 2 / 4 5 9); 届かない頂点 (4 3 / 0 1 1 / 1 2 1 / 3 2 1).
Random: Viz.randomGraph({ n: 5, m: 9, weighted: true, minW: 1, maxW: 9 }) (directed).
Run (classic O(NM)): work on copies of the edges, each with its input index, current ends cu, cv (super vertex ids, initially u, v) and current weight cw; root id r = 0; m = n super vertices. Repeat: for every super vertex v != r, inW[v] = the smallest cw among the edges with cu != cv and cv = v (ties: the smaller input index), inE[v] = that edge; if some v != r has none, stop with -1. res += Σ inW over v != r. Find the cycles of the chosen edges (follow inE backwards from every vertex). If there are none, stop with res. Otherwise give every cycle a new id 0, 1, ... and every other super vertex its own new id; for every edge with different new ends: cw -= inW[old cv]; then cu, cv = the new ids; r = the new id of r. Keep for every original vertex the id of its super vertex.
Views: graph 'グラフ' (directed, the input edges in input order; label = cw, or '' when both ends are in the same super vertex; edge state 'off' for those, 'use' for the chosen edges inE of the current stage; node state: the root 'active'; vertices inside a super vertex that holds at least 2 original vertices 'done' with group = (super vertex id) % 8); list '答え' (one item: res).
Steps: per stage at [minin] `段階 ${k}: 根以外の各頂点に入る最小の辺を選ぶ。重みの和 ${s} を足して ${res}。` (if a super vertex has no incoming edge instead at [minin, none] `頂点 ${v} に入る辺がないので、全域有向木はない。` with v = its smallest original vertex, and stop); if there are cycles at [cycle, reweight] `${cycles, each as '{a, b, c}' with its original vertices sorted, joined with '、'} を 1 つの頂点にまとめる。閉路に入る辺の重みから、入った先で選んでいた辺の重みを引く。`; when there is no cycle at [done] `選んだ辺に閉路はない。`; last at [end] `最小全域有向木の重みは ${res}。` or `全域有向木はない。`
Result: the minimum total weight, or -1.

## 愚直解
input: { n, edges }, root 0. For every vertex v != 0 choose one incoming edge (an edge with v as its head, not a self-loop), in all combinations (backtracking); a choice is valid if from every vertex, following the chosen incoming edges to their tails reaches 0 without repeating a vertex. Result: the smallest total weight of a valid choice, or -1 if there is none (also when some vertex has no incoming edge).
