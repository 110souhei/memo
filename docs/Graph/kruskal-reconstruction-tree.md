# Kruskal 再構成木

コード: [`Graph/kruskal-reconstruction-tree.hpp`](../../Graph/kruskal-reconstruction-tree.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

与えられた無向グラフの辺を重みの昇順で統合し、各統合で新しいノードを作る再構成木を構築する。  
再構成木の任意の二点に対して、最小最大辺重み（ボトルネック）を LCA を二分昇上で高速に求める。  
計算量は `O((n+m) log (n+m))` で、クエリは `O(log (n+m))` で回答できる。

## 使い方

- `KruskalTree(int n, vector<tuple<int, int, long long>> edges)` :  
  `n` は元頂点数。 `edges` は `(u, v, w)` で 0-indexed かつ半開区間の端点。  
  辺を重みでソートし、Union-Find で統合。O(m log m)

- `bool connected(int u, int v)` :  
  元頂点 `u` と `v` が同一連結成分に属するか確認する。  
  O(α(n))

- `long long bottleneck(int u, int v)` :  
  `u` と `v` が接続なら最小最大辺重み（LCA のノード重み）を返し、未接続なら `-1`、同点なら `0` を返す。  
  O(log (n+m))

## 注意

- `u, v` は 0-indexed。  
- 再構成木は深さが最大で `2n-1`、`node_weight` は葉は `0`。  
- 速度: 手元で `N = M = Q = 2 × 10^5` の最大ケース (`gen 1 big`) が `0.27 秒`（`sol.cpp` 全体）。

## テスト

[`test/kruskal-reconstruction-tree/`](../../test/kruskal-reconstruction-tree/) にジェネレータ・解答・愚直解がある。  
愚直解は「全てのクエリについて、全点を結んだ状態を毎回作り直し、結合判定と最小最大辺重みを重み順に union‑find で調べる」もので、端のケースは `m = 0`（辺なし）と `n = 1`（1点）を含む。
