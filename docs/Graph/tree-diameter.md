# 木の直径・中心

コード: [`Graph/tree-diameter.hpp`](../../Graph/tree-diameter.hpp) (要 [`Graph/graph-template.hpp`](../../Graph/graph-template.hpp))

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker: Tree Diameter](https://judge.yosupo.jp/problem/tree_diameter)
- [ ] [典型 90 問 003 - Longest Circular Road](https://atcoder.jp/contests/typical90/tasks/typical90_c)
- [ ] [ABC361 E - Tree and Hamilton Path 2](https://atcoder.jp/contests/abc361/tasks/abc361_e)
- [ ] [ABC222 F - Expensive Expense](https://atcoder.jp/contests/abc222/tasks/abc222_f) (頂点の重みを葉として足すと `ecc`)
- [ ] [ABC267 F - Exactly K Steps](https://atcoder.jp/contests/abc267/tasks/abc267_f) (直径の両端を根にした `LCA::la` と組み合わせる)

## 説明

木の直径 (いちばん遠い 2 頂点の距離) と、その 2 頂点を結ぶパス、各頂点の離心数 (その頂点からいちばん遠い頂点までの距離)、半径 (離心数の最小値)、中心 (離心数が最小の頂点) を求める。

## 使い方

- `TreeDiameter<T> td(g, root = 0)`: `Graph<T>` の木 g から計算する。root は最初に探索を始める頂点 (結果は変わらない)。O(N)
- `td.diameter`: 直径。
- `td.path`: 直径の一方の端からもう一方の端までの頂点列。
- `td.ecc[v]`: v の離心数。
- `td.radius()`: 半径。O(N)
- `td.center()`: 離心数が最小の頂点すべて (番号の小さい順)。O(N)

## 注意

- 辺のコストは 0 以上であること (負のコストがあると直径の求め方が成り立たない)。
- 辺のコストがすべて正なら中心は 1 個か 2 個。コスト 0 の辺があるとそれより多くなることがある。
- g は木 (連結) であること。森なら root の連結成分だけを見るが、`ecc` は他の成分で 0 になる。
- 非再帰なので深い木 (パス) でもスタックは溢れない。

## テスト

[`test/tree-diameter/`](../../test/tree-diameter/) にジェネレータ・解答・愚直解がある。愚直解は全頂点から DFS して全点対の距離を求める。コスト 0 の辺、10^12 規模のコスト、パスに近い木を含む。
