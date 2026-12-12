# Level Ancestor (K 個上の祖先、道の K 番目の頂点)

コード: [`Graph/level-ancestor.hpp`](../../Graph/level-ancestor.hpp) (要 [`Graph/graph-template.hpp`](../../Graph/graph-template.hpp))

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker: Jump on Tree](https://judge.yosupo.jp/problem/jump_on_tree) (`jump(s, t, i)` をそのまま出す)
- [ ] [Library Checker: Lowest Common Ancestor](https://judge.yosupo.jp/problem/lca) (`add_d_edge(p_i, i)` で木を作って `lca`)
- [ ] [ABC267 F - Exactly K Steps](https://atcoder.jp/contests/abc267/tasks/abc267_f) (直径の両端 a, b を BFS で求め、a と b を根にした 2 つを作る。u から遠い方の根で `la(u, k)`)
- [ ] [ABC014 D - 閉路](https://atcoder.jp/contests/abc014/tasks/abc014_4) (`dist(a, b) + 1`)

## 説明

根付き木で、頂点 v の k 個上の祖先 (level ancestor) を前計算 O(N log N)、クエリ O(1) で求める。長い道への分解 (各頂点で一番深くまで続く子を同じ道にする) をして、各道の上に道と同じ長さのはしご (ladder) を伸ばしておく。2^i ≤ k < 2^(i+1) のとき、ダブリングの表で 2^i 個上がった先の道の下には 2^i 個以上の頂点があるので、残りの k - 2^i 個はその道かはしごの上で 1 回で引ける。

LCA は行きがけ順の上のスパーステーブル (区間の親の番号の最小) で O(1)。これと合わせて、2 頂点の距離と、u から v への道の k 番目の頂点も O(1) で求める。

### 似たライブラリとの使い分け

- [`Graph/lca.hpp`](../../Graph/lca.hpp) (`LCA`、ブランチ `lib/tree`): ダブリング。クエリ O(log N)。辺のコストの和 `distance` がある。コストが要るときや、短く書きたいときはこちら。
- [`Graph/hld.hpp`](../../Graph/hld.hpp) (`HLD`、ブランチ `lib/hld`): 前計算 O(N)、`la`・`lca`・`dist` は O(log N)。パスや部分木をセグメント木に載せるならこちら。メモリも少ない。`jump` はないが `la` と `lca` で書ける。
- このライブラリ (`LevelAncestor`): クエリが木の形によらず O(1)。`la` や `jump` を大量に呼ぶとき、HLD の O(log N) が重くなる形 (完全二分木のように軽い辺が多い木) でも速さが変わらない。その代わりメモリが N log N の 2 倍。
- 3 つとも同じ名前の関数 (`la`, `lca`, `jump`) を持つが、構造体の名前が違うので同時に貼ってもぶつからない。距離の名前は `HLD` に合わせて `dist` (辺の本数)。`LCA` では辺の本数が `length`、コストの和が `distance`。

## 使い方

- `LevelAncestor<T> t(g, root = 0)`: `Graph<T>` の木 g を root を根として前計算する。辺は無向 (`add_edge`) でも、親から子への有向 (`add_d_edge(親, 子)`) でもよい。辺のコストは使わない。O(N log N)
- `t.la(v, k)`: v の k 個上の祖先 (k = 0 なら v)。k が負か v の深さを超えるなら -1。O(1)
- `t.lca(u, v)`: u と v の最小共通祖先。O(1)
- `t.dist(u, v)`: u-v パスの辺の本数。O(1)
- `t.jump(u, v, k)`: u から v へ向かうパスの k 番目の頂点 (0 番目が u、`dist(u, v)` 番目が v)。k が負か `dist(u, v)` を超えるなら -1。O(1)
- `t.depth[v]`: 根からの辺の本数。
- root から届かない頂点 (森の別の木) は `depth` が -1 で、その頂点を含むクエリはどれも -1 を返す。頂点数 0 のグラフも作れる (クエリは呼べない)。

## 注意

- 頂点番号の範囲外は確かめない。
- 非再帰 (BFS) なので深い木でもスタックは溢れない。
- メモリはおよそ (log2(最大の深さ) + log2 N + 7) N 個の int。パス N = 5 × 10^5 で 90 MB ほど。ランダムな木やスターは深さが小さいのでダブリングの表が短い。
- 手元 (-O2) で N = Q = 5 × 10^5 の前計算 / `la` Q 回 / `dist` と `jump` を Q 回ずつ:
  - パス: 75 ms / 11 ms / 35 ms (同じ入力で `LCA` は 63 / 95 / 356 ms、`HLD` は 65 / 4 / 7 ms)
  - スター: 41 ms / 5 ms / 19 ms (`LCA` は 22 / 9 / 1017 ms、`HLD` は 32 / 6 / 15 ms)
  - ランダムな木 (親を前の頂点から一様に選ぶ): 59 ms / 14 ms / 35 ms (`LCA` は 59 / 17 / 890 ms、`HLD` は 83 / 15 / 61 ms)
  - 完全二分木: 44 ms / 15 ms / 47 ms (`LCA` は 47 / 23 / 1127 ms、`HLD` は 73 / 32 / 114 ms)
  - パスやスターは HLD の重い道が少ないので HLD のほうが速い。測るたびに 2 割ほどぶれる。3 つの答えは一致した。

## テスト

[`test/level-ancestor/`](../../test/level-ancestor/) にジェネレータ・解答・愚直解がある。愚直解は親を 1 つずつたどって、祖先、LCA、道の頂点列を作る。各クエリで `la(u, k)`、`lca`、`dist`、`jump(u, v, k)` を比べる。頂点数 7 以下では全クエリ (k = -1 から n まで) を試す。頂点数 0 と 1、ランダムな木・パス・パスに近い木・スター・二分木・パスの先にスター・長い枝が多い木、森 (root から届かない頂点)、親から子への有向辺、頂点番号を並べ替えないケースを含む。
