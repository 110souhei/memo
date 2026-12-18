title: 閉路の検出 (有向グラフ)
lead: DFS でいま通っている道の上に戻る辺を見つけたら、そこに閉路がある。
source: Graph/cycle-detection.hpp
complexity: O(N + M)

## 定義
有向グラフで、ある頂点から辺の向きにたどって元の頂点に戻る道を閉路という。閉路が 1 つでもあるかを調べ、あれば 1 つ見つける。閉路がないことは、トポロジカル順序が作れることと同じである。

DFS をして、頂点を「未訪問」「いま通っている道の上」「調べ終わり」の 3 つに分ける。道の上の頂点へ戻る辺があれば、その頂点からいまの頂点までの道と合わせて閉路になる。調べ終わった頂点へ行く辺は、そこから先に閉路がないとわかっているので、無視してよい。

## 疑似コード
each|未訪問の頂点 s ごとに: DFS(s)
|
|DFS(v):
enter|    v を「道の上」にする
edge|    v から出る各辺 v → u について:
go|        u が未訪問なら: DFS(u)
found|        u が道の上なら: u から v までの道と、この辺が閉路
skip|        u が調べ終わりなら: 無視する
leave|    v を「調べ終わり」にする
end|見つからなければ: 閉路はない

## 用語
道の上: DFS で入ったが、まだ出ていない頂点。再帰の呼び出しが残っている頂点である。
無向グラフのとき: 来た辺をそのまま戻るのは閉路ではないので、辺の番号で区別する。

## 凡例
node: 未訪問
node active: 道の上
node off: 調べ終わり
node done: 見つけた閉路の頂点
edge use: 道の辺
edge skip: 調べ終わりの頂点へ行く辺
edge done: 見つけた閉路の辺

## 問題
- [Library Checker - Cycle Detection (Directed)](https://judge.yosupo.jp/problem/cycle_detection) そのまま
- [Library Checker - Cycle Detection (Undirected)](https://judge.yosupo.jp/problem/cycle_detection_undirected) 無向グラフ
- [ABC285 D - Change Usernames](https://atcoder.jp/contests/abc285/tasks/abc285_d) 閉路があるかだけを答える
- [ABC311 C - Find it!](https://atcoder.jp/contests/abc311/tasks/abc311_c) 出る辺が 1 本ずつの場合

## 実装
Input: parseGraph maxN 12, maxM 24 (directed). inputHelp: 1 行目に「頂点数 辺数」、続けて辺「u v」を 1 行ずつ (0-indexed、有向)。
Presets: 閉路がある (8 9 / 0 1 / 1 2 / 2 3 / 1 4 / 4 3 / 4 5 / 5 6 / 6 4 / 6 7); 閉路がない (7 8 / 0 1 / 0 2 / 1 3 / 2 3 / 3 4 / 2 5 / 5 4 / 5 6); 別の部分にある (7 7 / 0 1 / 1 2 / 0 2 / 3 4 / 4 5 / 5 3 / 2 6).
Random: n 7, m 7..8.
Recursive DFS in vertex order and in edge index order; path = the array of edge indices of the current path.
Views: graph 'グラフ' (directed; node 'active' on the path, 'off' when finished, '' unvisited, plus 'cur' for v; when the cycle is found its nodes are 'done' and its edges 'done' (group 0); edge 'use' while it is on the path, '' again after leaving its end vertex, 'skip' for an edge to a finished vertex, plus 'now' for the edge looked at); list '道 (右が今)' (vertices of the path).
Steps: first at [] `全部の頂点が未訪問。`; at [each, enter] `頂点 ${s} から DFS を始める。`; at [edge, go, enter] `辺 ${v} → ${u}: ${u} は未訪問なので進む。`; at [edge, skip] `辺 ${v} → ${u}: ${u} は調べ終わりなので無視する。`; at [edge, found] `辺 ${v} → ${u}: ${u} は道の上にある。閉路 ${u → ... → v → u} が見つかった。` (write the vertices of the cycle joined with ' → ', starting and ending with u) and finish; at [leave] `${v} から出る辺を全部見た。調べ終わりにする。`; last, if nothing was found, at [end] `全部の頂点を調べた。閉路はない。`
Result: the array of the edge indices of the cycle in the order of travel starting at u, or null.

## 愚直解
(input, result). input: { n, edges: [{ u, v }] } (directed), result: an array of edge indices or null. First decide if a cycle exists: transitive closure by Floyd-Warshall on booleans, a cycle exists if some vertex reaches itself by at least one edge. If none exists the valid result is null. If one exists, result must be a non-empty array of different edge indices where every edge starts where the previous one ends, the first starts where the last ends, and no vertex is repeated.
