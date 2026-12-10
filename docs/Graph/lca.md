# 最小共通祖先 (LCA, ダブリング)

コード: [`Graph/lca.hpp`](../../Graph/lca.hpp) (要 [`Graph/graph-template.hpp`](../../Graph/graph-template.hpp))

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker: Lowest Common Ancestor](https://judge.yosupo.jp/problem/lca)
- [ ] [Library Checker: Jump on Tree](https://judge.yosupo.jp/problem/jump_on_tree) (`jump`)
- [ ] [ABC014 D - 閉路](https://atcoder.jp/contests/abc014/tasks/abc014_4) (`length(u, v) + 1`)
- [ ] [ABC267 F - Exactly K Steps](https://atcoder.jp/contests/abc267/tasks/abc267_f) (直径の両端を根にした 2 つの LCA で `la`)

## 説明

根付き木で、2 頂点の最小共通祖先、2 頂点間の距離、k 個上の祖先、パス上の k 番目の頂点をダブリングで求める。

## 使い方

- `LCA<T> lca(g, root = 0)`: `Graph<T>` の木 g を root を根として前計算する。O(N log N)
- `lca.lca(u, v)`: u と v の最小共通祖先。O(log N)
- `lca.length(u, v)`: u-v パスの辺の本数。O(log N)
- `lca.distance(u, v)`: u-v パスのコストの和。O(log N)
- `lca.la(v, k)`: v の k 個上の祖先 (k = 0 なら v)。k が深さを超えるか負なら -1。O(log N)
- `lca.jump(u, v, k)`: u から v へ向かうパスで、u から k 本進んだ頂点。k がパスの長さを超えるか負なら -1。O(log N)
- `lca.depth[v]`, `lca.dist[v]`: 根からの辺の本数、コストの和。

## 注意

- g は木 (連結) であること。root と別の連結成分の頂点を渡すと壊れる。
- 非再帰なので深い木でもスタックは溢れない。メモリは N log N 個の int。

## テスト

[`test/lca/`](../../test/lca/) にジェネレータ・解答・愚直解がある。愚直解は親をたどってパスを作る。ランダムな木・パスに近い木・スター、頂点数 3000 まで。
