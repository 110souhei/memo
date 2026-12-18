title: 彩色数 (包除原理)
lead: 頂点の部分集合 S に含まれる独立集合の個数 ind[S] を数え、Σ (−1)^(N−|S|) ind[S]^k > 0 となる最小の k を探す。
source: Graph/chromatic-number.hpp
complexity: O(2^N N)

## 定義
隣り合う頂点が違う色になるように塗るのに要る、最小の色数を求める。k 色で塗れることは、頂点全体を k 個の独立集合 (どの 2 頂点も隣り合わない集合) で覆えることと同じ。

部分集合 S に含まれる独立集合の個数 (空集合も含む) を ind[S] とすると、「S の中の独立集合を k 個選ぶ」方法は ind[S]^k 通り。包除原理で、和集合が全体になる k 個組の個数は Σ_S (−1)^(N−|S|) ind[S]^k になる。これが正になる最小の k が彩色数。ind[S] は、S の一番小さい頂点 v を「使わない」「使う (v の隣も除く)」で分けて、ind[S] = ind[S − v] + ind[S − v − (v の隣)] と O(2^N) で求まる。

## 疑似コード
ind|ind[S] = ind[S − {v}] + ind[S − {v} − (v の隣)] (v は S の一番小さい頂点、ind[空集合] = 1)
count|k = 1, 2, ...: f(k) = Σ_S (−1)^(N−|S|) ind[S]^k を求める
found|f(k) > 0 なら k 色で塗れる。その k が答え

## 用語
独立集合: どの 2 頂点も辺で結ばれていない頂点の集合。

## 凡例
node cur: S の一番小さい頂点 v
node range: S の頂点
cell active: いま求めた値

## 問題
- [Library Checker - Chromatic Number](https://judge.yosupo.jp/problem/chromatic_number) このページと同じ問題
- [ABC187 F - Close Group](https://atcoder.jp/contests/abc187/tasks/abc187_f) 補グラフの彩色数 (クリークへの分割)

## 実装
Input: Viz.parseGraph(text, { maxN: 5, maxM: 10 }) (undirected); Viz.fail('同じ 2 頂点を結ぶ辺は 1 本にしてください') for duplicates. parse returns { n, edges }. inputHelp: 1 行目に「頂点数 辺数」、続けて無向辺「u v」を 1 行ずつ (0-indexed、頂点は 5 個まで)。
Presets: 基本の例 (5 6 / 0 1 / 1 2 / 2 3 / 3 4 / 4 0 / 0 2); 二部グラフ (4 4 / 0 1 / 1 2 / 2 3 / 3 0); 完全グラフ (4 6 / 0 1 / 0 2 / 0 3 / 1 2 / 1 3 / 2 3).
Random: Viz.randomGraph({ n: 5, m: Viz.rand(3, 8) }) (undirected).
S is a bit mask (bit v = vertex v); the table shows ind in rows of 8 masks.
Views: graph 'グラフ' (undirected; in an ind step the vertices of S 'range' and v 'range cur'); table 'ind[S] (S はビットの集合)' (head `+0` .. `+7`; rows r = 0..ceil(2^n / 8) - 1 named `${8 * r}〜`; cell (r, j) = ind[8r + j], null until computed and for masks >= 2^n; the cell computed in this step 'active'); list 'f(k)' (vertical, one item `k = ${k}: ${f}` per computed k).
Steps: first at [ind] `ind[空集合] = 1。`; per non-empty S in increasing order at [ind] `S = {${vertices joined with ', '}}: ${v} を使わない ${a} 個 + 使う ${b} 個 = ${ind}。`; per k at [count] `k = ${k}: f(${k}) = ${f}。0 なので ${k} 色では塗れない。` or, for the first k with f > 0 (the last step), at [count, found] `k = ${k}: f(${k}) = ${f} > 0 なので ${k} 色で塗れる。彩色数は ${k}。`
Result: the chromatic number.

## 愚直解
input: { n, edges }. For k = 1, 2, ..., n try every assignment of k colors to the n vertices (k^n); return the first k with an assignment where no edge joins two vertices of the same color.
