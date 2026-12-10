# グラフテンプレート

コード: [`Graph/graph-template.hpp`](../../Graph/graph-template.hpp)

## 要確認: 解ける問題 (人がチェックする)

これ単体で解く問題はない。`Graph/` の各アルゴリズムの docs を見る。

## 説明

隣接リストのグラフ `Graph<T>` と辺 `Edge<T>`。T は辺のコストの型。`Graph/` のアルゴリズムはこれを受け取る。

## 使い方

- `Graph<T> g(n)`: 頂点数 n。
- `g.add_edge(u, v, w)`: 無向辺 (両方の隣接リストに入り、辺番号 `idx` は同じ)。w を省略すると 1。
- `g.add_d_edge(u, v, w)`: 有向辺 u → v。
- `g.read(m, padding = -1, weighted = false, directed = false)`: 「u v」(weighted なら「u v w」) の行を m 本読んで辺を張る。padding は頂点番号に足す値で、1-indexed の入力なら -1 のまま。
- `g.size()`: 頂点数。`g[v]` (または `g.g[v]`): v の隣接リスト (`vector<Edge<T>>`)。
- `g.es`: 追加した辺の本数 (無向辺も 1 本と数える)。
- `Edge<T>`: `from`, `to`, `cost`, `idx` (追加順の辺番号)。`int` に変換すると `to` になるので、`for (int to : g[v])` と書ける。

```cpp
int n, m;
cin >> n >> m;
Graph<ll> g(n);
g.read(m, -1, true);          // 1-indexed、重み付き、無向
auto d = dijkstra(g, 0);
```

## 注意

- 無向辺は隣接リストに 2 つ入るので、全部の辺を回すと 2 回ずつ出てくる。1 回にしたいときは `idx` で区別する。
