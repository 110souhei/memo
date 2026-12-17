title: 二部グラフの判定
lead: 隣り合う頂点が必ず違う色になるように、2 色で塗り分けられるかを調べる。
source: Graph/bipartite.hpp
complexity: O(N + M)

## 定義
無向グラフの頂点を 2 つの組に分けて、すべての辺が違う組の頂点どうしを結ぶようにできるとき、そのグラフを二部グラフという。「隣り合う頂点が違う色になるように 2 色で塗れる」と言い換えられる。二部グラフであることは、長さが奇数の閉路がないことと同じである。

1 つの頂点の色を決めると、隣の色は反対の色に決まる。そこで、色を決めた頂点から順に隣を塗っていき、すでに塗った隣が同じ色なら、二部グラフではない。つながっていない部分は別々に塗る。

## 疑似コード
each|色のない頂点 s ごとに: s を色 0 で塗り、Q に入れる
pop|    Q が空でない間: Q から v を取り出す
edge|        v の各隣 u について:
paint|            u に色がなければ: v と反対の色で塗り、Q に入れる
same|            u が v と違う色なら: 何もしない
bad|            u が v と同じ色なら: 二部グラフではない
end|全部塗れたら: 二部グラフ

## 用語
奇閉路: 長さ (辺の本数) が奇数の閉路。交互に塗ると、1 周したところで必ず色がぶつかる。

## 凡例
node: まだ塗っていない
node done: 塗った頂点 (色は 2 種類)
node cur: いま見ている頂点
edge use: 色を決めるのに使った辺
edge now: いま見ている辺
edge alt: 両端が同じ色の辺

## 問題
- [ABC327 D - Good Tuple Problem](https://atcoder.jp/contests/abc327/tasks/abc327_d) そのまま
- [ABC282 D - Make Bipartite 2](https://atcoder.jp/contests/abc282/tasks/abc282_d) 塗り分けてから、足せる辺を数える

## 実装
Input: parseGraph maxN 12, maxM 24 (undirected). inputHelp: 1 行目に「頂点数 辺数」、続けて辺「u v」を 1 行ずつ (0-indexed、無向)。
Presets: 塗り分けられる (8 9 / 0 1 / 0 3 / 1 2 / 2 3 / 2 5 / 3 4 / 4 5 / 5 6 / 6 7); 奇閉路がある (6 6 / 0 1 / 1 2 / 2 3 / 3 4 / 4 0 / 4 5); 2 つの部分 (8 7 / 0 1 / 1 2 / 2 3 / 3 0 / 4 5 / 5 6 / 6 7).
Random: n 8, m 8..9, simple graph.
Views: graph 'グラフ' (undirected; a painted vertex has state 'done' with group = its color 0 or 1; plus 'cur' for v; edges keep 'use' when they painted a vertex, 'alt' for the conflict edge, plus 'now' for the edge looked at); table '色' (head = vertices, row 色, null if not painted); list 'Q (左が先頭)'.
Skip without a step the edge by which v was painted. Steps: first at [] `どの頂点にも色がない。`; at [each] `頂点 ${s} を色 0 で塗り、Q に入れる。`; at [pop] `Q から ${v} を取り出す。色は ${color[v]}。`; at [edge, paint] `隣の ${u} は色がないので、色 ${1 - color[v]} で塗る。`; at [edge, same] `隣の ${u} は色 ${color[u]} で、${v} と違う。問題ない。`; at [edge, bad] `隣の ${u} も色 ${color[u]} で、${v} と同じ。二部グラフではない。` and finish with result null; last at [end] `全部の頂点を塗れた。二部グラフである。`
Result: the array of colors (the smallest vertex of every component has color 0), or null.

## 愚直解
input: { n, edges: [{ u, v }] } (undirected). Result: array of colors 0/1 such that the ends of every edge differ and the smallest vertex of every connected component has color 0, or null if impossible. Method: union-find on 2n nodes (v and v + n): for every edge join u with v + n and v with u + n; null if some v is together with v + n; otherwise color[v] = 0 if v is together with the smallest vertex s of its component (the smallest s that is together with v or v + n), else 1.
