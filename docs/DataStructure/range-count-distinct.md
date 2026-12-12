# 区間の種類数 (Range Count Distinct)

コード: [`DataStructure/range-count-distinct.hpp`](../../DataStructure/range-count-distinct.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Static Range Count Distinct](https://judge.yosupo.jp/problem/static_range_count_distinct) (`range_count_distinct(a, qs)` をそのまま出力。N = 0 や Q = 0 もある)
- [ ] [ABC174 F - Range Set Query](https://atcoder.jp/contests/abc174/tasks/abc174_f) (入力の l, r は 1-indexed の閉区間なので `(l - 1, r)` にして渡す)

## 説明

変化しない配列に対して、区間 [l, r) に現れる値の種類数を求める。値に重みを付けて、区間に現れる値の重みの和 (同じ値は 1 回だけ数える) も求められる。

p[i] を「a[i] と同じ値が i より前に最後に現れた位置 + 1 (なければ 0)」とすると、i が [l, r) でその値の最初の出現であることと、l ≤ i < r かつ p[i] ≤ l であることは同じ。なので種類数は「[l, r) で p[i] ≤ l の個数」になる。

- オフライン版: クエリを右端で並べ、BIT の位置 p[i] に w[i] を足しながら進める。i < r で p[i] ≤ l の和から、i < l の分 (p[i] ≤ i < l なので全部入る) の w[0] + ... + w[l - 1] を引く。O((N + Q) log N)
- オンライン版: p をウェーブレット行列に載せ、[l, r) で p[i] > l の個数 (重みの和) を r - l (重みの区間和) から引く。前計算 O(N log N)、クエリ O(log N)。強制オンラインの問題や、クエリが前の答えに依存するときに使う

部分木の種類数はオイラーツアーで列にすれば同じように数えられる。

## 使い方

- `range_count_distinct(a, qs)`: `vector<T> a`、`vector<P> qs` (`qs[j] = {l, r}`、0 ≤ l ≤ r ≤ N の半開区間) を受け取り、各区間の種類数を `vector<int>` で返す。O((N + Q) log N)
- `range_distinct_sum(a, w, qs)`: 各区間に現れる値の重みの和を `vector<S>` で返す。`w` は位置ごとの重み (`w.size() == N`)。O((N + Q) log N)
- `RangeCountDistinct<T> rc(a)`: オンライン版を作る。O(N log N)、メモリは N log N ビット程度
  - `rc.count(l, r)`: [l, r) の種類数。O(log N)
- `RangeCountDistinct rc(a, w)`: 重み `vector<S> w` 付きで作る (`RangeCountDistinct<T, S>`)。メモリ (log N + 1)(N + 1) 個の S (N = 5 × 10^5、S = ll で約 80 MB)
  - `rc.sum(l, r)`: [l, r) に現れる値の重みの和。O(log N)。重みなしで作ったときは使えない
  - `rc.count(l, r)` も使える
- T は `<` で比べられる型。S は `+`、`-`、`+=`、`-=` が使え、`S()` が 0 の型 (`ll`、modint など)。

## 注意

- 値は中で座標圧縮する (ソートして同じ値の隣を見る) ので、負や 10^18 程度でもよい。
- 空の区間 (l ≥ r) は 0 (`S()`) を返す。N = 0 でも作れる。
- 重みは値ごとに決めておくのが普通。同じ値で重みが違うときは、区間でその値が最初に現れた位置の重みを使う。
- `range_count_distinct` は中で `vector<int>` の重み 1 を使う。重みの和が int に収まらないときは `w` を `vector<ll>` にする。
- 配列の更新はできない。更新があるなら時間軸付きの Mo や、値ごとの出現位置の `set` と 2 次元の数え上げを使う。
- 手元で N = Q = 5 × 10^5 (クエリはランダムな区間、入出力を除く) のとき、オフライン版は種類数・重み和とも 0.03 〜 0.07 秒、オンライン版は種類数が 0.02 〜 0.14 秒、重み和が 0.07 〜 0.26 秒 (値が 1000 種類や全部同じのときが遅い)。

## テスト

[`test/range-count-distinct/`](../../test/range-count-distinct/) にジェネレータ・解答・愚直解がある。愚直解は区間ごとに `set` に入れて数え、初めて入った位置の重みを足す。解答はオフライン版の種類数・重み和、重みなしで作ったオンライン版の種類数、重み付きで作ったオンライン版の種類数・重み和を出して比べる。N = 0、N = 1、64 の倍数や 2 冪の前後の N、空の区間、全体の区間、全部同じ、全部異なる、少ない種類、周期的な列、負や 10^18 程度の値、値ごとの重みと位置ごとにばらばらの重み (負を含む) を含む。
