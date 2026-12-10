# オイラーツアー (部分木を区間にする)

コード: [`Graph/euler-tour.hpp`](../../Graph/euler-tour.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ABC202 E - Count Descendants](https://atcoder.jp/contests/abc202/tasks/abc202_e) (`in`, `out`, `depth`)
- [ ] [ABC294 G - Distance Queries on a Tree](https://atcoder.jp/contests/abc294/tasks/abc294_g) (BIT と組み合わせる。LCA は別に必要)

## 説明

根付き木を DFS して、各頂点を行きがけ順に並べる。頂点 v の部分木は、並べた列の連続する区間 [in[v], out[v]) になる。これで「部分木の和」「部分木に足す」などのクエリを、BIT やセグメント木の区間クエリに置き換えられる。

`Graph<T>` (`Graph/graph-template.hpp`) を入力に取る。再帰を使わないので、N = 5*10^5 の一本道のような深い木でも落ちない。

## 使い方

- `EulerTour<T> et(g, root)`: `Graph<T> g` を root (省略時 0) から DFS する。O(N + M)
- `et.in[v]`, `et.out[v]`: v の部分木は `et.order` の区間 [in[v], out[v])。部分木の大きさは `out[v] - in[v]`。
- `et.order[i]`: 行きがけ順で i 番目の頂点 (`order[in[v]] == v`)。
- `et.par[v]`: 親 (根は -1)。
- `et.depth[v]`: 根からの辺の本数。
- `et.dist[v]`: 根からの辺の重み (`cost`) の和。
- `et.is_ancestor(u, v)`: u が v の祖先か (u == v のときも true)。O(1)

例 (部分木の和): 値 `x[v]` を BIT の位置 `in[v]` に置くと、v の部分木の和は BIT の区間 [in[v], out[v]) の和。

例 (根からのパスの和): 頂点 c の値を w 増やすとき、BIT で区間 [in[c], out[c]) に w を足す (区間加算) と、位置 `in[v]` の値が「根から v までのパス上の値の和」になる。

## 注意

- 0-indexed。
- 木でない (閉路がある) グラフを渡すと、DFS 木について求める。root から行けない頂点は `in`, `out`, `par` が -1 のまま。
- 子を見る順は `g.g[v]` に辺を入れた順。

## テスト

[`test/euler-tour/`](../../test/euler-tour/) にジェネレータ・解答・愚直解がある。`gen <seed> large` で N = 5*10^5 の一本道を作れる。
