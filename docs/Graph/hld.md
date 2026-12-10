# HL 分解 (Heavy-Light Decomposition)

コード: [`Graph/hld.hpp`](../../Graph/hld.hpp) (要 [`Graph/graph-template.hpp`](../../Graph/graph-template.hpp))

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker: Vertex Add Path Sum](https://judge.yosupo.jp/problem/vertex_add_path_sum) (BIT と組み合わせる)
- [ ] [Library Checker: Vertex Add Subtree Sum](https://judge.yosupo.jp/problem/vertex_add_subtree_sum) (`subtree`)
- [ ] [Library Checker: Lowest Common Ancestor](https://judge.yosupo.jp/problem/lca)
- [ ] [ABC294 G - Distance Queries on a Tree](https://atcoder.jp/contests/abc294/tasks/abc294_g) (辺の値を子に置いて `path(u, v, true)`)

## 説明

根付き木の頂点を、重い子を先にたどる順に並べ直す。木のパスは O(log N) 個の連続区間に、部分木は 1 個の連続区間になるので、セグメント木や BIT と組み合わせてパスや部分木の値を扱える。

## 使い方

- `HLD<T> h(g, root = 0)`: `Graph<T>` の木 g を root を根として分解する。O(N)
- `h.in[v]`: v の並べ直したあとの位置。`h.order[i]`: 位置 i の頂点。初期値は `seg[h.in[v]] = a[v]` のように置く。
- `h.path(u, v, edge = false)`: u-v パスを覆う位置の半開区間 `[l, r)` の列 (O(log N) 個)。edge = true なら lca を除く (辺の値をその辺の子側の頂点に置くとき)。
- `h.subtree(v)`: v の部分木の位置の半開区間 `{l, r}`。
- `h.lca(u, v)`, `h.dist(u, v)` (辺の本数), `h.la(v, k)` (k 個上の祖先、なければ -1)。O(log N)
- `h.par`, `h.depth`, `h.sz`, `h.head` (重いパスの先頭)。

## 注意

- `path` の区間の順番は u から v の順ではない。和や max のように順番によらない演算に使う。順番が要る演算 (行列の積など) では向きを自分で管理する。
- g は木 (連結) であること。
- 非再帰なので深い木でもスタックは溢れない。

## テスト

[`test/hld/`](../../test/hld/) にジェネレータ・解答・愚直解がある。愚直解は親をたどる。頂点パス和、辺パス和、部分木和、lca、dist、la を比べる。ランダムな木・パスに近い木・幅の広い木を含む。
