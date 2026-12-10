# 最小全域木 (クラスカル法)

コード: [`Graph/kruskal.hpp`](../../Graph/kruskal.hpp) (要 [`Graph/graph-template.hpp`](../../Graph/graph-template.hpp))

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker: Minimum Spanning Tree](https://judge.yosupo.jp/problem/minimum_spanning_tree) (使った辺の番号は `idx`)
- [ ] [ABC218 E - Destruction](https://atcoder.jp/contests/abc218/tasks/abc218_e) (負のコストの辺は全部残す)

## 説明

無向グラフの最小全域木 (非連結なら最小全域森) をクラスカル法で求める。Union-Find は中に持っているので、ほかのファイルは要らない (グラフテンプレートだけ)。

## 使い方

- `kruskal(g)`: `Graph<T>` g の最小全域森の `{コストの和, 使った辺}` を返す。O(E log E)

```cpp
auto [cost, es] = kruskal(g);
bool connected = (int)es.size() == n - 1;
```

## 注意

- 辺は `idx` (追加順の番号) で 1 本ずつ数えるので、`add_edge` の無向辺も 1 本として扱う。`add_d_edge` の辺も向きを無視して使う。
- コストが同じ辺は `idx` の小さい方を優先する。
- 負のコストや自己ループ、多重辺があってもよい。

## テスト

[`test/kruskal/`](../../test/kruskal/) にジェネレータ・解答・愚直解がある。愚直解は辺の部分集合を全部試す。返った辺が森になっているかとコストの和も解答側で確かめる。
