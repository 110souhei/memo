# 2 次元累積和 / 2 次元いもす法

コード: [`DataStructure/cumulative-sum-2d.hpp`](../../DataStructure/cumulative-sum-2d.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ABC106 D - AtCoder Express 2](https://atcoder.jp/contests/abc106/tasks/abc106_d)
- [ ] [ABC331 D - Tile Pattern](https://atcoder.jp/contests/abc331/tasks/abc331_d)

## 説明

- `CumulativeSum2D<T>`: 2 次元配列の長方形の和を O(1) で求める。
- `Imos2D<T>`: 長方形への加算をたくさん受け取り、最後にまとめて反映した配列を作る (2 次元いもす法)。

どちらも座標は 0-indexed で、長方形は半開区間 [i1, i2) x [j1, j2) で表す (i が行、j が列)。i1 == i2 や j1 == j2 の空の長方形もよい。

## 使い方

`CumulativeSum2D<T>`:

- `CumulativeSum2D<T> cs(a)`: `vector<vector<T>> a` (h 行 w 列) から作る。O(HW)
- `CumulativeSum2D<T> cs(h, w)` → `cs.add(i, j, x)` を何回か → `cs.build()`: マスごとに値を足してから作る。`build` は 1 回だけ呼ぶ。
- `cs.sum(i1, j1, i2, j2)`: [i1, i2) x [j1, j2) の和。O(1)

`Imos2D<T>`:

- `Imos2D<T> im(h, w)`: h 行 w 列、全部 0 で作る。
- `im.add(i1, j1, i2, j2, x)`: [i1, i2) x [j1, j2) の全マスに x を足す。O(1)
- `im.build()`: それまでの `add` を反映した h x w の配列を返す。O(HW)。`im` 自体は変わらないので、続けて `add` してから呼び直してもよい。

## 注意

- `T` は足し算・引き算ができる型 (`ll`、`double`、modint など)。和が型に収まるかは使う側で確かめる。
- `CumulativeSum2D` は作った後に値を変更できない (変更が必要なら 2 次元 BIT などを使う)。

## テスト

[`test/cumulative-sum-2d/`](../../test/cumulative-sum-2d/) にジェネレータ・解答・愚直解がある。
