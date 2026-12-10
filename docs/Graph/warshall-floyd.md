# ワーシャルフロイド法

コード: [`Graph/warshall-floyd.hpp`](../../Graph/warshall-floyd.hpp) (`adjacency_matrix` は [`Graph/graph-template.hpp`](../../Graph/graph-template.hpp) が要る)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ABC012 D - バスと避けられない運命](https://atcoder.jp/contests/abc012/tasks/abc012_4)
- [ ] [ABC073 D - joisino's travel](https://atcoder.jp/contests/abc073/tasks/abc073_d)

## 説明

全点対の最短距離を求める。

## 使い方

- `adjacency_matrix(g, MAX_T)`: `Graph<T>` から距離行列を作る。対角は 0、辺のない組は MAX_T、多重辺は最小のコスト。O(V^2 + E)
- `warshall_floyd(d, MAX_T)`: 距離行列 d (`vector<vector<T>>` など、`d[i][j]` で読み書きできるもの) をその場で全点対最短距離にする。MAX_T は「辺がない」の値。O(V^3)

```cpp
auto d = adjacency_matrix(g, INF);
warshall_floyd(d, INF);
```

## 注意

- 負の辺があってもよいが、負閉路があると結果は意味を持たない。負閉路があるかは、終わったあとに `d[i][i] < 0` となる i があるかで分かる。
