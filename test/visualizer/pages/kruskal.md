title: 最小全域木 (Kruskal 法)
lead: 全頂点をつなぐ辺の選び方のうち、コストの合計が最小のものを、軽い辺から順に決める。
source: Graph/kruskal.hpp
complexity: O(M log M)

## 定義
連結な無向グラフの辺を N - 1 本選び、全部の頂点を閉路なしでつないだものを全域木という。辺のコストの合計が最も小さい全域木を、最小全域木 (MST) と呼ぶ。

Kruskal 法は、コストの小さい辺から順に見て、両端がまだつながっていなければ採用する。つながっているかどうかは Union-Find で調べる。グラフが連結でないときは、連結成分ごとの最小全域木 (最小全域森) が求まる。

## 疑似コード
sort|辺をコストの小さい順に並べる
init|各頂点を、1 頂点だけのグループにする
look|各辺 (u, v, w) を順に見る:
same|    u と v が同じグループなら: 使わない (閉路になる)
merge|    違うグループなら:
merge|        辺を採用し、合計に w を足す
merge|        u と v のグループを 1 つにまとめる
end|採用した辺が最小全域木になる

## 用語
グループ: 採用した辺でつながっている頂点の集まり。Union-Find の根の番号で区別する。
なぜ正しいか: グループの外へ出る辺の中でいちばん軽いものは、必ずある最小全域木に入っている。

## 凡例
node done: 頂点 (色はグループ)
edge now: いま見ている辺
edge use: 採用した辺
edge skip: 使わない辺

## 問題
- [Library Checker - Minimum Spanning Tree](https://judge.yosupo.jp/problem/minimum_spanning_tree) そのまま
- [AOJ GRL_2_A - Minimum Spanning Tree](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_2_A) そのまま
- [ABC218 E - Destruction](https://atcoder.jp/contests/abc218/tasks/abc218_e) 残す辺を選ぶ問題に言い換える

## 実装
Input: parseGraph weighted, maxN 12, maxM 30, minW 1, maxW 99. inputHelp: 1 行目に「頂点数 辺数」、続けて辺「u v コスト」を 1 行ずつ (0-indexed、無向)。
Presets: 基本の例 (7 11 / 0 1 7 / 0 3 5 / 1 2 8 / 1 3 9 / 1 4 7 / 2 4 5 / 3 4 15 / 3 5 6 / 4 5 8 / 4 6 9 / 5 6 11, pos 0(90,90) 1(270,90) 2(470,80) 3(180,230) 4(440,230) 5(310,370) 6(580,360)); 連結でない (6 5 / 0 1 3 / 1 2 1 / 0 2 2 / 3 4 4 / 4 5 2); 同じコスト (5 7 / 0 1 2 / 1 2 2 / 2 3 2 / 3 4 2 / 4 0 2 / 0 2 2 / 1 3 1).
Random: n 6..8, m n+2..n+5, connected, simple, weights 1..20.
Views: graph 'グラフ' (undirected, edge label = w; every node state 'done', group = a small color number of its group: start with color[v] = v; when merging, all vertices of the group with the larger color take the smaller color; 'cur' on both ends of the edge being looked at; edge states use/skip after the decision, 'now' added while being looked at); table '辺 (コスト順)' (head = 1..M, rows 辺 `u-v`, コスト, 判定 with ○ for adopted and × for rejected, null before; the cells of the current column state 'range'); list '合計' with one item, the sum.
Steps: first at [], `N 頂点、M 辺の無向グラフ。`; at [sort, init] after sorting (stable): `辺をコストの小さい順に並べる。各頂点は 1 頂点だけのグループ。`; for each edge one step with the decision: at [look, merge] `辺 u-v (コスト w): 別のグループなので採用する。合計は S。` or at [look, same] `辺 u-v (コスト w): すでに同じグループなので使わない。`; last at [end]: `N - 1 本を採用したので完成。最小全域木のコストは S。` (with the real number instead of N - 1), or if not connected `つながらない頂点があるので、連結成分ごとの全域木になる。合計は S。`
Result: the sum.

## 愚直解
input: { n, edges: [{ u, v, w }] } (undirected). Result: the total weight of a minimum spanning forest, computed with Prim from every unvisited vertex: repeatedly add the cheapest edge between the visited part of the component and an unvisited vertex.
