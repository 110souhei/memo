# Monge な重みの最短路と Alien DP

コード: [`Misc/monge-shortest-path.hpp`](../../Misc/monge-shortest-path.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [EDPC Z - Frog 3](https://atcoder.jp/contests/dp/tasks/dp_z) (足場を 0-indexed にして `monge_shortest_path_tree(N - 1, w)` の `dist[N - 1]`、w(i, j) = (h_j - h_i)^2 + C。h が単調なので Monge)
- [ ] [ABC218 H - Red and Blue Lamps](https://atcoder.jp/contests/abc218/tasks/abc218_h) (ランプ j を頂点 j、0 と N + 1 を番兵にして、赤いランプを順にたどる路。w(i, j) = -(A_{j-1} + A_j) (A_0 = A_N = 0) に、1 <= i かつ j = i + 1 <= N なら 2 A_i を足す。w(i, N + 1) = 0。答えは `-monge_d_edge_shortest_path(N + 1, R + 1, w)`)
- [ ] [ABC355 G - Baseball](https://atcoder.jp/contests/abc355/tasks/abc355_g) (0 と N + 1 を番兵にして、w(x, y) = Σ_{x<i<y} P_i min(i - x, y - i) (番兵の側は距離を数えない) を P_i と i P_i の累積和で O(1) で返す。w(0, N + 1) は 10^15 にする。`monge_d_edge_shortest_path(N + 1, K + 1, w)`)

ABC218 H と ABC355 G は、上の式をライブラリで解いたものと全探索 (N <= 13) を 3000 ケースずつ比べて一致した。

## 説明

頂点 0, 1, ..., N の DAG で、i < j の全ての組に重み w(i, j) の辺があり、w が **Monge** (i < i' < j < j' で w(i, j) + w(i', j') <= w(i, j') + w(i', j)) のときの最短路。列を区間に区切るコストの最小化 (区間 [i, j) のコストが w(i, j)) がこの形になる。

- `monge_shortest_path_tree`: 0 から各頂点への最短距離と、復元用の直前の頂点。dist[j] = min_{i<j} dist[i] + w(i, j) は前から順に決まる (オンライン) ので、monotone minima をそのまま使えない。noshi91 の **簡易版 LARSCH** で w を O(N log N) 回呼ぶ。w(i, j) は dist[i] が確定してから呼ぶ。
- `monge_d_edge_shortest_path`: ちょうど D 本の辺で 0 から N へ行く最短距離 (Alien DP)。w が Monge なら g(k) = 「ちょうど k 本の最短距離」は k について凸。全ての辺に λ を足すと、最短路は g(k) + λk を最小にする k の路になる。
  - 同じ距離の路は辺の少ない方を選ぶ。この本数 cnt(λ) は λ について単調非増加なので、cnt(λ) <= D になる最小の整数 λ を二分探索する。g が整数値なら、その λ で D 本も最適 (傾き g(D + 1) - g(D) = -λ)。なので答えは「最短距離 - λD」で、**cnt(λ) が D と一致しなくてよい** (g が D の前後で一直線のときは一致しない)。一致したらそこで止める。
  - λ の範囲: g の傾きの最小値 g(2) - g(1) = min_m w(0, m) + w(m, N) - w(0, N) と最大値 g(N) - g(N - 1) = max_i w(i - 1, i) + w(i, i + 1) - w(i - 1, i + 1) を O(N) で正確に求める。λ = -(最小値) で cnt = 1、λ = -(最大値) - 1 で cnt = N なので、二分探索はこの間 (R = 傾きの最大値 - 最小値) で O(log R) 回。
  - 計算量 O(N log N log R)。D = 1, N はすぐ返す。

### 使い分け (lib/monotone-minima)

ブランチ `lib/monotone-minima` の `monotone_minima(h, w, f)` で、1 段ぶんの DP new[j] = min_{i<j} old[i] + w(i, j) を O(N log N) で解ける (i >= j の要素は大きい値にする)。これを D 回くり返すと O(D N log N)。

- D が小さい (D が二分探索の回数 log R、数十回より小さい程度) とき、または g(1), ..., g(D) が全部ほしい、D 本の路そのものを復元したい、値が整数でないときは段ごとに解く方
- D が大きいときはこちら (D によらず O(N log N log R))

なお同じブランチに、ほぼ同じことをする `monge_shortest_path` (dist だけを返す) と `monge_k_edge_shortest_path` (|w| の上界を渡す) がある。名前はぶつからないので両方を貼っても動く。こちらは直前の頂点を返し、λ の範囲を w から正確に求める (|w| の上界がいらない。w(0, N) だけ大きいときもあふれにくい)。

### 最大化

w が逆 Monge (不等式の向きが逆) のときの最大化は、-w を渡して結果の符号を反転する。ABC218 H がこの形。

### Monge かどうかの確かめ方

隣り合う 4 点の不等式 w(i, j) + w(i + 1, j + 1) <= w(i, j + 1) + w(i + 1, j) が、i + 1 < j (0 <= i, j + 1 <= N) の全てで成り立てばよい (足し合わせると一般の i < i' < j < j' になる)。式を立てたら、小さい入力で次を回すと確かめられる。

```cpp
for (int i = 0; i + 1 <= N; i++) for (int j = i + 2; j + 1 <= N; j++) assert(w(i, j) + w(i + 1, j + 1) <= w(i, j + 1) + w(i + 1, j));
```

Monge になる例: 凸関数 f で f(j - i)、単調な S と凸関数 h で h(S_j - S_i) (区間和の 2 乗など)、区間内の組 (p, q) の非負の重みの和 (2 次元の累積和)。a_i + b_j を足しても、Monge どうしを足しても Monge のまま。いちばん長い辺 w(0, N) と長さ 1 の辺 w(i, i + 1) は不等式の右辺にしか出ないので、いくら増やしてもよい。

## 使い方

- `monge_shortest_path_tree(N, w)`: `MongePathTree<T>` を返す。`dist[v]` (0 から v への最短距離、`dist[0] = 0`)、`prev[v]` (最短路で v の直前の頂点、`prev[0] = -1`)、`cnt[v]` (その路の辺の数。最短路の中で最小)、`path(v)` (0 から v への頂点の列)。w(i, j) は 0 <= i < j <= N でだけ呼び、呼ぶときには dist[i] が確定している。N >= 0。w を O(N log N) 回呼ぶ
- `monge_d_edge_shortest_path(N, D, w)`: ちょうど D 本 (1 <= D <= N) で 0 から N へ行く最短距離。w は整数値。w を O(N log N log R) 回呼ぶ
- 値の型 T は w の返り値と `ll` の `common_type` (`int` を返しても `ll` で計算する。`__int128` も使える)。符号付き整数型か浮動小数点数型 (`monge_shortest_path_tree` だけ) にする

## 注意

- w が Monge でないと答えは正しくない。辺を禁止したいとき、その辺を定数の大きい値にすると Monge が壊れることが多い (j - i > L の辺を 10^15 にした例で 2000 ケース中 327 ケースが違った)。big × max(0, j - i - L) のような凸な罰則にする (同じ例で全て一致)。
- `monge_d_edge_shortest_path` は D 本の路そのものは返さない (最後の λ での路は D 本とは限らない)。
- あふれ: w(0, N) を除く |w| の最大値を c として、`monge_d_edge_shortest_path` の途中の値は 4 N c と 2 w(0, N) + 8c 程度まで大きくなる。T に収まること。
- 手元で `monge_shortest_path_tree` が w(i, j) = (S_j - S_i)^2 + C で N = 2 × 10^5 で 0.006 秒、N = 10^6 で 0.035 秒。`monge_d_edge_shortest_path` が同じ w (R ≈ 5 × 10^15〜10^17、二分探索 50 回強) で N = 2 × 10^5 で 0.35 秒、N = 10^6 で 2.1 秒。ABC218 H の最大ケースで 0.17 秒、ABC355 G で 0.14 秒。

## テスト

[`test/monge-shortest-path/`](../../test/monge-shortest-path/) にジェネレータ・解答・愚直解がある。愚直解は O(N^2) の DP と、辺の数ごとの O(N^3) の DP (D = 1, ..., N をまとめて)。入力が Monge かも確かめる。重みは、長さ 1, 2 を任意に決めて隣り合う 4 点の不等式の差 (非負) から残りを決めたもの (小さい値と 10^9 程度)、凸関数 f(j - i)、2 次元の累積和、区間和の 2 乗 (大きい値)、定数と 1 次関数 (同じ距離の路が多い)。負の重み、a_i + b_j の加算、w(0, N) に 10^18 を足すもの、長さ 1 の辺を増やすものを含む。N = 0 (解答側)、1, 2, 3 を含む。解答側で路を復元して距離と本数を確かめ、範囲外の (i, j) で w を呼んでいないか、dist[i] が確定する前に w(i, j) を呼んでいないか (i から出る辺を見た後に i へ入る辺を見ていないか)、int を返す w でも同じ答えかを確かめる。
