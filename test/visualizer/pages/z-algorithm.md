title: Z アルゴリズム
lead: 文字列の各位置から始まる部分が、先頭と何文字一致するかを、一致のわかった区間を使い回して線形時間で求める。
source: String/z-algorithm.hpp
complexity: O(N)

## 定義
長さ N の文字列 s の各位置 i について、s 自身と、s の i 文字目から後ろの部分との、最長共通接頭辞 (先頭から続けて一致する部分) の長さを z[i] とする。Z アルゴリズムは、全部の z[i] を O(N) で求める。

先頭と一致することがわかっている区間のうち、右端がいちばん右のものを [l, r) とする。i がその中にあれば、s[i..r) は s[i-l..r-l) と同じ文字列なので、z[i - l] の値がそのまま使える。区間の右端を超える部分だけを実際に比べる。比べて一致するたびに r が右へ進むので、比較は全部で O(N) 回になる。

文字列検索では、「探す文字列 + 区切り + 本文」の z を求め、値が探す文字列の長さになる位置を見つける。

## 疑似コード
init|z[0] ← N, l ← r ← 0
loop|i = 1, 2, ..., N-1 の順に:
reuse|    i < r なら: z[i] ← min(z[i-l], r - i)
none|    i ≧ r なら: z[i] ← 0
extend|    s[z[i]] = s[i + z[i]] の間: z[i] ← z[i] + 1
upd|    i + z[i] > r なら: l ← i, r ← i + z[i]

## 用語
接頭辞: 文字列の先頭からの一部分。
[l, r): 先頭の r - l 文字と一致することがわかっている区間。

## 凡例
cell range: 区間 [l, r)
cell cur: いま求めている位置 i
cell active: 使い回した z[i-l] と、一致した部分
cell done: 決まった z

## 問題
- [Library Checker - Z Algorithm](https://judge.yosupo.jp/problem/zalgorithm) そのまま
- [ABC141 E - Who Says a Pun?](https://atcoder.jp/contests/abc141/tasks/abc141_e) 全部の開始位置で z を求める
- [ABC284 F - ABCBAC](https://atcoder.jp/contests/abc284/tasks/abc284_f) 2 つの文字列を区切ってつなぐ

## 実装
Input: one word, Viz.parseWords(text, { min: 1, max: 1, maxLen: 20 })[0]. parse returns the string. inputHelp: 文字列を 1 つ書く (英数字、20 文字まで)。
Presets: 基本の例 (abacabaabac); 全部同じ文字 (aaaaaa); くり返し (abcabcabcab); 一致しない (abcdef).
Random: Viz.randomWord(12, 'ab').
Views: main table 's と z' (head = indices, rows 's', 'z', '区間'): row s: cells of [l, r) 'range', cells i..i+z[i]-1 and 0..z[i]-1 'active' in the steps for i, plus 'cur' at i; row z: null if unknown, 'done' if decided, 'active' for z[i-l] in the reuse step, plus 'cur' at i; row 区間: 'l' at position l and 'r' at r - 1 (if both are the same cell 'l r'), null elsewhere and when the window is empty; list '[l, r)' with the two items l and r.
Steps: first at [init] `z[0] は全体の長さ N。区間 [l, r) は空。`; per i: at [loop, reuse] `i = I は区間 [l, r) の中。z[I-l] = a と r - I = b の小さい方 c から始める。` or at [loop, none] `i = I は区間の外。0 から始める。`; at [extend] (after the comparison is finished) `k 文字目から比べて、m 文字一致した。z[I] = x。` or, if nothing more matched, `続きは一致しない (『a』と『b』)。z[I] = x。` or, if it reached the end, `文字列の終わりまで一致した。z[I] = x。`; if the window moves at [upd] `I + x = R は r より右なので、区間を [I, R) に変える。`; last at [] `全部の z が求まった。`
Result: the array z (z[0] = N).

## 愚直解
input: a string s. Result: the array z with z[0] = s.length and z[i] = the number of characters of s from position i that match the prefix, by direct comparison.
