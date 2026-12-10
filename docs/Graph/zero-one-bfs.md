# 0-1 BFS

コード: [`Graph/zero-one-bfs.hpp`](../../Graph/zero-one-bfs.hpp) (要 [`Graph/graph-template.hpp`](../../Graph/graph-template.hpp))

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ABC176 D - Wizard in Maze](https://atcoder.jp/contests/abc176/tasks/abc176_d) (グリッドを頂点に直す)
- [ ] [ABC213 E - Stronger Takahashi](https://atcoder.jp/contests/abc213/tasks/abc213_e)

## 説明

辺のコストが 0 か 1 のグラフで、最短距離を deque を使った BFS で O(V + E) で求める。複数の始点からの距離 (いちばん近い始点までの距離) も求められる。

## 使い方

- `zero_one_bfs(g, s)`: `Graph<T>` g の頂点 s からの距離の `vector<T>`。行けない頂点は `numeric_limits<T>::max()`。O(V + E)
- `zero_one_bfs(g, sources)`: 始点の集合 (`vector<int>`) のどれかからの最短距離。

## 注意

- 辺のコストは 0 か 1 であること (それ以外だと正しくない)。コストがすべて 1 なら普通の BFS と同じ。
- グリッドの問題では、頂点番号を `i * W + j` にしてグラフを作る。

## テスト

[`test/zero-one-bfs/`](../../test/zero-one-bfs/) にジェネレータ・解答・愚直解がある。愚直解はベルマンフォード。複数始点 (重複あり) を含む。
