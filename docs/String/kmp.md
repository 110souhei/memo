# KMP 法 (prefix function)

コード: [`String/kmp.hpp`](../../String/kmp.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ABC150 F - Xor Shift](https://atcoder.jp/contests/abc150/tasks/abc150_f) (隣どうしの xor の列で `find_all`)
- [ ] [ABC257 G - Prefix Concatenation](https://atcoder.jp/contests/abc257/tasks/abc257_g) (`S + 区切り + T` の prefix function)

## 説明

各位置 i について「s[0..i] の真の接頭辞のうち、接尾辞にもなっている最長のものの長さ」(prefix function / 失敗関数) を O(N) で求める。それを使って、文字列の中のパターンの出現位置を O(N + M) で列挙する。

## 使い方

- `prefix_function(s)`: `string` や `vector<int>` の prefix function (長さ N)。O(N)
- `find_all(text, pattern)`: text の中で pattern が現れる開始位置の列 (昇順、重なりも数える)。pattern は空でないこと。O(N + M)

## 注意

- s の最小周期は `N - pi[N-1]`。これが N を割り切れば、s はその長さの文字列の繰り返し。
- 要素は `==` で比べる。

## テスト

[`test/kmp/`](../../test/kmp/) にジェネレータ・解答・愚直解がある。愚直解は定義どおりに全部比べる。空文字列を含む。
