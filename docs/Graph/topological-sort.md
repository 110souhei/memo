# トポロジカルソート

コード: [`Graph/topological-sort.hpp`](../../Graph/topological-sort.hpp) (要 [`Graph/graph-template.hpp`](../../Graph/graph-template.hpp))

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ABC223 D - Restricted Permutation](https://atcoder.jp/contests/abc223/tasks/abc223_d) (辞書順最小)
- [ ] [ABC291 E - Find Permutation](https://atcoder.jp/contests/abc291/tasks/abc291_e) (一意かどうかは隣どうしに辺があるかで見る)

## 説明

有向グラフの頂点を、すべての辺が前から後ろへ向くように並べる。並べ方のうち辞書順最小のものを返す。閉路があれば並べられないので空を返す。

## 使い方

- `topological_sort(g)`: `Graph<T>` の有向グラフ g のトポロジカル順序 (辞書順最小) の `vector<int>`。閉路があれば空。O(V log V + E)

## 注意

- 自己ループも閉路として扱う。
- `add_edge` (無向辺) を使ったグラフは両向きの辺になるので、辺があれば必ず閉路になる。
- 頂点数 0 のときも空を返す。

## テスト

[`test/topological-sort/`](../../test/topological-sort/) にジェネレータ・解答・愚直解がある。愚直解は順列を辞書順に全部試す。
