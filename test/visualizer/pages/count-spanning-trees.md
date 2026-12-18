title: 全域木の個数 (行列木定理)
lead: 次数と辺の本数を並べたラプラシアン行列から 1 行 1 列を除き、行列式を求めると、全域木の個数になる。
source: Math/count-spanning-trees.hpp
category: Graph
complexity: O(N^3 + M)

## 定義
無向グラフの辺のうち N − 1 本を選んで、全部の頂点をつないだものを全域木という。全域木の選び方の個数を求める。多重辺は別の辺として数える。

ラプラシアン行列 L を、対角 L[v][v] が頂点 v の次数、それ以外の L[u][v] が −(u と v を結ぶ辺の本数) の行列とする。行列木定理 (Kirchhoff) によると、L から同じ番号の行と列を 1 つずつ除いた行列の行列式が、全域木の個数に等しい。どの番号を除いても同じ値になる。

行列式は掃き出し法で求める。ある行の定数倍を別の行から引いても行列式は変わらない。対角より下を全部 0 にすれば、対角の積が行列式になる。個数は大きくなるので、競技プログラミングでは素数で割った余りで計算する。このページでは分数のまま計算する。

## 疑似コード
edge|辺 u-v ごとに: L[u][u] と L[v][v] に 1 を足し、L[u][v] と L[v][u] から 1 を引く
drop|最後の行と列を除く
pivot|対角 k = 0, 1, ... の順に:
sweep|  下の各行から k 行目の定数倍を引いて、k 列目の対角より下を 0 にする
det|対角の積が全域木の個数

## 用語
全域木: 全部の頂点をつなぐ、閉路のない辺の選び方。
ラプラシアン行列: 対角に次数、ほかに −(辺の本数) を並べた行列。

## 凡例
edge now: いま足した辺
node cur: いま足した辺の端
cell active: いま変わった値
cell cur: 掃き出しに使う対角
cell done: 決まった対角
cell off: 除いた行と列

## 問題
- [Library Checker - Counting Spanning Trees (Undirected)](https://judge.yosupo.jp/problem/counting_spanning_tree_undirected) そのまま解ける
- [ABC253 Ex - We Love Forest](https://atcoder.jp/contests/abc253/tasks/abc253_h) 頂点の部分集合ごとに全域木を数え、それを組み合わせて森を数える

## 実装
Input: Viz.parseGraph(text, { maxN: 6, maxM: 10 }) (undirected, parallel edges allowed); Viz.fail('頂点は 2 個以上にしてください') if n < 2. parse returns { n, edges }. inputHelp: 1 行目に「頂点数 辺数」、続けて無向辺「u v」を 1 行ずつ (0-indexed、頂点は 2〜6 個、辺は 10 本まで、多重辺も可)。
Presets: 基本の例 (4 5 / 0 1 / 1 2 / 2 3 / 3 0 / 0 2, pos [[180,100],[180,330],[480,330],[480,100]]); 全部つながる (4 6 / 0 1 / 0 2 / 0 3 / 1 2 / 1 3 / 2 3, pos [[360,70],[180,360],[540,360],[360,250]]); 多重辺 (3 4 / 0 1 / 0 1 / 1 2 / 2 0); つながっていない (4 3 / 0 1 / 1 2 / 2 0).
Random: Viz.randomGraph({ n: 5, m: 7, connected: true, simple: true }).
Exact arithmetic with reduced fractions [p, q], q > 0. Show a fraction as an integer or `${p}/${q}`.
Elimination on the first n - 1 rows and columns for k = 0..n-2: if L[k][k] = 0 the determinant is 0 (for a Laplacian the rest of the column is 0 too, no row exchange is needed): stop. Otherwise for every row i > k with L[i][k] != 0: factor f = L[i][k] / L[k][k], L[i][j] -= f * L[k][j] for j >= k (j <= n - 2).
Views: graph 'グラフ' (undirected; in an edge step the edge 'now' and its ends 'cur'; nothing in the other steps); table 'ラプラシアン行列' (head 0..n-1, rows `${v}`, all n rows and columns: before the first edge all values 0; in an edge step the 4 changed cells 'active'; from the drop step on the last row and the last column 'off'; in a sweep step the diagonal cell k 'cur' and all cells changed in this step 'active'; the diagonal cells with a smaller index 'done'; in the last step all n - 1 diagonal cells 'done'); list '対角の積' (empty until the det step; then the diagonal values in order as items).
Steps: first at [] `${n} 頂点の行列を 0 で始める。`; per edge at [edge] `辺 ${u}-${v}: ${u} と ${v} の次数を 1 増やし、${u} 行 ${v} 列と ${v} 行 ${u} 列から 1 を引く。`; at [drop] `最後の行と列 (頂点 ${n - 1}) を除く。`; per k at [pivot, sweep]: if some rows change `対角 ${k} は ${value}。下の行の ${k} 列目を 0 にする。`, if no row changes `対角 ${k} は ${value}。下に消す値はない。`, if the diagonal is 0 `対角 ${k} が 0 なので、行列式は 0。` (then go to the det step); last at [det] `対角の積は ${values joined with ' × '} = ${count}。全域木は ${count} 個。` (if a diagonal was 0: `行列式は 0。グラフがつながっていないので、全域木はない。`)
Result: the count (an integer).

## 愚直解
input: { n, edges: [{ u, v }] } (undirected multigraph). Enumerate every subset of n - 1 edges (bitmask), check with a union-find that it has no cycle, count these subsets. Result: the count.
