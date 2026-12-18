title: Functional グラフ (行き先が 1 つのグラフ)
lead: どの頂点からも辺が 1 本だけ出ているグラフは、閉路に木がぶら下がった形になる。各頂点から閉路までの距離と、行き着く閉路を求める。
source: Graph/functional-graph.hpp
complexity: O(N)

## 定義
各頂点 v に行き先 a[v] が 1 つだけあるグラフを Functional グラフという。どの頂点から行き先をたどっても、いずれ閉路に入って回り続ける。つながった部分ごとに閉路がちょうど 1 つあり、そこに木がぶら下がった形 (ρ の形) になる。

未訪問の頂点から行き先をたどり、通った頂点を道に積む。今回の道の上の頂点に戻ってきたら、そこから先が新しい閉路である。前に調べ終えた頂点に着いたら止まる。最後に道を逆順に見て、「閉路までの距離 = 次の頂点の距離 + 1」で決めていく。

## 疑似コード
init|全頂点が未訪問
start|未訪問の頂点 s から: 行き先をたどり、通った頂点を道に積む
cycle|    今回の道の上の頂点に戻ったら: そこから先が新しい閉路 (距離 0)
known|    前に調べ終えた頂点に着いたら: 止まる
back|    道を逆順に: 距離 ← 次の頂点の距離 + 1, 閉路は次の頂点と同じ
end|各頂点の、閉路までの距離と行き着く閉路が決まった

## 用語
閉路までの距離: 行き先を何回たどると閉路の頂点に着くか。閉路の上なら 0。

## 凡例
node active: いまの道の頂点
node done: 調べ終えた頂点 (色は行き着く閉路ごと)
node cur: いまの頂点
edge done: 閉路の辺
edge now: いま通った辺

## 問題
- [ABC167 D - Teleporter](https://atcoder.jp/contests/abc167/tasks/abc167_d) 閉路に入るまでと、閉路の長さがわかれば K 回後がわかる
- [ABC357 E - Reachability in Functional Graph](https://atcoder.jp/contests/abc357/tasks/abc357_e) 行ける頂点の数は、閉路までの距離 + 閉路の長さ

## 実装
Input: Viz.parseArray(text, { min: 1, max: 12, lo: 0, hi: 11 }) = a (n = a.length); Viz.fail(`行き先は 0 以上 ${n - 1} 以下にしてください`) if a[v] >= n. parse returns a. inputHelp: 頂点 0, 1, 2, ... の行き先を順に 1 行に書く (12 頂点まで)。
Presets: 基本の例 (1 2 3 4 2 4 5 6 0 9); 1 つの輪 (1 2 3 4 0); 自分に戻る (0 0 1 1 2 5).
Random: 10 values 0..9.
Views: graph 'グラフ (行き先)' (directed edges v → a[v], self-loops allowed; node sub = dist when known; 'active' on the current path, 'done' with group = cycle id % 8 when known, plus 'cur' for the current vertex; edge 'done' for edges of found cycles, 'now' for the edge just walked); table '結果' (head = vertices, rows '距離' and '閉路の長さ', null if unknown); list '道' (the current path).
Steps: first at [init] `全部の頂点が未訪問。`; at [start] `頂点 ${s} からたどる。`; per walked edge at [start] `${v} → ${a[v]} へ進む。` (only while the target is unvisited); at [cycle] `${x} は今回の道の上にある。${cycle vertices joined with ' → '} → ${x} が閉路 (長さ ${len})。`; at [known] `${x} は調べ終えている。止まる。`; per path vertex not on the new cycle, in reverse order, at [back] `頂点 ${v}: 閉路までの距離は ${d}。`; last at [end] `閉路は ${k} 個。`
Cycle ids are numbered 0, 1, ... in the order they are found.
Result: { dist: array, len: array (length of the cycle reached from each vertex) }.

## 愚直解
input: a (array). For every v: x = v after n steps of x = a[x] (x is on a cycle); the cycle length is the number of steps from x back to x; dist[v] = the smallest k such that a^k(v) is on that cycle (the cycle vertices are the vertices reached from x). Result: { dist, len }.
