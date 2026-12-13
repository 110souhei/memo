# Functional Graph (出次数 1 のグラフ)

コード: [`Graph/functional-graph.hpp`](../../Graph/functional-graph.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明
`FunctionalGraph` は 0〜n-1 までの頂点を持つ関数グラフ `f` を扱う。  
各頂点が 1 つの隣接頂点しか持たないため，  
尾とサイクル構造が決まり，  
`dist` 、`cycle_len` 、`same_cycle` 、`jump` を高速に求められる。  
計算量は構築 `O(n log n)`、クエリ `O(log n)`。

## 使い方

- `FunctionalGraph(const vector<int>& f)`  
  0-indexed `f` を与えて構築。`O(n log n)`。  
- `int dist(int v) const`  
  頂点 `v` がサイクルに到達するまでのステップ数。`O(1)`。  
- `int cycle_len(int v) const`  
  `v` が属するサイクルの長さ。`O(1)`。  
- `bool same_cycle(int u, int v) const`  
  `u` と `v` が同じサイクルに到達するか。`O(1)`。  
- `int jump(int v, long long k) const`  
  `f` を `k` 回適用した頂点。`O(log n)`。  
  `k` は 0 以上。`k` が大きすぎてもサイクル長で割り切る。

## 注意

- `f` の値は `[0, n)`。  
- `n` は 1 以上。  
- `k` は 0 以上。  
- `jump` は `k > dist[v]` の場合は  
  `k = dist[v] + (k - dist[v]) % cycleLen_[v]` として計算。  
- 速度：手元で `N = Q = 2 × 10^5`、`k up to 10^18` の最大ケースで  
  `0.11 秒` (sol.cpp 全体)

## テスト

[`test/functional-graph/`](../../test/functional-graph/)  
にジェネレータ・解答・愚直解がある。  
愚直解は  
`while (k-- > 0) v = f[v];`  
を `O(k)` で実行している。  
ジェネレータは大きいケースに  
`n, q ≤ 2×10^5`、`k` を `10^18` まで出力する。
