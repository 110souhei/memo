title: オフライン動的連結性 (時間のセグメント木)
lead: 辺がある時刻の区間を、時間軸のセグメント木の O(log Q) 個の頂点に載せる。根から DFS し、入るときに辺をつなぎ、出るときに取り消す。
source: Graph/offline-dynamic-connectivity.hpp
complexity: O(Q log Q log N)

## 定義
辺の追加・削除と「2 頂点がつながっているか」の質問が混ざった列を、先に全部受け取ってまとめて答える。Union-Find は辺の削除ができないが、直前の併合を取り消すこと (Undo) ならできる。

各辺が存在する時刻の区間 [追加, 削除) を求め、時刻を葉にしたセグメント木で、その区間をちょうど覆う O(log Q) 個の頂点に辺を載せる。根から DFS して、頂点に入るときに載っている辺を Undo できる Union-Find でつなぎ、出るときに取り消す。葉 (時刻 t) に着いたときにつながっている辺は、ちょうど時刻 t にある辺なので、その時刻の質問に答えられる。

## 疑似コード
build|各辺の存在する時刻の区間を、ちょうど覆う頂点に載せる
enter|頂点に入る: 載っている辺を Union-Find でつなぐ
query|葉 (時刻 t) に着いた: その時刻の質問に答える
undo|頂点から出る: その頂点でつないだ分を取り消す
end|全部の質問に答えた

## 用語
Undo できる Union-Find: 経路圧縮をせず、併合の記録をスタックに積んで、新しい順に取り消せるようにした Union-Find。

## 凡例
node cur: いまいる頂点
node active: DFS の途中の頂点 (載っている辺がつながっている)
node done: 出た頂点 (木) / 2 頂点以上のまとまり (グラフ、色で区別)
edge use: いまつながっている辺

## 問題
- [Library Checker - Dynamic Graph Vertex Add Component Sum](https://judge.yosupo.jp/problem/dynamic_graph_vertex_add_component_sum) 頂点の値の和も答える
- [ABC264 E - Blackout 2](https://atcoder.jp/contests/abc264/tasks/abc264_e) 削除だけなら、逆から追加すればよい

## 実装
Input: the first line is N (one number, 2..6), then the queries "add u v", "del u v", "conn u v": Viz.parseQueries(text, { forms: ['add u v', 'del u v', 'conn u v'], array: { min: 1, max: 1, lo: 2, hi: 6 }, maxQ: 8 }), N = a[0]. Check with Viz.fail: `頂点の番号は 0 以上 ${N - 1} 以下で、u と v は違うものにしてください`; add only when the edge {u, v} is absent ('すでにある辺は add できません'); del only when it is present ('ない辺は del できません'); at least one conn ('conn を 1 つ以上書いてください'). parse returns { n: N, queries }. inputHelp: 1 行目に頂点数 N (2〜6)。2 行目から「add u v」(辺を足す)、「del u v」(辺を消す)、「conn u v」(つながっているか) を 1 行ずつ (8 個まで)。
Presets: 基本の例 (4 / add 0 1 / add 1 2 / conn 0 2 / del 0 1 / conn 0 2 / add 2 3 / add 0 3 / conn 0 1); 消して足し直す (3 / add 0 1 / conn 0 1 / del 0 1 / conn 0 1 / add 0 1 / conn 0 1); 三角形 (3 / add 0 1 / add 1 2 / add 0 2 / del 0 1 / conn 0 1 / del 1 2 / conn 0 1 / conn 1 2).
Random: N = 4, 8 queries: each one add (a random absent pair) / del (a random present edge) / conn (random u != v), chosen at random among the kinds that are possible; the last query is a conn.
Times are the query indices 0..Q-1. An edge added at time a and deleted at time d lives on [a, d); if never deleted, on [a, Q). Segment tree over the times with size = the smallest power of two >= Q; node k = 1..2*size-1 covers [l, r); put the edge on the nodes that exactly cover its interval (the usual iterative decomposition). DFS from the root, left child first; skip a subtree that contains no conn query (no steps for it). Union-Find with union by size and no path compression.
Views: tree '時間のセグメント木' (nodes k = 1..2*size-1, node index k - 1, parent floor(k / 2) - 1; label = the edges on it as `${u}-${v}` joined with ' ' ('' if none); sub = `${l}-${r - 1}` for inner nodes and `t=${l}` for leaves; the current node 'cur', the nodes on the current DFS path (entered, not yet left) 'active', nodes already left 'done'); graph 'いまのグラフ' (undirected; nodes 0..N-1, 'done' with group = (its Union-Find root) % 8 when its component has at least 2 vertices; edges: every distinct pair that is ever added (in order of the first add), 'use' while it is joined by a node on the current path, '' otherwise); list '答え' (one item per answered conn: `t=${t}: ${'Yes' or 'No'}`).
Steps: first at [build] `各辺を、ある時刻の区間をちょうど覆う頂点に載せる: ${each edge interval as '${u}-${v} は ${a}〜${d - 1}' joined with '、'}。`; when entering a node with edges at [enter] `区間 ${l}〜${r - 1} に入る。${edges joined with ', '} をつなぐ。`; at a leaf with a conn query at [query] `時刻 ${t}: conn ${u} ${v} は${'つながっている' or 'つながっていない'}。` (if the leaf has edges, its enter step comes first); when leaving a node with edges at [undo] `区間 ${l}〜${r - 1} から出る。つないだ ${k} 本を取り消す。`; last at [end] `全部の質問に答えた。`
Result: the answers of the conn queries in time order, each 'Yes' or 'No'.

## 愚直解
input: { n, queries }. Keep a set of edges; add / del change it; for conn u v run a BFS over the current edges. Result: the answers 'Yes' / 'No' in order.
