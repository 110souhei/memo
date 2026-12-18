title: 辺を足していく強連結成分 (オフライン)
lead: 辺を順に足すとき、各辺の両端が同じ強連結成分になる時刻を、時刻の分割統治でまとめて求める。
source: Graph/incremental-scc.hpp
complexity: O(N + M log M)

## 定義
辺のない有向グラフに、辺 e0, e1, ..., e(M−1) を順に足していく。どの時点でも強連結成分 (互いに行き来できる頂点の集まり) がわかるようにしたい。

辺 ei の両端が同じ強連結成分に入る最初の時刻を t_i とする (e0〜et を足し終えた時を時刻 t とし、最後まで入らなければ M)。1 度同じ成分になれば、辺を足しても離れない。時刻 t の強連結成分は、t_i ≤ t の辺だけを無向辺と見たときの連結成分に等しい。よって t_i さえ求まれば、小さい順に Union-Find で併合するだけでよい。

全部の t_i は、時刻の分割統治で求める。「t_i が l 以上 r 未満とわかっている辺」の集合について、真ん中の時刻で強連結成分を求め、両端が同じ成分になっていた辺を前半へ、残りを後半へ送る。ライブラリは、すでに同じ成分とわかった頂点を縮約して、1 段の計算量を集合の大きさに抑えている。

## 疑似コード
solve|solve(l, r, E): E は、t が l 以上 r 未満の辺の集合
leaf|  r − l = 1 なら、E の辺の t は全部 l
scc|  m = (l + r) / 2。e0〜e(m−1) を足したグラフの強連結成分を求める
split|  両端が同じ成分の辺 (番号が m 未満) は solve(l, m, ·) へ、残りは solve(m, r, ·) へ
merge|t の小さい順に Union-Find で併合すると、各時刻の強連結成分になる

## 用語
強連結成分: どの 2 頂点も互いに行き来できる、極大な頂点の集まり。
オフライン: 足す辺を先に全部知っていること。

## 凡例
edge use: 張った辺
edge now: いま調べている集合 E の辺
node done: 強連結成分 (色は 2 頂点以上の成分ごと)
cell active: いま決まった t
cell range: いま調べている範囲

## 問題
- [Library Checker - Strongly Connected Components (Incremental)](https://judge.yosupo.jp/problem/incremental_scc) 併合のたびに 2 つの成分の和の積を足す

## 実装
Input: Viz.parseGraph(text, { maxN: 7, maxM: 10 }) (directed, the edges in the order of insertion); Viz.fail('辺は 1 本以上書いてください') if there is no edge. parse returns { n, edges }. inputHelp: 1 行目に「頂点数 辺数」、続けて足す順に有向辺「u v」を 1 行ずつ (0-indexed、7 頂点、10 辺まで)。
Presets: 基本の例 (6 9 / 0 1 / 1 2 / 2 0 / 3 4 / 2 3 / 4 5 / 5 3 / 4 1 / 5 0, pos [[110,110],[110,330],[290,220],[450,220],[610,330],[610,110]]); 最後につながる (4 5 / 0 1 / 1 2 / 2 3 / 0 2 / 3 0, pos [[180,110],[180,330],[540,330],[540,110]]); 閉路がない (4 4 / 0 1 / 1 2 / 0 2 / 2 3, pos [[120,220],[300,90],[420,330],[610,220]]).
Random: Viz.randomGraph({ n: 6, m: 9 }).
solve is first called with l = 0, r = M + 1 and all edges. It is called only for non-empty sets E. Recursion: the left half first. SCCs are computed on the whole graph with the edges e0..e(m-1). Edges of E with index >= m always go to the right half.
Views: graph 'グラフ' (directed, edge label `e${i}`; in a split step: the edges with index < m 'use', the edges of E also 'now', vertices in an SCC with at least 2 vertices 'done' with group = the rank of the SCC ordered by its smallest vertex, the other vertices ''; in a leaf step only the edges of E 'now'; in a merge step for time t: the edges with index <= t 'use', the vertices by the Union-Find components with at least 2 vertices 'done' with group in the same way); table 'solve の範囲' (head = `e${i}` for all edges, rows 下限 l, 上限 r, t: l and r of the last call that contained the edge (0 and M + 1 at first), t null until it is known; the cells l and r of the edges of E 'range'; the t cells set in this step 'active'); list '呼び出し' (the stack of the current calls from the first to the current one as `[${l}, ${r})`; empty in the merge steps).
Steps: per call with r - l = 1 at [solve, leaf] `solve(${l}, ${r}): ${edges joined with ', '} の t は ${l}。` and, if l = M, in addition `最後まで同じ成分にならない。`; per other call at [solve, scc, split] `solve(${l}, ${r}): ${added} を足したグラフで、両端が同じ成分の辺は ${list or 'なし'} (前半へ)。残りは ${list or 'なし'} (後半へ)。` where added = 'e0' if m = 1, otherwise `e0〜e${m - 1}`; then per distinct value t < M in ascending order at [merge] `時刻 ${t}: ${edges with t_i = t joined with ', '} の両端を併合する。強連結成分は ${number of components} 個。`; last at [merge] `e${M - 1} まで足し終えた。強連結成分は ${components as `{${vertices joined with ', '}}` joined with ' '}。`
Write edges as e0, e1, ... in the messages. m is always >= 1 because l < m.
Result: the array t_0, ..., t_{M-1}.

## 愚直解
input: { n, edges: [{ u, v }] } (directed). For every edge i: for t = i, i + 1, ..., M - 1: build the graph of the edges 0..t and check with two DFS whether u reaches v and v reaches u; the first such t is the answer, M if there is none. Result: the array of the answers.
