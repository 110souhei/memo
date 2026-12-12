# 三角形の列挙・長さ 4 の閉路の数え上げ

コード: [`Graph/enumerate-triangles.hpp`](../../Graph/enumerate-triangles.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Enumerate Triangles](https://judge.yosupo.jp/problem/enumerate_triangles) (`enumerate_triangles` のコールバックで x_u x_v x_w を足す)
- [ ] [Library Checker - Counting C4's](https://judge.yosupo.jp/problem/counting_c4) (`count_c4_edges` の結果をそのまま出力する。多重辺あり)
- [ ] [ABC262 B - Triangle (Easier)](https://atcoder.jp/contests/abc262/tasks/abc262_b) (三角形の個数を数える。N ≤ 100 なので全探索でも解ける)

## 説明

無向グラフの三角形 (互いに辺で結ばれた 3 頂点) を O(M √M) で列挙する。辺を次数の小さい方から大きい方へ向けると、どの頂点も出次数が O(√M) になる。そのため、辺 u → v ごとに v から出る辺をすべて見ても O(M √M) で済む。三角形の個数も O(M √M) 個以下。

同じように次数の順を使って、長さ 4 の閉路の個数も O(M √M) で数える。閉路の中で次数の順が最大の頂点 v を決め、v から長さ 2 の道で行ける頂点 w ごとに道の本数を数えて、2 本の組を作る。

## 使い方

`Graph<int> g(n); g.add_edge(u, v);` で作った無向グラフを渡す (頂点は 0-indexed)。

- `enumerate_triangles(g, f)`: 三角形ごとに `f(u, v, w)` を 1 回ずつ呼ぶ。O(M √M)
- `count_c4(g)`: 長さ 4 の閉路の個数。O(M √M)
- `count_c4_edges(g)`: 辺の番号 (`add_edge` した順) ごとの、その辺を含む長さ 4 の閉路の個数の列。O(M √M)

```cpp
ll ans = 0;
enumerate_triangles(g, [&](int u, int v, int w) { ans += x[u] * x[v] % mod * x[w] % mod; });
```

## 注意

- 多重辺と自己ループがあってもよい。自己ループはどの関数でも無視する (`count_c4_edges` では 0)。
- 多重辺の扱いは関数で違う。`enumerate_triangles` は 1 本にまとめ、同じ 3 頂点に対して 1 回だけ呼ぶ。`count_c4` と `count_c4_edges` は別の辺として数える (4 本の辺の選び方の個数)。頂点だけで区別して数えたいときは、先に多重辺を除く。
- `f` に渡る 3 頂点は次数の小さい順 (同じなら番号の小さい順) で、番号順とは限らない。呼ばれる順番も決まっていない。
- `add_d_edge` で作った有向グラフには使えない。
- 多重辺が多いと `count_c4` は `ll` を超えうる (4 辺の閉路に M/4 本ずつ重ねると (M/4)^4 個。M = 2 × 10^5 なら収まり、3 × 10^5 では超える)。単純グラフなら心配ない。
- 手元で測った時間
  - `enumerate_triangles`: N = M = 10^5 のスター、完全グラフに近い密なグラフ (三角形 1.5 × 10^7 個)、ランダムのどれも 0.02 秒以下。
  - `count_c4`, `count_c4_edges`: N = M = 3 × 10^5 で、完全グラフに近い密なグラフが 0.5 秒、完全二部グラフが 0.4 秒、ランダムが 0.2 秒、スターが 0.1 秒以下。

## テスト

[`test/enumerate-triangles/`](../../test/enumerate-triangles/) にジェネレータ・解答・愚直解がある。愚直解は頂点の 3 つ組と 4 つ組の全探索。三角形は頂点を並べ替えた組の一覧を比べ、同じ三角形で 2 回呼ばれないことも確かめる。頂点なし、辺なし、自己ループだけ、完全グラフ、スター、パス、閉路、完全二部グラフ、多重辺の多いグラフを含む。
