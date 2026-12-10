# Slope Trick

コード: [`DataStructure/slope-trick.hpp`](../../DataStructure/slope-trick.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ABC217 H - Snuketoon](https://atcoder.jp/contests/abc217/tasks/abc217_h) (`shift(-d, d)` と `add_x_minus_a` / `add_a_minus_x`)
- [ ] [ARC123 D - Inc, Dec - Decomposition](https://atcoder.jp/contests/arc123/tasks/arc123_d)

## 説明

下に凸な区分線形関数 f(x) (傾きは整数) を、折れ点を 2 つのヒープで持って管理する。DP の値を関数として持ち、「|x - a| を足す」「累積 min を取る」「平行移動する」などの更新を O(log N) で行う。

## 使い方

- `SlopeTrick<T> st`: f(x) = 0 から始める。
- `st.add_all(a)`: f(x) += a。O(1)
- `st.add_x_minus_a(a)`: f(x) += max(0, x - a)。O(log N)
- `st.add_a_minus_x(a)`: f(x) += max(0, a - x)。O(log N)
- `st.add_abs(a)`: f(x) += |x - a|。O(log N)
- `st.clear_right()`: f(x) ← min_{y <= x} f(y) (右側を平らにする)。O(N)
- `st.clear_left()`: f(x) ← min_{y >= x} f(y)。O(N)
- `st.shift(a, b)`: f(x) ← min_{x-b <= y <= x-a} f(y) (a <= b、スライド最小)。O(1)
- `st.shift(a)`: f(x) ← f(x - a) (右に a 平行移動)。O(1)
- `st.get_min()`: f の最小値。O(1)
- `st.argmin()`: f が最小になる x の範囲 `{l, r}` (端がなければ ∓INF)。O(1)
- `st.get(x)`: f(x) の値。ヒープをコピーするので O(N log N)。

## 注意

- 折れ点の座標と最小値が T に収まること。INF は T の最大値の 1/3。
- `clear_right` / `clear_left` はヒープを空にするだけなので、ならせば速い。

## テスト

[`test/slope-trick/`](../../test/slope-trick/) にジェネレータ・解答・愚直解がある。愚直解は f を整数点 [-1000, 1000] の値の配列で持ち、各操作を定義どおりに行う。
