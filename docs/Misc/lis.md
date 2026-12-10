# 最長増加部分列 (LIS)

コード: [`Misc/lis.hpp`](../../Misc/lis.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker: Longest Increasing Subsequence](https://judge.yosupo.jp/problem/longest_increasing_subsequence) (`lis` で添字を復元)
- [ ] [ABC354 F - Useless for LIS](https://atcoder.jp/contests/abc354/tasks/abc354_f) (前から `lis_ending`、符号を反転して逆順にしたものでも `lis_ending`)

## 説明

列の最長増加部分列を O(N log N) で求める。各位置で終わる LIS の長さも分かる。狭義 (<) と広義 (<=) を選べる。

## 使い方

- `lis_ending(a, strict = true)`: 各 i について、a[i] で終わる増加部分列の最大の長さ。O(N log N)
- `lis(a, strict = true)`: 最長増加部分列の 1 つを、添字の昇順の列で返す。O(N log N)
- strict = true なら狭義単調増加 (a[i] < a[j])、false なら広義 (a[i] <= a[j])。

## 注意

- 減少列は値の符号を反転するか、比較の向きを変えた列で求める。
- 「i から始まる LIS の長さ」は、列を逆順にして符号を反転した列の `lis_ending` を逆順にしたもの。

## テスト

[`test/lis/`](../../test/lis/) にジェネレータ・解答・愚直解がある。愚直解は O(N^2) の DP と部分列の全探索。復元した添字列が条件を満たすかは解答側で確かめる。
