# 全域木の数え上げ (行列木定理)

コード: [`Math/count-spanning-trees.hpp`](../../Math/count-spanning-trees.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Counting Spanning Trees (Undirected)](https://judge.yosupo.jp/problem/counting_spanning_tree_undirected) (そのまま呼ぶ)

## 説明

無向多重グラフの全域木の個数を mod 998244353 で求める。行列木定理 (Kirchhoff) により、ラプラシアン L (対角に次数、非対角に -(u, v 間の辺の本数)) から任意の 1 行 1 列を除いた行列の行列式が答えになる。行列式は mod p 上のガウスの消去法 (逆元はフェルマーの小定理) で求める。O(N^3 + M)。

## 使い方

```cpp
vector<pair<int, int>> edges = {{0, 1}, {1, 2}, {2, 0}};   // 0-indexed
long long c = count_spanning_trees(3, edges);               // 3
```

- 多重辺は別の辺として数える。自己ループは無視する
- n = 1 は 1、非連結なら 0

## 注意

- 剰余は prelude の `mod` (998244353)。別の素数で数えたいときは `mod` を書き換える
- N = 500 で手元 0.1 秒程度。O(N^2) のメモリを使う

## テスト

`test/count-spanning-trees/`: n = 1〜6、m = 0〜10 (自己ループ・多重辺あり) のグラフで、n - 1 本の辺の組を全部試して連結なものを数える愚直解と比べる。`gen <seed> big` は n = 500、m = 10^5。
