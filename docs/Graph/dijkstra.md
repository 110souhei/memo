# ダイクストラ法

コード: [`Graph/dijkstra.hpp`](../../Graph/dijkstra.hpp) (要 [`Graph/graph-template.hpp`](../../Graph/graph-template.hpp))

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker: Shortest Path](https://judge.yosupo.jp/problem/shortest_path) (経路の復元は自分で書く)
- [ ] [ABC035 D - トレジャーハント](https://atcoder.jp/contests/abc035/tasks/abc035_d) (逆向きのグラフでもう 1 回)
- [ ] [ABC252 E - Road Reduction](https://atcoder.jp/contests/abc252/tasks/abc252_e)

## 説明

辺のコストが非負のグラフで、1 つの始点から全頂点への最短距離を求める。

## 使い方

- `dijkstra(g, s)`: `Graph<T>` g の頂点 s からの距離の `vector<T>`。行けない頂点は `numeric_limits<T>::max()`。O((V + E) log E)
- `dijkstra(g, n, s, ie, max_cost)`: 頂点数 n、始点の値 ie (既定 0)、行けない頂点の値 max_cost (既定 T の最大値) を指定する版。

## 注意

- 負の辺があると正しくない。そのときは `bellman_ford` を使う。
- 距離の和が T に収まること。行けない頂点の値 max_cost には足し算しないので、max_cost を最大値にしてもオーバーフローしない。
