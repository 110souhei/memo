# 永続セグメント木

コード: [`DataStructure/persistent-segment-tree.hpp`](../../DataStructure/persistent-segment-tree.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Rectangle Sum](https://judge.yosupo.jp/problem/rectangle_sum) (点を x でソートして y ごとの重みの版を作り、2 つの版の `prod` の差)
- [ ] [Library Checker - Range Kth Smallest](https://judge.yosupo.jp/problem/range_kth_smallest) (先頭 i 個の値ごとの個数を版 i にして、`max_right_diff`)
- [ ] [ABC339 G - Smaller Sum](https://atcoder.jp/contests/abc339/tasks/abc339_g) (値の小さい順に位置へ入れた版を作り、X 以下の版で `prod`。クエリがオンラインでも解ける)
- [ ] [ABC253 F - Operations on a Matrix](https://atcoder.jp/contests/abc253/tasks/abc253_f) (列への区間加算を差分の点加算にして版を残し、行を代入した時点の版との累積和の差)

## 説明

1 点を変えるたびに、根から葉までの O(log N) 個のノードだけを新しく作り、ほかのノードは前の版と共有するセグメント木。過去のどの版にも区間の集約ができ、古い版から別の版を作る (枝分かれする) こともできる。

版は根のノード番号 (int) で表す。根 0 は「すべて e」の版で、作るのに O(1) しかかからない (ノード 0 は子も自分自身で、どの大きさの区間にも使い回す)。そのため、すべて e から始めて点更新するだけなら N を 10^9 程度まで大きくしても、更新した分のノードしか作らない。

「x 座標の小さい順に点を入れた版」「先頭 i 個を入れた版」のように版を並べると、2 つの版の差で長方形の中の点の和や区間の k 番目が求まる。

## 使い方

- `PersistentSegmentTree seg(n, op, e)`: 長さ n。`op(a, b)` は結合 (S, S) -> S、`e` は単位元。S は `e` の型で決まる (`0` と書くと int になるので、ll なら `0LL`)。
- `seg.build(v)`: 配列 v (`vector<S>`、長さ n) の版を作って根を返す。O(N)
- `seg.set(t, k, x)`: 版 t の a[k] を x にした版の根を返す。版 t はそのまま残る。O(log N)
- `seg.apply(t, k, x)`: 版 t の a[k] を `op(a[k], x)` にした版の根を返す (加算など)。O(log N)
- `seg.get(t, k)`: 版 t の a[k]。O(log N)
- `seg.prod(t, l, r)`: 版 t の `op(a[l], ..., a[r - 1])` (半開区間、l >= r なら e)。O(log N)
- `seg.all_prod(t)`: 版 t の全体の集約。O(1)
- `seg.max_right(t, l, f)`: 版 t で `f(prod(t, l, r))` が true になる最大の r (0 <= l <= n)。`f(e)` は true で、r を増やすとどこかから false になること。O(log N)
- `seg.max_right_diff(t0, t1, l, sub, f)`: 2 つの版の差 `sub(版 t1, 版 t0)` を 1 つの配列とみなして `max_right` をする。`sub` は `op(sub(a, b), sub(c, d)) == sub(op(a, c), op(b, d))` を満たすこと (和に対する引き算など)。O(log N)

```cpp
// 長方形の中の点の重みの和 (pts は x でソート済み、y は 0 以上 m 未満に圧縮しておく)
PersistentSegmentTree seg(m, [](ll a, ll b) { return a + b; }, 0LL);
vector<int> root = {0};   // root[i]: x の小さい方から i 個の点を入れた版
for (auto [x, y, w] : pts) root.push_back(seg.apply(root.back(), y, w));
ll s = seg.prod(root[xr], yl, yr) - seg.prod(root[xl], yl, yr);   // x の順で [xl, xr) 番目の点のうち、y が [yl, yr) のもの

// 区間 [l, r) の k 番目 (0-indexed) に小さい値 (値は 0 以上 m 未満に圧縮しておく)
PersistentSegmentTree cnt(m, [](int a, int b) { return a + b; }, 0);
vector<int> rt = {0};     // rt[i]: 先頭 i 個の値ごとの個数
for (int x : a) rt.push_back(cnt.apply(rt.back(), x, 1));
int v = cnt.max_right_diff(rt[l], rt[r], 0, minus<int>(), [&](int s) { return s <= k; });
```

## 注意

- 0-indexed。版を作る操作は根を返すだけなので、使う版の根は自分で持っておく。
- ノードは更新 1 回につき ⌈log2 N⌉ + 1 個増え、消えない。1 個は `2 * sizeof(int) + sizeof(S)` バイト (S = ll なら 16 バイト)。数が分かっていれば `seg.d.reserve(...)` で確保しておくとよい。
- 再帰の深さは O(log N)。
- 手元 (-O2) で N = Q = 2 × 10^5 のとき: rectangle_sum の形 (2 つの版の `prod` の差) で版を作るのに 0.12 秒、クエリに 0.9〜1.0 秒 (ノードは約 370 万個)。range_kth_smallest の形 (`max_right_diff`) で版を作るのに 0.1 秒、クエリに 0.3 秒。配列から作ってランダムな版に `set` と `prod` を 2 × 10^5 回で 0.11 秒。ノードがメモリ上に散らばるので、ふつうのセグメント木より遅い。

## テスト

[`test/persistent-segment-tree/`](../../test/persistent-segment-tree/) にジェネレータ・解答・愚直解がある。愚直解は版ごとに配列を丸ごとコピーして持ち、区間は端から順に計算する。前半は順番が大事なアフィン変換の合成で、すべて e の版 (根 0)・配列から作った版・それらから枝分かれした版に `set` / `apply` / `get` / `prod` をする。後半は先頭 i 個の値ごとの個数の版で、`max_right` と `max_right_diff` (lo から始める場合も) を確かめる。長さ 0 や 1、同じ値ばかりのケースを含む。
