# 全方位木 DP (Rerooting)

コード: [`Graph/rerooting.hpp`](../../Graph/rerooting.hpp) (要 [`Graph/graph-template.hpp`](../../Graph/graph-template.hpp))

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [EDPC V - Subtree](https://atcoder.jp/contests/dp/tasks/dp_v) (逆元を使わないので M が素数でなくてよい)
- [ ] [ABC220 F - Distance Sums 2](https://atcoder.jp/contests/abc220/tasks/abc220_f)
- [ ] [ABC348 E - Minimize Sum of Distances](https://atcoder.jp/contests/abc348/tasks/abc348_e) (頂点の重み付き)
- [ ] [Library Checker: Tree Path Composite Sum](https://judge.yosupo.jp/problem/tree_path_composite_sum)

## 説明

木 DP を「すべての頂点を根にした場合」について O(N) でまとめて求める。各頂点で「その頂点を根にしたときの DP の値」を返す。

DP は次の形で書けるものに限る:

```
dp(v) = add_vertex( merge_{子 c} add_edge(dp(c), 辺 v→c), v )
```

## 使い方

- `rerooting(g, e, merge, add_edge, add_vertex)`: `Graph<T>` の木 g で、各頂点を根にした DP の値の `vector<S>` を返す。O(N) 回の演算
  - `e`: merge の単位元 (S 型)。
  - `merge(S a, S b) -> S`: 子の値をまとめる。結合的かつ可換であること。
  - `add_edge(S x, const Edge<T>& ed) -> S`: 子側の値 x を、辺 ed (ed.from が親側、ed.to が子側) を通して親から見た値にする。
  - `add_vertex(S x, int v) -> S`: 子をまとめた値 x に頂点 v 自身を加える。

```cpp
// 各頂点からいちばん遠い頂点までの距離
auto far = rerooting(g, 0LL, [](ll a, ll b) { return max(a, b); },
                     [](ll x, const Edge<ll>& e) { return x + e.cost; },
                     [](ll x, int v) { return x; });
// 全頂点への距離の和: S = {頂点数, 距離の和}
using S = pair<ll, ll>;
auto ds = rerooting(g, S{0, 0}, [](S a, S b) { return S{a.first + b.first, a.second + b.second}; },
                    [](S x, const Edge<ll>& e) { return S{x.first, x.second + x.first * e.cost}; },
                    [](S x, int v) { return S{x.first + 1, x.second}; });
```

## 注意

- 各頂点で前から・後ろからの累積 merge を取るので、merge の逆演算は要らない。
- g は木 (連結) であること。非再帰。

## テスト

[`test/rerooting/`](../../test/rerooting/) にジェネレータ・解答・愚直解がある。いちばん遠い頂点までの距離、距離の和、EDPC V と同じ数え上げの 3 つを、各頂点を根にして木 DP をやり直す愚直解と比べる。
