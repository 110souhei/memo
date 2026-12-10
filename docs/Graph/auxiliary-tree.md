# 補助木 (virtual tree)

コード: [`Graph/auxiliary-tree.hpp`](../../Graph/auxiliary-tree.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ABC340 G - Leaf Color](https://atcoder.jp/contests/abc340/tasks/abc340_g) (色ごとに補助木を作って木 DP)
- [ ] [典型 90 問 035 - Preserve Connectivity (★7)](https://atcoder.jp/contests/typical90/tasks/typical90_ai) (補助木の辺の重み (`dist` の差) の和)
- [ ] [ABC359 G - Sum of Tree Distance](https://atcoder.jp/contests/abc359/tasks/abc359_g) (色ごとに補助木を作り、辺ごとに両側の個数を数える)

## 説明

根付き木と頂点の部分集合 S について、S と、S の 2 頂点ずつの LCA だけを残して、祖先・子孫の関係を保った木 (補助木) を作る。頂点数は 2|S| - 1 以下。行きがけ順に並べて隣どうしの LCA を足せば十分なことを使い、O(|S| log |S|) で作る。LCA はオイラーツアーと sparse table で O(1)。

## 使い方

- `AuxiliaryTree<T> at(g, root = 0)`: `Graph<T>` の木から作る。O(N log N)
- `at.build(vs)`: `{頂点の列, 親の列}`。頂点は行きがけ順で、先頭が補助木の根 (親は -1)。`par[i]` は `vs[i]` の補助木での親 (頂点番号)。vs の重複はまとめる
- `at.lca(u, v)`: LCA。O(1)
- `at.dist[v]`: 根からの距離 (辺の重み `cost` の和)、`at.dep[v]`: 深さ、`at.in[v]`: 行きがけ順の番号
- 補助木の辺 (par[i], vs[i]) の元の木での長さは `dist[vs[i]] - dist[par[i]]`

```cpp
auto [ws, par] = at.build(vs);
// 行きがけ順なので、後ろから見れば子が親より先に来る (木 DP)
for (int i = (int)ws.size() - 1; i > 0; i--) { /* ws[i] から par[i] へ集める */ }
```

## 注意

- 再帰しない。sparse table は (2N) × log(2N) 個の `int`。N = 2 × 10^5 で約 30 MB。
- `par` は頂点番号なので、配列で DP するときは頂点番号から添字への対応を自分で持つか、頂点番号の配列を使い回す。

## テスト

[`test/auxiliary-tree/`](../../test/auxiliary-tree/) にジェネレータ・解答・愚直解がある。愚直解は、2 頂点ずつの LCA (親をたどる) を集合に足すのを変わらなくなるまで繰り返し、親は祖先を順に見て最初に集合に入っているもの。解答側では、行きがけ順に並んでいるかと、根が先頭かを確かめる。重複した頂点、パス、スターを含む。
