title: トポロジカルソート
lead: 閉路のない有向グラフの頂点を、すべての辺が左から右へ向くように一列に並べる。
source: Graph/topological-sort.hpp
complexity: O(N + M)

## 定義
有向グラフの頂点を一列に並べ、どの辺 u → v でも u が v より前に来るようにした順番を、トポロジカル順序という。「u が終わってから v を始める」という条件を全部守る順番と考えてよい。

トポロジカル順序は、グラフに閉路がない (DAG である) ときに限って存在する。ここでは、入ってくる辺がなくなった頂点から順に取り出す Kahn の方法を使う。

## 疑似コード
init|deg[v] ← v に入る辺の本数
init|deg[v] = 0 の頂点を全部キューに入れる
pop|キューが空でない間:
pop|    先頭の v を取り出し、答えの末尾に加える
edge|    v から出る各辺 v → u について:
edge|        deg[u] を 1 減らす
push|        deg[u] = 0 になったら u をキューに入れる
end|答えに全頂点があれば完成、なければ閉路がある

## 用語
deg[v] (入次数): v に入る辺のうち、出発点がまだ取り出されていないものの本数。
キュー: 先に並べるべき頂点が全部済んでいて、いつ取り出してもよい頂点の集まり。

## 凡例
node: まだ入る辺が残っている
node active: キューの中
node done: 答えに加えた
edge skip: 使い終わった辺

## 問題
- [AOJ GRL_4_B - Topological Sort](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_4_B) そのまま
- [ABC223 D - Restricted Permutation](https://atcoder.jp/contests/abc223/tasks/abc223_d) 辞書順で最小の順序 (優先度付きキューを使う)
- [ABC291 E - Find Permutation](https://atcoder.jp/contests/abc291/tasks/abc291_e) 順序が 1 通りかどうかの判定

## 実装
Input: parseGraph maxN 12, maxM 30. inputHelp: 1 行目に「頂点数 辺数」、続けて辺「u v」を 1 行ずつ (0-indexed、有向)。
Presets: 基本の例 (7 8 / 0 2 / 1 2 / 1 3 / 2 4 / 3 4 / 3 5 / 4 6 / 5 6, pos 0(90,110) 1(90,320) 2(250,130) 3(250,320) 4(420,170) 5(430,340) 6(610,240)); 閉路がある (6 6 / 0 1 / 1 2 / 2 3 / 3 1 / 0 4 / 4 5); 一本道 (5 6 / 3 1 / 1 4 / 4 0 / 0 2 / 3 4 / 1 2).
Random: n 7..9, m n+1..n+5, acyclic.
Views: graph 'グラフ' (directed; node sub = `残${deg}` until it is taken, then `${position}番`, position counted from 1; state active in the queue, done group 0 after it is taken, cur for v; edges skip after they were used, 'now' in their step); table '入次数' (head = vertices, row deg); list 'キュー (左が先頭)'; list '答え' (state done).
Steps: first at [], `各頂点に入る辺の本数を数える。` with deg already computed; at [init] `入る辺がない頂点 a, b をキューに入れる。` (or `入る辺がない頂点がない。`); at [pop] `v を取り出し、答えの k 番目に置く。`; for each edge at [edge]: `辺 v → u を消す。deg[u] は x になった。` and, if it became 0, at [edge, push] with `辺 v → u を消す。deg[u] が 0 になったので、u をキューに入れる。`; last at [end]: `全頂点を並べ終えた: 0, 1, ...` or `キューが空になったが、頂点 a, b, ... が残っている。この中に閉路があるので、順序は存在しない。`
Result: the order if it contains all vertices, otherwise null.

## 愚直解
input: { n, edges: [{ u, v }] } (directed, duplicates possible). Result: the order produced by this procedure without any queue data structure: keep an array `ready` of vertices in the order in which they became free. First all vertices without incoming edges in increasing order. Then take ready[0], ready[1], ... one after the other; after taking v go over the edges from v in input order and append the end vertex u to ready if all start vertices of the edges into u, except for the edges from v that come later in the input, are already taken (recount over all edges each time). If not all vertices are taken at the end return null.
