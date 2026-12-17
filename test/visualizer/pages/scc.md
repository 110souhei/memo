title: 強連結成分分解 (Tarjan 法)
lead: 有向グラフを、互いに行き来できる頂点のまとまりに分ける。1 回の DFS で済む。
source: Graph/scc.hpp
complexity: O(N + M)

## 定義
有向グラフの 2 頂点 u, v について、u から v へも v から u へも辺をたどって行けるとき、u と v は強連結であるという。この関係で頂点を分けたひとつひとつのまとまりを、強連結成分 (SCC) と呼ぶ。

強連結成分を 1 頂点につぶすと、閉路のないグラフ (DAG) になる。成分の番号は、辺の向きに沿って小さい方から大きい方へ進む順 (トポロジカル順) に付ける。

## 疑似コード
root|各頂点 s について: s が未訪問なら DFS(s)
|
|DFS(v):
enter|    ord[v] ← low[v] ← 訪れた順番; v を st に積む
|    v から出る各辺 v → u について:
tree|        u が未訪問なら:
tree|            DFS(u)
back|            low[v] ← min(low[v], low[u])
low|        そうでなく u が st にあれば:
low|            low[v] ← min(low[v], ord[u])
pop|    low[v] = ord[v] なら:
pop|        st を v まで取り出し、1 つの成分とする
|
finish|成分の番号を、見つけた順の逆にする

## 用語
ord[v]: DFS で v を訪れた順番。
low[v]: v から DFS の木を下り、st に残っている頂点への辺を高々 1 本使って届く頂点の ord の最小値。
st: 訪れたが、まだ成分が決まっていない頂点のスタック。
low[v] = ord[v]: v から、st で v より下にある頂点には戻れない。このとき v と、st で v より上の頂点が、ちょうど 1 つの成分になる。

## 凡例
node: 未訪問
node active: st の中 (成分は未確定)
node done: 成分が確定 (色は成分ごと)
edge use: DFS で進んだ辺
edge alt: st の中へ向かう辺
edge skip: 確定済みの成分へ向かう辺

## 問題
- [ACL Practice G - SCC](https://atcoder.jp/contests/practice2/tasks/practice2_g) そのまま
- [ACL Practice H - Two SAT](https://atcoder.jp/contests/practice2/tasks/practice2_h) 2-SAT
- [AOJ GRL_3_C - Strongly Connected Components](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_3_C) 同じ成分かどうかの判定
- [ABC245 F - Endless Walk](https://atcoder.jp/contests/abc245/tasks/abc245_f) 閉路にたどり着ける頂点

## 実装
Input: parseGraph with maxN 14, maxM 40, loops true. inputHelp: 1 行目に「頂点数 辺数」、続けて辺「u v」を 1 行ずつ (0-indexed、自己ループも可)。
Presets: 基本の例 (8 11 / 0 1 / 1 2 / 2 0 / 2 3 / 3 4 / 4 5 / 5 3 / 5 7 / 1 6 / 6 7 / 7 6, pos 0(90,215) 1(220,340) 2(220,90) 3(390,90) 4(590,80) 5(500,210) 6(390,350) 7(600,350)); ACL Practice G の入力例 (6 7 / 1 4 / 5 2 / 3 0 / 5 5 / 4 1 / 0 3 / 4 2, pos 0(130,120) 1(330,120) 2(500,320) 3(130,320) 4(330,320) 5(600,130)); 閉路がない (DAG) (6 6 / 0 1 / 0 2 / 1 3 / 2 3 / 3 4 / 3 5); 全体が 1 つの成分 (6 7 / 0 1 / 1 2 / 2 3 / 3 4 / 4 5 / 5 0 / 1 4).
Random: n 7..9, m n+2..n+5.
Use a recursive dfs(v) and keep the adjacency list in input order with edge indices. comp and color start at -1.
Views: graph 'グラフ' (directed; node sub `${ord}/${low}` when visited, in the last step `成分${comp}`; state 'active' when in st, 'done' with group = the order in which the component was found when decided; plus 'cur' for the vertex being processed; edges: state use/alt/skip after they were looked at, plus ' now' only in the step that looks at the edge); table '配列' (head = vertex numbers, rows ord, low, 成分; null for undecided); list 'st (右が上)'; list '見つかった成分' (vertical, item v `{0, 1, 2}`, state done, group as above; in the last step in the final order with text `成分 i: {..}`).
Steps:
- first: at [], `全頂点が未訪問。`
- start of a DFS from s: at [root, enter], after the update: `頂点 s は未訪問なので DFS を始める。ord = low = x とし、st に積む。`
- edge to an unvisited u: at [tree, enter], after the update, cur = u: `辺 v → u: u は未訪問なので進む。ord = low = x とし、st に積む。`
- edge to u in st: at [low]: `辺 v → u: u は st にある。low[v] = min(old, ord[u] = x) = new。`
- edge to a decided u: at [], state skip: `辺 v → u: u の成分は確定済みなので、何もしない。`
- pop, when low[v] = ord[v] after all edges: at [pop]: `low[v] = ord[v] = x なので、st を v まで取り出す。{...} が 1 つの成分になる。`
- return from u to v over a tree edge: at [back], cur = v: `u の DFS が終わり、v に戻る。low[v] = min(old, low[u] = x) = new。`
- last: at [finish], numbers comp = k - 1 - found order: `成分は行き先の側から見つかるので、番号を逆にするとトポロジカル順になる。成分は k 個。`
Result: the final comp array.

## 愚直解
input: { n, edges: [{ u, v }] } (directed). Compute reachability with Floyd-Warshall (every vertex reaches itself). Two vertices are in the same component if each reaches the other. The numbers of the components must be those of this procedure: simulate a plain recursive DFS (start vertices 0, 1, ..., edges in input order) that records for every vertex the time when its call ends. The component number is the rank of the components by the latest end time of their vertices in decreasing order (the component with the largest end time gets 0). Return the array comp of length n.
