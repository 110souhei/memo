title: 最小共通祖先 (LCA、ダブリング)
lead: 根つき木の 2 頂点に共通する祖先のうち、いちばん深いものを、2 のべき乗ずつ上る表を使って求める。
source: Graph/lca.hpp
branch: tree
category: Tree
complexity: 前計算 O(N log N), 1 回の質問 O(log N)

## 定義
根つき木の頂点 u, v について、両方の祖先 (自分自身も含む) である頂点のうち、いちばん深いものを最小共通祖先 (Lowest Common Ancestor) という。u と v を結ぶパスは LCA を通るので、2 頂点の距離は depth[u] + depth[v] - 2 × depth[LCA] と求まる。

各頂点の 2^k 個上の祖先を表 up[k][v] に作っておく。2^k 個上は、2^(k-1) 個上のさらに 2^(k-1) 個上なので、小さい k から順に作れる。どんな高さも 2 のべき乗の和なので、O(log N) 回で上れる。

質問では、まず深い方を上げて深さをそろえる。次に、上った先が違う間だけ、大きい歩幅から順に両方を上げる。すると、2 つは LCA のすぐ下で止まる。

## 疑似コード
table|up[0][v] ← v の親, up[k][v] ← up[k-1][up[k-1][v]]
|
|LCA(u, v):
level|    深い方を、深さの差の分だけ上げる
same|    u = v なら: それが答え
jump|    k を大きい方から順に: up[k][u] ≠ up[k][v] なら、両方を 2^k 上げる
ans|    u の親が答え

## 用語
祖先: 根へ向かってたどったときに通る頂点。
ダブリング: 1, 2, 4, 8, ... 回分の移動を前もって計算しておく方法。

## 凡例
node cur: いまの u と v
node range: 通った頂点
node done: 答え (LCA)
cell active: いま使ったマス

## 問題
- [Library Checker - Lowest Common Ancestor](https://judge.yosupo.jp/problem/lca) そのまま
- [ABC014 D - 閉路](https://atcoder.jp/contests/abc014/tasks/abc014_4) 2 頂点の距離を求める
- [Library Checker - Jump on Tree](https://judge.yosupo.jp/problem/jump_on_tree) パスの k 番目の頂点

## 実装
Input: parseQueries forms ['lca u v'], array { min 1, max 14, lo 0, hi 13 } (the array gives the parents of the vertices 1, 2, ..., so n = a.length + 1 and vertex 0 is the root), maxQ 5. Check a[i] <= i for every i (parent of vertex i + 1 must be smaller than i + 1), else Viz.fail('頂点 i の親は i より小さい番号にしてください'); u, v < n else Viz.fail(`頂点の番号は 0 以上 ${n - 1} 以下にしてください`). parse returns { parent: [-1, ...a], queries }. inputHelp: 1 行目に頂点 1, 2, 3, ... の親を順に書く (根は 0、親は自分より小さい番号、15 頂点まで)。2 行目から「lca u v」を 1 行ずつ。
Presets: 基本の例 (0 0 1 1 2 3 3 5 6 8 9 / lca 10 7 / lca 11 4 / lca 8 9); 一本道 (0 1 2 3 4 5 6 7 / lca 8 3 / lca 5 5); 質問が遠い (0 0 1 3 4 5 2 7 8 9 / lca 6 10 / lca 10 8).
Random: 11 parents, parent of vertex i random in max(0, i - 4)..i - 1, 2 queries.
LOG = number of rows, the smallest with 2^LOG > max depth, at least 1.
Views: tree '木 (根は頂点 0)' (per query: start and passed vertices 'range', the current u and v 'cur', the answer 'done'; node sub = depth); table 'up[k][v] (2^k 個上の祖先)' (head = vertices, row k named `k = ${k}`, null if there is no such ancestor; in a level or jump step the cells that were used are 'active'); list '答え' (state done).
Steps: first at [table] `2^k 個上の祖先の表を作る。深さは最大で ${D}。`; per query: at [level] `lca ${u} ${v}: 深さは ${depth u} と ${depth v}。` followed by `同じなので、そのまま。` or `深い ${a} を ${diff} 個上げて ${b} にする。` (after the move; all powers in one step); if equal at [same] `2 つが同じ頂点 ${x} になったので、LCA は ${x}。`; else for k from LOG - 1 down to 0 one step at [jump]: `k = ${k}: 2^${k} 個上は ${p} と ${q} で違うので、両方を上げる。` (after the move) or `k = ${k}: 2^${k} 個上は同じか、木の外なので、上げない。`; then at [ans] `${u2} と ${v2} の親 ${x} が LCA。`; last at [] `全部の質問に答えた。`
Result: the array of the answers.

## 愚直解
input: { parent: array (parent[0] = -1), queries: [{ kind: 'lca', args: [u, v] }] }. Result: for every query the deepest common ancestor (a vertex is its own ancestor): collect the ancestors of u in a set, walk up from v.
