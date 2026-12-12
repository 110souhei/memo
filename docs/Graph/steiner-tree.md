# 最小シュタイナー木 (Dreyfus-Wagner)

コード: [`Graph/steiner-tree.hpp`](../../Graph/steiner-tree.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Minimum Steiner Tree](https://judge.yosupo.jp/problem/minimum_steiner_tree) (`cost()` と `tree()` の `idx`。重みの和が int を超えるので `Graph<ll>`)
- [ ] [ABC364 G - Last Major City](https://atcoder.jp/contests/abc364/tasks/abc364_g) (都市 1..K-1 をターミナルにして、`dp.back()[i]` を答える)
- [ ] [ABC395 G - Minimum Steiner Tree 2](https://atcoder.jp/contests/abc395/tasks/abc395_g) (s ごとに 1..K と s をターミナルにして作り、`dp.back()[t]` を表にしておく)

## 説明

重みが非負の無向グラフで、K 個のターミナルを全部つなぐ木の最小の重みを求め、使う辺を復元する。ターミナル以外の頂点は通っても通らなくてもよい。N は大きくてよいが K は 10 前後まで。

`dp[S][v]` (ターミナルの集合 S と頂点 v をつなぐ最小の重み) を S の小さい順に求める。v で 2 つの木をつなぐ遷移と、辺で v を動かす遷移 (S ごとに Dijkstra) からなる。O(3^K N + 2^K (N + M) log N)、メモリ O(2^K N)。

## 使い方

- `SteinerTree<T> st(g, terminals)`: `g` は `Graph<T>` (無向)、`terminals` は頂点の列 (0-indexed)。作るときに表を全部計算する
- 集合 S は bit の列で、bit i が `terminals[i]`
- `st.cost()`, `st.cost(S)`: 全部のターミナル、または S をつなぐ最小の重み。O(1)
- `st.dp[S][v]`: S と頂点 v をつなぐ最小の重み。v はターミナルでなくてもよい
- `st.tree()`, `st.tree(S)`, `st.tree(S, v)`: `cost()`, `cost(S)`, `dp[S][v]` を達成する木の辺 (`Edge<T>` の列。番号は `idx`)。1 回 O(K N)
- `SteinerTree<T>::MAX`: つなげないときの値 (`T` の最大値の半分。2 つ足してもあふれない)

シュタイナー森 (組ごとにつながっていればよく、違う組はつながってもつながらなくてもよい) は、まとめてつなぐ組の分け方を DP で決める。ターミナル 2i と 2i+1 を組にするとき:

```cpp
vector<ll> f(1 << h, 0);   // h = 組の数。f[s]: s に入る組をそれぞれつなぐ最小の重み
for (int s = 1; s < 1 << h; s++) {
    int t = 0;
    rep(i, h) if (s >> i & 1) t |= 3 << (2 * i);
    f[s] = st.cost(t);
    for (int a = (s - 1) & s; a; a = (a - 1) & s) f[s] = min(f[s], f[a] + f[s ^ a]);
}
```

## 注意

- つなげないとき、`cost` と `dp` は `MAX`、`tree` は空。`tree` は K = 1 などでも空になるので、つなげるかどうかは `cost() < st.MAX` で調べる。
- K = 0 と S = 0 は重み 0、`tree()` と `tree(0)` は空 (`dp[0][v]` は 0)。K = 1 も重み 0 で辺なし。
- ターミナルは重複してよい。取り除かずに別の bit として扱う (K はその分増える)。
- 重みは非負。辺の重みの総和は `T` の最大値の半分未満にする (`int` なら約 10^9 まで。超えるなら `Graph<ll>` にする)。
- 返すのは重みの和が最小の木。重み 0 の辺があるとき、ターミナルでない葉が重み 0 でつかないことまでは証明していない (ランダムなグラフでは出なかった)。
- 自己ループ・多重辺があってもよい。有向グラフには使えない。
- 速度 (手元、`ll`): N = 100、M = 1000、K = 12 で 0.07 秒。N = 4000、M = 8000 は K = 9 で 0.5 秒、K = 12 で 4.5 秒 (メモリ約 200 MB)。

## テスト

[`test/steiner-tree/`](../../test/steiner-tree/) にジェネレータ・解答・愚直解がある。愚直解は辺の部分集合の全探索 (M は 12 以下)。`cost()`、`dp` の全部の値、上のシュタイナー森の値を比べる。解答側では、すべての S と v について、返した辺が実在し、閉路がなく、S と v をつなぎ、重みの和が一致することと、`T` が `int`, `ll`, `double` で同じ値になることを確かめる。N = 0、N = 1、K = 0、K = 1、ターミナルの重複、非連結、自己ループ、多重辺、重み 0、パス、スター、格子、完全グラフを含む。
