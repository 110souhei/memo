title: 重み付き Union-Find
lead: Union-Find の各頂点に「親との差」を持たせて、同じグループの 2 つの値の差を答える。
source: WeightedUnionFind
category: DataStructure
complexity: 1 回あたり O(α(N)) (ならし。ほぼ定数)

## 定義
値のわからない変数 p[0], ..., p[N-1] について、「p[v] - p[u] = w である」という情報を加えながら、「p[v] - p[u] はいくつか」という質問に答えるデータ構造。ポテンシャル付き Union-Find ともいう。

各頂点 v に、親との差 d[v] = p[v] - p[親] を持たせる。根までの差を足すと、根との差 q[v] = p[v] - p[根] になる。同じグループなら p[v] - p[u] = q[v] - q[u] とわかる。

u のグループと v のグループをまとめるときは、根どうしの差を計算して辺に書く。p[v] = p[u] + w なので、v の根は u の根より q[u] + w - q[v] だけ大きい。

## 疑似コード
init|各頂点を根にし、d[v] ← 0
|
|加える(u, v, w):    p[v] - p[u] = w
find|    根 a, b と、根との差 q[u], q[v] を求める
same|    a = b なら: 差はもう決まっている。矛盾しないか調べる
link|    違うなら: b の親を a にし、d[b] ← q[u] + w - q[v]
|
|差(u, v):
diff|    同じグループなら q[v] - q[u], 違えば「わからない」

## 用語
ポテンシャル: 各頂点の値 p[v]。差だけが意味を持ち、全部に同じ数を足しても変わらない。
経路圧縮: 頂点を根に直接つなぐこと。d[v] も根との差に書き換える。

## 凡例
node done: 根 (色はグループ)
node cur: いま見ている 2 頂点
edge now: いま加えた・つなぎ直した辺

## 問題
- [AOJ DSL_1_B - Weighted Union Find Trees](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DSL_1_B) そのまま
- [Library Checker - Unionfind with Potential](https://judge.yosupo.jp/problem/unionfind_with_potential) 大きい入力
- [ABC328 F - Good Set Query](https://atcoder.jp/contests/abc328/tasks/abc328_f) 矛盾しない情報だけを加える
- [ABC087 D - People on a Line](https://atcoder.jp/contests/abc087/tasks/arc090_b) 矛盾があるかを答える

## 実装
Input text: first line N (1..10), then operations 'unite u v w' and 'diff u v' (0-indexed). Split off the first non-blank line and parse it yourself (Viz.fail('1 行目に頂点数 N (1〜10) を書いてください')), then Viz.parseQueries(rest, { forms: ['unite u v w', 'diff u v'], maxQ: 12 }). Check 0 <= u, v < N else Viz.fail(`頂点の番号は 0 以上 ${N - 1} 以下にしてください`), -99 <= w <= 99 else Viz.fail('w は -99〜99 にしてください'). parse returns { n, queries }. inputHelp: 1 行目に頂点数 N (10 まで)。2 行目から「unite u v w」(p[v] - p[u] = w を加える) か「diff u v」(p[v] - p[u] を答える) を 1 行ずつ。
Presets: 基本の例 (7 / unite 0 1 3 / unite 2 3 4 / unite 1 3 5 / diff 0 2 / unite 4 5 -2 / diff 0 5 / unite 5 0 6 / diff 4 3); 矛盾する情報 (4 / unite 0 1 5 / unite 1 2 2 / unite 0 2 9 / unite 0 2 7 / diff 2 0); つなぎ直し (8 / unite 0 1 1 / unite 2 3 1 / unite 4 5 1 / unite 6 7 1 / unite 1 3 2 / unite 5 7 2 / unite 3 7 3 / diff 6 0 / diff 7 1).
Random: N = 7, 8 operations, about 2 of 3 are unite, u != v, w -5..9.
The root of u always stays the root (no union by size, keep it simple). A find with path compression happens for u and v at the start of every operation.
Views: tree 'グループの木 (辺の数字は親との差)' (node v has parent par[v] or -1, label v, edgeLabel = d[v] for non-roots; roots 'done' with group = v % 8; plus 'cur' for the u and v of the operation; edgeState 'now' for an edge that was changed in this step); table '親との差' (head = vertices, rows 親 and d, null for roots); list '答え' (state done).
Steps: first at [init] `${n} 個の頂点が、それぞれ 1 つのグループ。`; per unite first at [find] `p[${v}] - p[${u}] = ${w} を加える。根は ${a} と ${b}、根との差は ${qu} と ${qv}。` (after the compression), then at [link] `${b} の親を ${a} にし、差を ${qu} + ${w} - ${qv} = ${x} とする。` (write a negative number in parentheses) or at [same] `同じグループ。いまの差は ${qv - qu} なので、` followed by `矛盾しない。` or `矛盾する。この情報は捨てる。`; per diff one step at [diff] `根はどちらも ${a}。p[${v}] - p[${u}] = ${qv} - ${qu} = ${x}。` (negative qu in parentheses) or `根が ${a} と ${b} で違うので、差はわからない。` (answer '?'); last at [] `全部の操作が終わった。`
Result: the array of the answers of the diff operations (number, or null if unknown).

## 愚直解
input: { n, queries: [{ kind: 'unite', args: [u, v, w] } or { kind: 'diff', args: [u, v] }] }. unite adds the fact p[v] - p[u] = w, unless u and v are already connected by earlier facts (then it is ignored completely); diff asks for p[v] - p[u]. Keep the list of accepted edges and answer by BFS over them; result: array of the diff answers, null if u and v are not connected.
