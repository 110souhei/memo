# 区間加算・区間和 BIT

コード: [`DataStructure/range-add-bit.hpp`](../../DataStructure/range-add-bit.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ABC253 F - Operations on a Matrix](https://atcoder.jp/contests/abc253/tasks/abc253_f) (列への区間加算と 1 点の値。クエリを先読みして引き算)
- [ ] [Library Checker - Point Add Range Sum](https://judge.yosupo.jp/problem/point_add_range_sum) (1 点加算だけでも使える)

## 説明

BIT を 2 本持ち、「前から r 個の和 = prefix(b0, r) + prefix(b1, r) × r」となるように保つ。区間 [l, r) への一様な加算と区間和を、どちらも O(log N) で行える。遅延セグメント木より軽い。

## 使い方

添字は 0 始まり、区間は半開区間。

- `RangeAddBIT<T> bit(n)`: 長さ n、全部 0
- `RangeAddBIT<T> bit(v)`: 配列 v で作る。O(N)
- `bit.add(l, r, x)`: [l, r) に x を足す。O(log N)
- `bit.add(i, x)`: i に x を足す
- `bit.sum(r)`: [0, r) の和。`bit.sum(l, r)`: [l, r) の和。O(log N)
- `bit.get(i)`: i の値

## 注意

- 内部で x × r を計算するので、値の大きさ × N が `T` に収まること (`long long` で値が 10^9、N が 10^6 程度まで)。
- `T` は `+ - *`、`+=`、`T(int)` が使えること (modint でもよい)。

## テスト

[`test/range-add-bit/`](../../test/range-add-bit/) にジェネレータ・解答・愚直解がある。愚直解は配列をそのまま更新する。初期値つきで作ったものと 1 点ずつ足したものの区間和が一致するかも確かめる。空の区間を含む。
