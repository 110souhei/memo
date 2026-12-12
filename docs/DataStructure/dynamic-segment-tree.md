# 動的セグメント木

コード: [`DataStructure/dynamic-segment-tree.hpp`](../../DataStructure/dynamic-segment-tree.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Point Set Range Composite (Large Array)](https://judge.yosupo.jp/problem/point_set_range_composite_large_array) (一次関数の合成を op にして `set` と `prod`)
- [ ] [ABC241 D - Sequence Query](https://atcoder.jp/contests/abc241/tasks/abc241_d) (値 (10^18 まで) を添字にして個数を持ち、`prod` と `max_right`。下の例)
- [ ] [ABC287 G - Balance Update Query](https://atcoder.jp/contests/abc287/tasks/abc287_g) (添字を `10^9 - 得点` にして (枚数, 得点の合計) を持ち、枚数の条件で `max_right`。座標圧縮せずオンラインで解ける)
- [ ] [ABC356 F - Distance Component Size Query](https://atcoder.jp/contests/abc356/tasks/abc356_f) ((最小の座標, 最大の座標, 隣どうしの差の最大, 個数) を持ち、「差の最大 <= K」で `max_right`。左向きは座標を反転した木をもう 1 本持つ)

## 説明

長さ N (10^18 まで) の列に対する、点の更新と区間の集約。はじめはすべて単位元 e で、`set` / `apply` した添字の分だけノードを作る。座標が大きいのに先読み (座標圧縮) ができない、オンラインの問題で使う。添字を値とみなして個数を持てば、大きな値の多重集合 (k 番目、x 以下の個数) としても使える。

op は可換でなくてよい。更新も集約も `max_right` も O(log N)、メモリは O(触った添字の種類数)。

1 つのノードが 1 つの添字とその値を持ち、左の子孫の添字 < 自分の添字 < 右の子孫の添字となるように置く。ノードの受け持つ区間は根が [0, N) で、子はその半分ずつなので、どんな順に入れても深さは ⌈log2 N⌉ + 1 以下になる。根から葉までの道をすべて作る素朴な方法 (更新 1 回で最大 61 個) と違い、ノードは触った添字 1 種類につき 1 個で済む。

## 使い方

- `DynamicSegmentTree seg(n, op, e)`: 長さ n。`op(a, b)` は結合 (S, S) -> S、`e` は単位元。S は `e` の型で決まる (`0` と書くと int になるので、ll なら `0LL`)。O(1)
- `seg.set(k, x)`: a[k] を x にする (0 <= k < n)。O(log N)
- `seg.apply(k, x)`: a[k] を `op(a[k], x)` にする (加算など)。O(log N)
- `seg.get(k)`: a[k] (触っていなければ e)。O(log N)
- `seg.prod(l, r)`: `op(a[l], ..., a[r - 1])` (半開区間、0 <= l <= r <= n、空なら e)。O(log N)
- `seg.all_prod()`: 全体の集約。O(1)
- `seg.max_right(l, f)`: `f(prod(l, r))` が true になる最大の r (0 <= l <= n)。`f(e)` は true で、r を増やすとどこかから false になること。触っていない添字では条件が変わらないので、返るのは f が初めて false になる添字か n。O(log N)

```cpp
// 1 以上 10^18 以下の値の多重集合 (ABC241 D)
DynamicSegmentTree seg((ll)1e18 + 1, plus<int>(), 0);
seg.apply(x, 1);   // x を 1 個追加
// x 以下で大きい方から k 番目の値 (c 個のうち小さい方から c - k + 1 番目)
int c = seg.prod(0, x + 1);
ll a = c < k ? -1 : seg.max_right(0, [&](int s) { return s <= c - k; });
// x 以上で小さい方から k 番目の値
int b = seg.prod(0, x);
ll y = seg.all_prod() - b < k ? -1 : seg.max_right(0, [&](int s) { return s < b + k; });
```

## 注意

- 0-indexed。負の座標は、最小値を引いてずらす。
- 初期値はすべて e。別の初期値から始めたいときは、その値との差などに読みかえる。
- 区間への作用 (遅延伝播) と `min_left` は未対応。左向きの二分探索は、添字を反転 (k -> n - 1 - k) し、op の引数も入れかえた木をもう 1 本持てばできる。
- `set(k, e)` としてもノードは消えない。
- メモリはノード 1 個につき `16 + 2 * sizeof(S)` バイト。S = ll、または int 2 つなら 32 バイトで、添字 5 × 10^5 種類で 16 MB。vector が伸びるときに一時的に 1.5 倍ほど使うので、気になるなら `seg.d.reserve(種類数 + 1)` で確保しておく。
- 手元 (-O2) で N = 10^18、Q = 5 × 10^5 のとき:
  - 一次関数の合成 (mod 998244353) で `set` と `prod` を交互に合計 Q 回: 0.23〜0.37 秒 (添字がランダム、0 から順、N - 1 から逆順、中央にかたまっている場合)
  - `set` Q 回で 0.24〜0.50 秒、続けて `prod` Q 回で 0.43〜0.75 秒
  - 個数の和で `apply` Q 回が 0.13〜0.23 秒、続けて `max_right` Q 回が 0.35〜0.61 秒
- 座標を先に全部読めるなら、座標圧縮してふつうのセグメント木を使えば足りる。

## テスト

[`test/dynamic-segment-tree/`](../../test/dynamic-segment-tree/) にジェネレータ・解答・愚直解がある。愚直解は触った添字の値を map で持ち、区間は左から順に結合する。`max_right` は、N が小さければ定義どおり r を 1 つずつ増やす。

モノイドは可換でない 2 種類 (一次関数の合成と重みの和の組、文字列の連結) で、`max_right` の条件は「重みの和が x 以下」「与えた文字列の接頭辞である」。N は 0、1、2 のべき乗の前後、10^18 を含み、添字は散らばったもの・端や中央にかたまったもの・昇順・降順を混ぜる。ノード数が「触った添字の種類数 + 1」であることと、木の深さの上限も確かめる。
