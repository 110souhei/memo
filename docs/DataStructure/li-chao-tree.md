# Li Chao Tree

コード: [`DataStructure/li-chao-tree.hpp`](../../DataStructure/li-chao-tree.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [EDPC Z - Frog 3](https://atcoder.jp/contests/dp/tasks/dp_z) (Convex Hull Trick)
- [ ] [Library Checker: Line Add Get Min](https://judge.yosupo.jp/problem/line_add_get_min) (クエリを先読みして座標を集める)
- [ ] [Library Checker: Segment Add Get Min](https://judge.yosupo.jp/problem/segment_add_get_min)

## 説明

直線 (または線分) を追加しながら、ある x での最小値を求める (Convex Hull Trick)。直線の傾きの順番に制約はない。問い合わせる x はあらかじめ全部渡しておく。

## 使い方

- `LiChaoTree<T> lc(xs)`: 問い合わせる x の候補 `vector<T>` (重複・未ソートでよい) で作る。
- `lc.add_line(a, b)`: 直線 y = ax + b を足す。O(log N)
- `lc.add_segment(a, b, l, r)`: y = ax + b を l <= x < r の範囲だけに足す。O(log^2 N)
- `lc.query(x)`: x での最小値。x は xs のどれか。直線がなければ `numeric_limits<T>::max()`。O(log N)

## 注意

- 最大値が欲しいときは a, b の符号を反転して足し、答えの符号を反転する。
- a * x + b が T に収まること。
- N は xs の異なる値の個数。

## テスト

[`test/li-chao-tree/`](../../test/li-chao-tree/) にジェネレータ・解答・愚直解がある。愚直解は直線を全部覚えて毎回全部調べる。線分の範囲が xs の外にはみ出すケースを含む。
