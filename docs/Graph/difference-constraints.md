# 牛ゲー (差分制約)

コード: [`Graph/difference-constraints.hpp`](../../Graph/difference-constraints.hpp) (要 [`Graph/graph-template.hpp`](../../Graph/graph-template.hpp))

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ABC404 G - Specified Range Sums](https://atcoder.jp/contests/abc404/tasks/abc404_g) (累積和を変数にする)
- [ ] [ABC216 G - 01Sequence](https://atcoder.jp/contests/abc216/tasks/abc216_g) (制約が多いので O(NM) では間に合わない。辺のコストを非負にしてダイクストラにする方針の確認用)

## 説明

`x_v - x_u <= w` の形の制約 (差分制約) をいくつか満たす x について、矛盾がないかの判定、解を 1 つ求めること、x_s を固定したときの各 x_v の最大値を求めることができる。

制約 `x_v - x_u <= w` を辺 u → v (コスト w) とみると、x_s = 0 のときの x_v の最大値は s から v への最短距離になる。負閉路があれば矛盾している。

## 使い方

- `DifferenceConstraints<T> dc(n)`: 変数 x_0, ..., x_{n-1}。
- `dc.add(u, v, w)`: 制約 `x_v - x_u <= w` を足す。
  - `x_v - x_u >= w` は `add(v, u, -w)`、`x_v - x_u == w` は両方を足す。
- `dc.feasible()`: 矛盾がなければ true。O(NM)
- `dc.solution()`: すべての制約を満たす解を 1 つ (値はすべて 0 以下)。矛盾していれば空。O(NM)
- `dc.max_from(s)`: x_s = 0 としたときの各 x_v の最大値。上限がない (s から v へ行けない) なら `numeric_limits<T>::max()`。矛盾していれば空。O(NM)
  - 「x_t - x_s の最大値」は `max_from(s)[t]`。最小値は `-max_from(t)[s]`。

## 注意

- 負閉路はどこにあっても矛盾なので、s から行けない負閉路でも `max_from` は空を返す。
- 制約のコストがすべて非負なら、`Graph/dijkstra.hpp` で速く解ける。
- 整数の制約なら答えも整数になる。

## テスト

[`test/difference-constraints/`](../../test/difference-constraints/) にジェネレータ・解答・愚直解がある。愚直解は x_s = 0 にしてほかの変数を総当たりする。`solution()` が制約を満たしているかは解答側で確かめる。
