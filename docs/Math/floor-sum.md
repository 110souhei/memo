# Floor Sum

コード: [`Math/floor-sum.hpp`](../../Math/floor-sum.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ACL Practice C - Floor Sum](https://atcoder.jp/contests/practice2/tasks/practice2_c)
- [ ] [Library Checker: Sum of Floor of Linear](https://judge.yosupo.jp/problem/sum_of_floor_of_linear)

## 説明

`sum_{i=0}^{n-1} floor((a * i + b) / m)` を O(log m) で求める。負の数の切り捨て・切り上げ割り算も入っている。

## 使い方

- `floor_sum(n, m, a, b)`: 上の和。0 <= n < 2^32、1 <= m < 2^32、a, b は負でもよい。O(log m)
- `floor_div(a, b)`: floor(a / b)。b != 0。負でも正しく切り捨てる (C++ の `/` は 0 方向に丸める)。
- `ceil_div(a, b)`: ceil(a / b)。b != 0。

## 注意

- 答えが long long に収まること。途中は unsigned long long で計算する (ACL と同じ方針)。
- `floor_div` / `ceil_div` は a = LLONG_MIN や b = LLONG_MIN だとオーバーフローする。

## テスト

[`test/floor-sum/`](../../test/floor-sum/) にジェネレータ・解答・愚直解がある。愚直解は 1 項ずつ足す。a, b が負の場合と、`floor_div` / `ceil_div` の負の除数を含む。
