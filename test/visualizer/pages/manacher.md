title: 最長の回文 (Manacher 法)
lead: 各位置を中心とする回文の長さを、すでに見つけた大きな回文の左右対称を使って、線形時間で全部求める。
source: String/manacher.hpp
complexity: O(N)

## 定義
前から読んでも後ろから読んでも同じ文字列を回文という。文字列の各位置を中心とする、いちばん長い回文の長さを求める。

長さが偶数の回文は中心が文字と文字の間にあるので、すき間に # を入れた文字列 t を作り、全部を奇数の長さとして扱う。rad[i] を、t の位置 i を中心に左右へ何文字伸ばせるかとする。これは元の文字列での回文の長さに等しい。

見つけた回文のうち、右端 R がいちばん右のものの中心を C とする。i が R より左にあれば、C をはさんで反対側の位置 2C - i のまわりと同じ並びなので、rad[2C - i] の値を使い回せる。R を超える部分だけを実際に比べるので、全部で O(N) になる。

## 疑似コード
make|t ← s の文字の間と両端に # を入れた文字列
init|C ← 0, R ← 0
loop|i = 0, 1, 2, ... の順に:
mirror|    i < R なら: rad[i] ← min(rad[2C - i], R - i), なければ 0
extend|    左右の文字が同じ間: rad[i] ← rad[i] + 1
upd|    i + rad[i] > R なら: C ← i, R ← i + rad[i]
end|rad が最大の i が、最長の回文の中心

## 用語
rad[i]: t の位置 i から、左右に何文字ずつ伸ばしても回文かの最大値。
C, R: いままでに見つけた回文のうち、右端がいちばん右のものの中心と右端。

## 凡例
cell cur: いまの中心 i
cell range: 中心 C、右端 R の回文
cell active: i を中心とする回文
cell done: 最長の回文

## 問題
- [Library Checker - Enumerate Palindromes](https://judge.yosupo.jp/problem/enumerate_palindromes) そのまま
- [ABC398 F - ABCBA](https://atcoder.jp/contests/abc398/tasks/abc398_f) 末尾で終わる最長の回文を求める

## 実装
Input: one word, Viz.parseWords(text, { min: 1, max: 1, maxLen: 12 })[0]. parse returns the string. inputHelp: 文字列を 1 つ書く (英数字、12 文字まで)。
Presets: 基本の例 (abacabad); 偶数の長さ (abbaabba); 全部同じ文字 (aaaaa); 回文がない (abcdef).
Random: Viz.randomWord(9, 'ab').
t has length 2n + 1: t[0] = '#', t[2k+1] = s[k]. rad[i] = largest k with t[i-k..i+k] a palindrome inside t.
Views: main table 't と rad' (head = indices, rows 't', 'rad'): row t: cells C-rad[C]..R 'range' (from the first time R > 0), cells i-rad[i]..i+rad[i] 'active' in the steps of i, plus 'cur' at i; in the last step only the cells of the longest palindrome 'done'; row rad: null if unknown; the mirror cell 2C - i is 'range' in the mirror step; plus 'cur' at i; list 'C, R' with the two items; list 's' with the letters of s (in the last step the letters of the longest palindrome are done).
Steps: first at [make, init] `文字の間に # を入れる。C = R = 0。`; per i: at [loop, mirror] `i = I は R = r より左。反対側の rad[M] = a と R - I = b の小さい方 c から始める。` or at [loop] `i = I は R = r 以上なので、0 から始める。`; at [extend] after the comparisons `左右に m 文字伸びて rad[I] = x。` or, if it did not grow, `これ以上伸びない。rad[I] = x。`; if R changes at [upd] `右端が r から q に進むので、C = I, R = q にする。`; last at [end] `rad の最大は x。最長の回文は「...」。` (the leftmost one).
Result: the leftmost longest palindromic substring.

## 愚直解
input: a string s. Result: the longest substring that is a palindrome, the leftmost one if there are several, by checking all substrings.
