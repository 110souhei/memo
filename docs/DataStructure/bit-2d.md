# 2 次元 BIT (座標圧縮、オフライン)

コード: [`DataStructure/bit-2d.hpp`](../../DataStructure/bit-2d.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Point Add Rectangle Sum](https://judge.yosupo.jp/problem/point_add_rectangle_sum) (クエリを先読みして全点を `add_point`)
- [ ] [Library Checker - Rectangle Sum](https://judge.yosupo.jp/problem/rectangle_sum) (静的なので全点を足してから答える)

## 説明

x 方向の BIT の各ノードに、そこに入る点の y 座標だけを圧縮した BIT を持たせる。加算する点を先に全部登録しておけば、座標が 10^9 でも、点への加算と長方形の和を O(log^2 N) で行える。メモリは O(N log N)。

## 使い方

`C` は座標の型、`T` は値の型。

- `BIT2D<C, T> bit;`
- `bit.add_point(x, y)`: 後で加算する点を登録する (重複してよい)
- `bit.build()`: 登録が終わったら 1 回呼ぶ。O(N log^2 N)
- `bit.add(x, y, w)`: 点 (x, y) に w を足す。登録した点であること。O(log^2 N)
- `bit.sum(xl, xr, yl, yr)`: xl <= x < xr かつ yl <= y < yr の点の値の和。空なら 0。O(log^2 N)

## 注意

- 登録していない点に `add` すると壊れる (確かめていない)。
- 和しか扱えない (逆元が要る)。max などは別の方法で。
- 手元で 4 × 10^5 点、加算と長方形の和を 4 × 10^5 回ずつで約 2 秒。

## テスト

[`test/bit-2d/`](../../test/bit-2d/) にジェネレータ・解答・愚直解がある。愚直解は全点を見る。座標が狭い (-3 から 3) ケースと広い (±10^9) ケース、同じ点への複数回の加算、空や逆向きの長方形を含む。
