title: Union-Find
lead: グループを 1 つにまとめることと、同じグループかの判定を、木の根を比べるだけで高速に行う。
source: union-find
category: DataStructure
complexity: 1 回あたり O(α(N)) (ならし。ほぼ定数)

## 定義
N 個の要素をグループに分けて管理し、2 つのグループを 1 つにまとめる操作と、2 つの要素が同じグループかを調べる操作を行うデータ構造。素集合データ構造ともいう。

グループごとに 1 本の木を作り、根をグループの代表にする。同じグループかどうかは、根が同じかで判定する。まとめるときは、片方の根をもう片方の根の子にする。

木が深いと遅くなるので、2 つの工夫をする。小さい木を大きい木の下につなぐ (union by size) と、深さは log N 以下になる。根を探した道の頂点を、直接根につなぎ直す (経路圧縮) と、次からすぐに根へ着く。

## 疑似コード
init|par[v] ← v, size[v] ← 1    (全員が 1 人のグループ)
|
|根(v):
climb|    par[v] = v になるまで親へ進む
comp|    通った頂点の親を、全部その根にする
|
|まとめる(u, v):
find|    u ← 根(u), v ← 根(v)
eq|    u = v なら: すでに同じグループ
link|    小さい木の根の親を、大きい木の根にする
|
|同じか(u, v):
same|    根(u) = 根(v) か

## 用語
根: 親が自分自身の頂点。グループの代表。
union by size: 頂点の個数が少ない木を、多い木の下につなぐこと。
経路圧縮: 根を探すときに通った頂点を、根の直接の子にすること。

## 凡例
node cur: いま見ている頂点
node active: 根を探した道
node done: 根 (色はグループ)
edge now: いま加えた・つなぎ直した辺

## 問題
- [ATC001 B - Union Find](https://atcoder.jp/contests/atc001/tasks/unionfind_a) そのまま
- [AOJ DSL_1_A - Disjoint Set](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DSL_1_A) そのまま
- [ALPC A - Disjoint Set Union](https://atcoder.jp/contests/practice2/tasks/practice2_a) そのまま
- [ABC177 D - Friends](https://atcoder.jp/contests/abc177/tasks/abc177_d) いちばん大きいグループの人数

## 実装
Input text: first line N (1..12), then operations 'unite u v' and 'same u v' (0-indexed). Split off the first non-blank line and parse it yourself (Viz.fail('1 行目に頂点数 N (1〜12) を書いてください')), then Viz.parseQueries(rest, { forms: ['unite u v', 'same u v'], maxQ: 14 }). Check 0 <= u, v < N else Viz.fail(`頂点の番号は 0 以上 ${N - 1} 以下にしてください`). parse returns { n, queries }. inputHelp: 1 行目に頂点数 N (12 まで)。2 行目から操作を 1 行ずつ: 「unite u v」は u と v のグループをまとめる、「same u v」は同じグループかを調べる (0 から数える)。
Presets: 基本の例 (8 / unite 0 1 / unite 2 3 / unite 1 3 / same 0 2 / unite 4 5 / unite 6 7 / unite 5 7 / unite 3 7 / same 1 6); 経路圧縮 (8 / unite 0 1 / unite 2 3 / unite 0 2 / unite 4 5 / unite 6 7 / unite 4 6 / unite 0 4 / same 7 3 / same 7 1); まとめる必要がない (6 / unite 0 1 / unite 1 2 / unite 2 0 / same 3 4 / unite 3 4 / same 3 4).
Random: N = 8, 8 operations, about 3 of 4 are unite, u != v.
When the sizes are equal, the root of u stays the root.
Views: tree 'グループの木' (node v has parent par[v] or -1 if it is a root; sub = `${size}` for roots, '' otherwise; state 'done' with group = v % 8 for roots, else 'active' if it is on the path of the current find; plus 'cur' for the current vertex; edgeState 'now' for an edge that was just changed); table '配列' (head = vertices, rows par and size (size null for non-roots)); list '答え' (items はい / いいえ, state done).
A find of v is one step: at [find or same, climb, comp] `頂点 v の根は r (通った道: v → ... → r)。` (if v is the root itself: `頂点 v は根。`), and if the compression changed a parent add ` a, b の親を r につなぎ直す。` (views after the compression). Use the key 'find' inside unite and 'same' inside same; add 'comp' only if a parent changed.
Steps: first at [init] `N 個の頂点が、それぞれ 1 人のグループ。`; unite: find step for u, find step for v, then at [eq] `根が同じ r なので、u と v はすでに同じグループ。` or at [link] `大きさは a と b。r2 の親を r1 にする。大きさは c になる。`; same: find step for u, find step for v (both with key 'same'), then at [same] `根が同じなので、u と v は同じグループ。` or `根が r1 と r2 で違うので、u と v は別のグループ。`; last at [] `全部の操作が終わった。グループは k 個。`
Result: { answers: array of booleans for the same queries, groups: the final number of groups }.

## 愚直解
input: { n, queries: [{ kind: 'unite' or 'same', args: [u, v] }] }. Keep a group number for every vertex; unite renames one group to the other; result: { answers: [booleans of the same queries], groups: number of different groups at the end }.
