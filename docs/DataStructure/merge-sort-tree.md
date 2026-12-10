# Merge Sort Tree

コード: [`DataStructure/merge-sort-tree.hpp`](../../DataStructure/merge-sort-tree.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Static Range Frequency](https://judge.yosupo.jp/problem/static_range_frequency) (ページが JavaScript 描画のため、実在は GitHub の library-checker-problems で確認)
- [ ] [Library Checker - Range Kth Smallest](https://judge.yosupo.jp/problem/range_kth_smallest) (同上。`kth` は O(log^3 N) なので時間が厳しいかもしれない)
- [ ] [ABC339 G - Smaller Sum](https://atcoder.jp/contests/abc339/tasks/abc339_g) (`sum_less`)

## 説明

セグメント木の各ノードに、受け持つ区間の値を昇順に並べた配列を持たせたもの。値を変更しない配列に対して、「区間の中で x 未満の値はいくつあるか」などに答えられる。

各ノードには先頭からの和も持たせているので、「区間の中で x 未満の値の和」も求められる。

## 使い方

- `MergeSortTree<T> mst(a)`: `vector<T> a` から作る。O(N log N)
- `mst.count_less(l, r, x)`: [l, r) の中で x 未満の個数。O(log^2 N)
- `mst.count_less_equal(l, r, x)`: [l, r) の中で x 以下の個数。O(log^2 N)
- `mst.count_range(l, r, lo, hi)`: [l, r) の中で lo 以上 hi 未満の個数。O(log^2 N)
  - ちょうど x に等しい個数は `count_range(l, r, x, x + 1)` か `count_less_equal(l, r, x) - count_less(l, r, x)`。
- `mst.sum_less(l, r, x)`: [l, r) の中で x 未満の値の和。O(log^2 N)
- `mst.kth(l, r, k)`: [l, r) を昇順に並べたときの k 番目 (0-indexed) の値。0 <= k < r - l。O(log^3 N)

## 注意

- 0-indexed。区間は半開区間 [l, r)。
- メモリは O(N log N) (値の配列と和の配列の 2 つ分)。N = 2*10^5 で数十 MB になる。
- 値の変更はできない。
- `T` は `<` で比べられて、`+` で足せる型。和が型に収まるかは使う側で確かめる。

## テスト

[`test/merge-sort-tree/`](../../test/merge-sort-tree/) にジェネレータ・解答・愚直解がある。
