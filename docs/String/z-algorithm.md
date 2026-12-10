# Z algorithm

コード: [`String/z-algorithm.hpp`](../../String/z-algorithm.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker: Z Algorithm](https://judge.yosupo.jp/problem/zalgorithm)
- [ ] [ABC141 E - Who Says a Pun?](https://atcoder.jp/contests/abc141/tasks/abc141_e) (各開始位置で Z を取る、O(N^2))
- [ ] [ABC284 F - ABCBAC](https://atcoder.jp/contests/abc284/tasks/abc284_f) (T と rev(T) を連結して Z を取る)

## 説明

列 s の各位置 i について、s と s[i:] の最長共通接頭辞の長さ z[i] を O(N) で求める。

パターン p が文字列 t のどこに現れるかは、`p + 区切り + t` の Z を取って z[i] >= |p| となる位置を見ればよい。

## 使い方

- `z_algorithm(s)`: `string` や `vector<int>` などを受け取り、長さ N の `vector<int>` z を返す。z[0] = N。O(N)

## 注意

- 区切り文字を使うときは、s に現れない値を選ぶ。

## テスト

[`test/z-algorithm/`](../../test/z-algorithm/) にジェネレータ・解答・愚直解がある。空文字列を含む。`string` と `vector<int>` で同じ結果になるかも確かめる。
