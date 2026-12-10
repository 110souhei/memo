# 回文判定 (Manacher 法)

コード: [`String/manacher.hpp`](../../String/manacher.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Enumerate Palindromes](https://judge.yosupo.jp/problem/enumerate_palindromes) (ページが JavaScript 描画のため、実在は GitHub の library-checker-problems で確認)
- [ ] [ABC398 F - ABCBA](https://atcoder.jp/contests/abc398/tasks/abc398_f)

## 説明

文字列 (または数列) の各位置を中心とする最長の回文を O(N) でまとめて求める。これを使って、部分文字列 [l, r) が回文かを O(1) で判定できる。

奇数長 (文字が中心) と偶数長 (文字の間が中心) の両方を扱うため、内部では文字の間に区切りを入れた長さ 2N-1 の列で考えている。

## 使い方

- `Manacher m(s)`: `string` や `vector<int>` など、`size()` と `[]` と `==` が使える列 s から作る。O(N)
- `m.is_palindrome(l, r)`: s[l, r) が回文か。空文字列 (l == r) は回文とする。O(1)
- `m.odd(i)`: s[i] を中心とする最長の奇数長の回文の長さ。O(1)
- `m.even(i)`: s[i-1] と s[i] の間を中心とする最長の偶数長の回文の長さ (1 <= i < N)。なければ 0。O(1)
- `m.longest()`: 最長の回文部分文字列 [l, r) を返す。同じ長さが複数あれば中心がいちばん左のもの。O(N)
- `m.rad[c]`: 区切り入りの列で位置 c を中心とする回文の半径 (上級者向け)。

## 注意

- 0-indexed。区間は半開区間 [l, r)。

## テスト

[`test/manacher/`](../../test/manacher/) にジェネレータ・解答・愚直解がある。
