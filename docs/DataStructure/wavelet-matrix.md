# Wavelet Matrix

コード: [`DataStructure/wavelet-matrix.hpp`](../../DataStructure/wavelet-matrix.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker: Range Kth Smallest](https://judge.yosupo.jp/problem/range_kth_smallest)
- [ ] [Library Checker: Static Range Frequency](https://judge.yosupo.jp/problem/static_range_frequency) (`range_freq(l, r, x, x + 1)`)

## 説明

更新のない列で、区間の k 番目に小さい値、値が範囲内にある個数、ある値の直前・直後の値を O(log σ) で求める (σ は値の種類数)。値は中で座標圧縮するので、負の数や大きな数でもよい。

## 使い方

- `WaveletMatrix<T> wm(a)`: `vector<T>` から作る。O(N log σ)
- `wm.kth_smallest(l, r, k)` / `wm.kth_largest(l, r, k)`: [l, r) で k 番目 (0-indexed) に小さい / 大きい値。0 <= k < r - l。
- `wm.range_freq(l, r, lo, hi)`: [l, r) で lo <= 値 < hi の個数。
- `wm.count_less(l, r, x)`: [l, r) で x 未満の個数。
- `wm.prev_value(l, r, x)`: [l, r) で x 未満の最大値 (`optional<T>`、なければ `nullopt`)。
- `wm.next_value(l, r, x)`: [l, r) で x 以上の最小値 (`optional<T>`)。
- どれも O(log σ)。区間は半開区間 [l, r)。

## 注意

- 区間の和 (k 番目までの和など) は持っていない。
- `Merge Sort Tree` より速くメモリも少ない (N log σ ビット程度)。

## テスト

[`test/wavelet-matrix/`](../../test/wavelet-matrix/) にジェネレータ・解答・愚直解がある。愚直解は区間を取り出してソートする。全要素が同じ値のケース、値の種類が少ないケース、10^12 規模の負の値を含む。
