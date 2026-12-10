# 転倒数

コード: [`Misc/inversion-count.hpp`](../../Misc/inversion-count.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ABC190 F - Shift and Inversions](https://atcoder.jp/contests/abc190/tasks/abc190_f) (最初の 1 回だけ使い、あとは差分で更新)
- [ ] [ABC264 D - "redocta".swap(i,i+1)](https://atcoder.jp/contests/abc264/tasks/abc264_d) (文字を目標の位置に置き換えた列の転倒数)

## 説明

列の転倒数 (i < j かつ a[i] > a[j] となる組の個数) を、座標圧縮と BIT で O(N log N) で求める。

## 使い方

- `inversion_count(a)`: `vector<T>` の転倒数 (long long)。等しい値どうしは数えない。O(N log N)

## 注意

- 隣り合う要素の交換で列を昇順にする最小回数は転倒数に等しい。
- 値は比較できれば何でもよい (中で座標圧縮する)。

## テスト

[`test/inversion-count/`](../../test/inversion-count/) にジェネレータ・解答・愚直解がある。愚直解は全部の組を数える。値の重複が多いケースを含む。
