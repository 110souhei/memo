# Monotone Minima と Monge な DP の高速化

コード: [`Misc/monotone-minima.hpp`](../../Misc/monotone-minima.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker: Min Plus Convolution (Convex and Arbitrary)](https://judge.yosupo.jp/problem/min_plus_convolution_convex_arbitrary) (行 k・列 j の要素を a[k - j] + b[j] (範囲外は大きい値) として `monotone_minima`)
- [ ] [EDPC Z - Frog 3](https://atcoder.jp/contests/dp/tasks/dp_z) (`monge_shortest_path(N - 1, c)`、c(i, j) = (h_j - h_i)^2 + C)
- [ ] [ABC355 G - Baseball](https://atcoder.jp/contests/abc355/tasks/abc355_g) (番兵 0, N + 1 を置き、c(x, y) = Σ_{x<i<y} P_i min(i - x, y - i) で K + 1 辺の `monge_k_edge_shortest_path`。c(0, N + 1) は大きい値にする)

## 説明

- Monotone minima: h × w 行列で、各行の最小値を取る列 (同じなら最も左) が行について単調非減少なとき、全ての行の最小値の列を求める。真ん中の行を全部見て、上と下の行は列の範囲を絞って分割統治する。f を O((h + w) log h) 回呼ぶ。Monge な行列はこの条件を満たす。片方が凸な min-plus 畳み込みや、DP の 1 段ぶん (new[j] = min_i old[i] + c(i, j)、c が Monge) に使う。
- Monge な最短路: dp[j] = min_{i<j} dp[i] + c(i, j) は dp が前から順に決まる (オンライン) ので、monotone minima をそのまま使えない。ここでは **簡易版 LARSCH** (noshi91 の「簡易版 LARSCH Algorithm」) にした。O(n log n) で、分割統治 + monotone minima (O(n log^2 n)) より速く、本来の LARSCH (O(n)) より短い。区間を分割するコストの最小化 (区間 [i, j) のコストが c(i, j)) に使う。
- Alien DP: c が Monge なら、g(k) = 「ちょうど k 辺の最小コスト」は k について凸。全ての辺に λ を足した最短路を、同じコストなら辺が最少の路として求め、辺の数が k 以下になる最小の整数 λ を二分探索する。答えはそのときの最短路長 - λk。g の傾きは [-3 cmax, 3 cmax] にあるので O(n log n log cmax)。

## 使い方

- `monotone_minima(h, w, f)`: `vector<int>` で、i 行目の最小値の列 (同じなら最も左)。f(i, j) (0 <= i < h, 0 <= j < w) は `<` で比べられる値を返す。h >= 1 なら w >= 1。最小値は f(i, res[i])。O((h + w) log h)
- `monge_shortest_path(n, c)`: 頂点 0, 1, ..., n、i < j に重み c(i, j) の辺がある DAG で、0 からの最短路長 dp (長さ n + 1、dp[0] = 0)。c は 0 <= i < j <= n でだけ呼ぶ。値の型は c の返り値の型。O(n log n)
- `monge_k_edge_shortest_path(n, k, c, cmax)`: 0 から n へちょうど k 辺 (1 <= k <= n) で行く路の最小コスト。cmax は |c(i, j)| の上界で、cmax の型 (整数型) で計算する。O(n log n log cmax)
- 最大化は c の符号を反転する。

## 注意

- Monge: i < i' < j < j' で c(i, j) + c(i', j') <= c(i, j') + c(i', j)。凸関数 g で g(j - i)、単調な S と凸関数 h で h(S_j - S_i) (区間和の 2 乗など)、区間内の組の非負の重みの和は Monge。a_i + b_j を足しても Monge のまま。Monge でないと答えは正しくない。
- `monge_k_edge_shortest_path` は c(i, j) + λ (|λ| <= 3 cmax) を最大 n 個足すので、4 n cmax が型に収まること。λ が整数なので c は整数値。
- `monge_shortest_path` は同じ値なら辺の少ない方を選ぶ (Alien DP 用。値は変わらない)。
- 手元で `monotone_minima` が h = w = 10^6 (f が O(1)) で 0.02 秒、長さ 5 × 10^5 どうしの min-plus 畳み込みで 0.01 秒。`monge_shortest_path` が n = 2 × 10^5 で 0.007 秒。`monge_k_edge_shortest_path` が n = 2 × 10^5、cmax ≈ 1.4 × 10^12 (二分探索 44 回) で 0.28 秒。

## テスト

[`test/monotone-minima/`](../../test/monotone-minima/) にジェネレータ・解答・愚直解がある。愚直解は行ごとの全探索、O(n^2) の DP、辺の数ごとの O(n^3) の DP (k = 1, ..., n をまとめて)。行列は「最小値の位置を単調に選び、右に同じ値を置いたもの」、Monge な行列、全部同じ値、凸関数 g(j - x_i)。コストは凸関数 g(j - i)、区間和の 2 乗 + 定数 (大きい値も)、区間内の非負の重みの和 + a_i + b_j、定数、1 次関数 (同じコストの路が多い)、|j - i - L|。h = 0、w = 1、n = 0, 1 を含む。範囲外の (i, j) で関数を呼んでいないかも解答側で確かめる。
