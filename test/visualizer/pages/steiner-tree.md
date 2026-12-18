title: 最小シュタイナー木 (Dreyfus–Wagner の DP)
lead: dp[S][v] =「ターミナルの集合 S と頂点 v を全部つなぐ木の最小の重み」を、S の小さい順に「2 つの木を v で合わせる」と「辺で v を動かす (Dijkstra 法)」で求める。
source: Graph/steiner-tree.hpp
complexity: O(3^K N + 2^K (N + M) log N)

## 定義
重みつき無向グラフと K 個のターミナル (つなぎたい頂点) があるとき、ターミナルを全部つなぐ木 (ほかの頂点は通っても通らなくてもよい) の重みの最小値を求める。K が小さいときは DP で解ける。

dp[S][v] を、ターミナルの集合 S と頂点 v をすべて含む木の重みの最小値とする。そういう木は、v で枝分かれするなら S を 2 つに分けた木 2 本を v で合わせたもの、そうでなければ v から辺を 1 本たどった頂点 u の木に辺を足したものになる。前者は部分集合の列挙で、後者は dp[S][·] を初期値とした Dijkstra 法で求まる。答えは dp[全部][v] の最小値。

## 疑似コード
init|ターミナル t 1 個だけの S: dp[S][t] = 0
merge|S を 2 つに分けて v で合わせる: dp[S][v] = min(dp[T][v] + dp[S − T][v])
dijkstra|dp[S][·] を初期値に Dijkstra 法: dp[S][v] = min(dp[S][u] + w(u, v))
end|dp[全部][v] の最小値が答え

## 用語
ターミナル: 必ずつなぐ頂点。

## 凡例
node done: ターミナル
node cur: いまの S に入るターミナル
cell active: いま求めた行

## 問題
- [Library Checker - Minimum Steiner Tree](https://judge.yosupo.jp/problem/minimum_steiner_tree) このページと同じ問題 (使う辺も答える)
- [ABC364 G - Last Major City](https://atcoder.jp/contests/abc364/tasks/abc364_g) ターミナルを 1 つずつ増やしながら答える
- [ABC395 G - Minimum Steiner Tree 2](https://atcoder.jp/contests/abc395/tasks/abc395_g) ターミナルが 2 個増える質問に答える

## 実装
Input text: first line "N M K" (2 <= N <= 8, 1 <= M <= 14, 1 <= K <= 4, K <= N), second line the K distinct terminals, then M lines "u v w" (0 <= u, v < N, u != v, 1 <= w <= 9), undirected. Write the parser yourself with Viz.fail: 1 行目に「頂点数 辺数 ターミナルの数」を書いてください / 頂点は 2〜8 個、辺は 1〜14 本、ターミナルは 1〜4 個にしてください / 2 行目にターミナルを ${K} 個書いてください (同じものは 1 回) / 辺は「u v 重み」の形で ${M} 行書いてください / 頂点の番号は 0 以上 ${N - 1} 以下にしてください / 重みは 1〜9 にしてください. parse returns { n, terminals, edges: [{ u, v, w }] }. inputHelp: 1 行目に「頂点数 辺数 ターミナルの数」、2 行目にターミナル、続けて無向辺「u v 重み」を 1 行ずつ (0-indexed)。
Presets: 基本の例 (6 8 3 / 0 3 5 / 0 1 3 / 1 2 2 / 2 3 4 / 1 4 1 / 4 5 2 / 2 5 3 / 4 3 6 / 0 5 9); 星形 (5 7 4 / 1 2 3 4 / 0 1 1 / 0 2 1 / 0 3 1 / 0 4 1 / 1 2 3 / 2 3 3 / 3 4 3); つながらない (4 2 2 / 0 3 / 0 1 2 / 2 3 1).
Random: Viz.randomGraph({ n: 6, m: 8, weighted: true, minW: 1, maxW: 9, connected: true }) and K = 3 distinct random terminals.
S is a bit mask over the terminal list (bit i = terminals[i]); process S = 1 .. 2^K - 1 in increasing order; dp values start at Infinity.
Views: graph 'グラフ' (undirected, edge label = w; terminals 'done', the terminals in the current S also 'cur'; node sub = dp[S][v] of the current S ('∞' if infinite)); table 'dp[S][v]' (head = vertices 0..N-1; one row per S named `{${terminals of S joined with ','}}`, null until computed, '∞' for Infinity; the row of the current step 'active'); list '答え' (null until the end).
Steps: per S with one terminal at [init, dijkstra] `S = {${t}}: dp[S][${t}] = 0 から Dijkstra 法で広げる。`; per S with at least 2 terminals at [merge] `S = {${terminals joined with ', '}}: S を 2 つに分けて合わせる。いま一番小さいのは頂点 ${v} の ${value}。` (v = the vertex with the smallest dp after merging, ties: the smaller index; when every value is infinite `どの頂点でも合わせられない。` instead of the second sentence) and then at [dijkstra] `S = {${...}}: 辺をたどって広げる (Dijkstra 法)。`; last at [end] `ターミナル全部の行の最小値は ${ans} (頂点 ${v})。` or `ターミナルを全部つなぐことはできない。`
Result: the minimum weight, or -1.

## 愚直解
input: { n, terminals, edges }. Enumerate every subset of the edges (M <= 14); a subset is valid if all terminals are in one connected component of the graph made of the subset's edges (with K = 1 the empty subset is valid). Result: the smallest total weight of a valid subset, or -1.
