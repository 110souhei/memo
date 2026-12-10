# 区間をまとめて持つ集合 (Interval Set)

コード: [`DataStructure/interval-set.hpp`](../../DataStructure/interval-set.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ABC228 D - Linear Probing](https://atcoder.jp/contests/abc228/tasks/abc228_d) (使った位置を足し、`mex` で次の空きを探す。周回は 2 回に分ける)
- [ ] [ABC256 D - Union of Interval](https://atcoder.jp/contests/abc256/tasks/abc256_d)
- [ ] [ABC330 E - Mex and Update](https://atcoder.jp/contests/abc330/tasks/abc330_e) (値ごとの個数を持ち、0 個になったら消す)

## 説明

整数の集合を、重ならない半開区間 [l, r) の集まりとして `map` で持つ。区間の追加・削除、ある値を含む区間、ある値以上で含まれない最小の値 (mex) を O(log N) (ならし) で扱う。

## 使い方

- `IntervalSet s`: 空の集合。
- `s.insert(l, r)`: [l, r) を足す。新しく増えた整数の個数を返す。隣り合う区間はつなげる。
- `s.erase(l, r)`: [l, r) を取り除く。減った個数を返す。
- `s.get(x)`: x を含む区間 `{l, r}` (`optional`、なければ `nullopt`)。
- `s.contains(x)`: x が入っているか。
- `s.mex(x = 0)`: x 以上で入っていない最小の整数。
- `s.total`: 入っている整数の個数。`s.mp`: 区間の `map` (l -> r)。
- どれもならし O(log N) (N は区間の個数)。

## 注意

- 隣り合う区間 ([1, 3) と [3, 5) など) は 1 つにまとめるので、`mp.size()` は「連続した塊の数」になる。
- 座標は long long。

## テスト

[`test/interval-set/`](../../test/interval-set/) にジェネレータ・解答・愚直解がある。愚直解は bool 配列。空区間の操作を含む。
