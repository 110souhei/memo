# 最小費用流

コード: [`Graph/min-cost-flow.hpp`](../../Graph/min-cost-flow.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ACL Practice E - MinCostFlow](https://atcoder.jp/contests/practice2/tasks/practice2_e) (コストを「大きい定数 - 値」にして最大化を最小化に直す)
- [ ] [Library Checker: Assignment Problem](https://judge.yosupo.jp/problem/assignment) (二部グラフで N 流す)

## 説明

有向グラフで、s から t へ流量を流すときのコスト (辺ごとに 流量 × コスト の和) の最小値を、ポテンシャル付きのダイクストラ (primal-dual) で求める。流量とコストの関係 (下に凸な折れ線) も得られる。

## 使い方

- `MinCostFlow<Cap, Cost> mcf(n)`: 頂点数 n。
- `mcf.add_edge(from, to, cap, cost)`: 容量 cap、1 単位あたりのコスト cost の辺。辺番号を返す。
- `mcf.flow(s, t, limit)`: s から t へ最大 limit (省略時は流せるだけ) 流し、`{流量, 最小コスト}` を返す。O(F (E + V) log V) (F は流量)
- `mcf.slope(s, t, limit)`: 流量とコストの折れ線の頂点 `{流量, コスト}` の列。(0, 0) から始まり、傾き (1 単位あたりのコスト) は単調に増える。
- `mcf.get_edge(i)` / `mcf.edges()`: 辺ごとの `{from, to, cap, flow, cost}`。

## 注意

- 負のコストの辺があってもよい (最初に Bellman-Ford でポテンシャルを作る、O(VE))。ただし負閉路はだめ。
- s != t。
- `Graph<T>` の辺は値を 1 つしか持たず、容量とコストの両方を表せないので、`Graph<T>` からは作れない。
- 計算量は流量 F に比例するので、F が大きくて経路が多いと遅い。

## テスト

[`test/min-cost-flow/`](../../test/min-cost-flow/) にジェネレータ・解答・愚直解がある。愚直解は各辺の流量を全部試し、流量ごとの最小コストから折れ線を作る。負のコスト (DAG)、自己ループ、多重辺を含む。流し方が容量制約・流量保存・コストを満たすかは解答側で確かめる。
