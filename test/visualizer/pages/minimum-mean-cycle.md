title: 平均の最小な閉路 (Karp のアルゴリズム)
lead: 「ちょうど k 本の辺を使って v に着く歩道の最小の重み」 d_k(v) を表にすると、閉路の平均の最小値が min_v max_k (d_N(v) − d_k(v)) / (N − k) で求まる。
source: Graph/minimum-mean-cycle.hpp
complexity: O(NM)

## 定義
有向グラフの閉路の平均 (重みの和 ÷ 辺の数) の最小値を求める。

d_k(v) を、どこから始めてもよい、ちょうど k 本の辺を使って v で終わる歩道の重みの最小値とする (d_0(v) = 0、行けなければ ∞)。Karp の定理によると、閉路の平均の最小値は min_v max_{0≤k<N} (d_N(v) − d_k(v)) / (N − k) (d_N(v) が ∞ の v は除く)。N 本の辺を使う歩道は必ず閉路を含むので、それを取り除いた歩道と比べる、という考え方である。表は辺を 1 本ずつ延ばして O(NM) で作れる。

## 疑似コード
init|d_0(v) = 0 (どこから始めてもよい)
step|k = 1..N: d_k(v) = min over 辺 u → v of d_{k−1}(u) + w
ratio|d_N(v) が有限の v ごとに、max over k of (d_N(v) − d_k(v)) / (N − k) を求める
end|その最小値が答え (閉路がなければ答えはない)

## 用語
歩道: 同じ頂点や辺を何度通ってもよい道。

## 凡例
cell active: いま求めた行 / max を与える d_k(v)
cell range: 比べている列
node cur: 値を求めている頂点

## 問題
- [ABC324 F - Beautiful Path](https://atcoder.jp/contests/abc324/tasks/abc324_f) 比の最大化 (閉路ではなく DAG の道で、二分探索で解く)

## 実装
Input: Viz.parseGraph(text, { maxN: 6, maxM: 12, weighted: true, minW: -9, maxW: 9, loops: true }) (directed). parse returns { n, edges }. inputHelp: 1 行目に「頂点数 辺数」、続けて有向辺「u v 重み」を 1 行ずつ (0-indexed、重みは -9〜9、u = v の辺は長さ 1 の閉路)。
Presets: 基本の例 (4 6 / 0 1 2 / 1 2 3 / 2 0 1 / 1 3 -1 / 3 1 4 / 2 3 5); 負の閉路 (3 4 / 0 1 -2 / 1 2 1 / 2 0 -2 / 1 0 3); 自己ループだけ (3 3 / 0 1 1 / 1 1 4 / 1 2 0); 閉路がない (3 2 / 0 1 1 / 1 2 2).
Random: Viz.randomGraph({ n: 4, m: 6, weighted: true, minW: -5, maxW: 9 }) (directed).
Fractions: keep the values as reduced fractions p/q with q > 0; show an integer as is and others as `${p}/${q}` (the sign in front, '-3/2').
Views: graph 'グラフ' (directed; edge label = w; node sub = d_k(v) of the last computed row ('∞' if infinite); in a ratio step v 'cur'); table 'd_k(v): ちょうど k 本で v に着く最小の重み' (head = vertices 0..n-1; rows named `k=${k}` for k = 0..n; null until computed, '∞' if unreachable; the row computed in a step step 'active'; in a ratio step the cells of column v 'range' and the cell of the maximizing k 'active'); list '各頂点の値' (vertical; one item per finished v: `${v}: ${value}`, or `${v}: なし` when d_n(v) is ∞).
Steps: first at [init] `k = 0: どの頂点も d_0 = 0 (どこから始めてもよい)。`; per k at [step] `k = ${k}: 辺を 1 本延ばして、d_${k}(v) = min(d_${k - 1}(u) + w)。`; per vertex at [ratio] `頂点 ${v}: (${dN} − d_k(${v})) / (${n} − k) の最大は k = ${k} のときの ${value}。` or `頂点 ${v}: d_${n}(${v}) が ∞ なので除く。` (in the max, k with d_k(v) = ∞ are skipped; ties: the smallest k); last at [end] `閉路の平均の最小値は ${answer}。` or `閉路がない。`
Result: the minimum mean as a string: an integer like '-1' or a reduced fraction like '3/2' or '-3/2'; null when there is no cycle.

## 愚直解
input: { n, edges } (directed, self-loops allowed). Enumerate every simple cycle (DFS from each start vertex s that visits only vertices > s and closes back at s; a self-loop is a cycle of length 1; parallel edges give separate cycles). The mean = (sum of weights) / (number of edges); take the minimum as an exact fraction. Result: the reduced fraction string ('-1', '3/2', '-3/2'), or null when there is no cycle.
