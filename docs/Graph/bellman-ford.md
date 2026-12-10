# ベルマンフォード法

コード: [`Graph/bellman-ford.hpp`](../../Graph/bellman-ford.hpp) (要 [`Graph/graph-template.hpp`](../../Graph/graph-template.hpp))

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ABC061 D - Score Attack](https://atcoder.jp/contests/abc061/tasks/abc061_d) (コストの符号を反転する)
- [ ] [ABC137 E - Coins Respawn](https://atcoder.jp/contests/abc137/tasks/abc137_e)

## 説明

負の辺があってもよいグラフで、1 つの始点から全頂点への最短距離を求める。負閉路を通っていくらでも短くできる頂点は、その印として最小値を返す。

## 使い方

- `bellman_ford(g, s)`: `Graph<T>` g の頂点 s からの距離の `vector<T>`。行けない頂点は `numeric_limits<T>::max()`、s から行ける負閉路を通って行ける頂点は `numeric_limits<T>::lowest()`。O(VE)
- `bellman_ford(g, n, s, MAX_T, MIN_T)`: 頂点数と、行けない頂点・負閉路の印の値を指定する版。

## 注意

- 無向辺に負のコストを付けると、その辺を往復するだけで負閉路になる。
- 「始点からゴールまでの途中で負閉路を通れるか」を知りたいときは、ゴールの値が `MIN_T` かどうかを見ればよい (ゴールに行けない負閉路は影響しない)。
