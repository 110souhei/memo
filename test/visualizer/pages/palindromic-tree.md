title: 回文木 (Eertree)
lead: 文字列に現れる異なる回文を、長さ -1 と 0 の 2 つの根から伸ばす木で、1 文字ずつ足しながら全部見つける。
source: String/palindromic-tree.hpp
complexity: O(N · 文字の種類)

## 定義
文字列の中に現れる異なる回文は、多くても N 個しかない。新しい文字を足したとき、新しく現れる回文は「いまの文字列の最長の回文の接尾辞」のどれかの前後に同じ文字をつけたもので、最大 1 個である。回文木 (Eertree) は、回文を頂点にし、「前後に文字 c をつける」を辺にした木である。長さ -1 の根 (前後に c をつけると c 1 文字になる) と長さ 0 の根 (cc になる) の 2 つの根を持つ。

各頂点の link は、その回文の真の接尾辞のうち最長の回文を指す。文字 s[i] を足すときは、最後に見つけた回文 last から link をたどり、回文の直前の文字が s[i] と同じものを探す。その頂点に s[i] の子があれば新しい回文はない。なければ子を作り、同じやり方で link も求める。

## 疑似コード
init|根 -1 (長さ -1) と根 0 (長さ 0)。last ← 根 0
find|文字 s[i] を足す: v ← last。s[i - len(v) - 1] = s[i] になるまで v ← link(v)
exist|    v に s[i] の子があれば: last ← その子 (新しい回文はない)
new|    なければ: 長さ len(v) + 2 の頂点を v の子として作る
link|    その link は、v の link から同じようにたどって見つかる回文 (長さ 1 なら根 0)
last|    last ← その頂点

## 用語
link: 回文の真の接尾辞のうち、最長の回文の頂点。根 0 と根 -1 の link は根 -1。

## 凡例
node cur: いま見ている頂点
node active: いま作った頂点
cell cur: いま足した文字
cell range: 見つけた回文の範囲
edge alt: last から link への矢印

## 問題
- [Library Checker - Eertree](https://judge.yosupo.jp/problem/eertree) 親と link と、各位置の最長の回文の接尾辞

## 実装
Input: Viz.parseWords(text, { min: 1, max: 1, maxLen: 10 }); Viz.fail('英小文字で書いてください') unless /^[a-z]+$/. parse returns the string. inputHelp: 英小文字の文字列を 1 つ (10 文字まで)。
Presets: 基本の例 (abacaba); 同じ文字 (aaaa); 偶数の回文 (abbaab); もうある回文 (abcabc).
Random: Viz.randomWord(Viz.rand(5, 8), 'abc') (2 文字だけの短い文字列では、もうある回文がほとんど現れない).
Nodes: node 0 = root -1 (len -1, link 0), node 1 = root 0 (len 0, link 0); each node stores len, link, the palindrome string, children map. A node made from v with character c has the string c + str(v) + c (for v = root -1: just c).
Views: tree '回文木 (下の数字は長さ)' (a forest with the two roots (parent -1); label = the palindrome string, '-1' for node 0 and '空' for node 1; sub = len; edgeLabel = the character; 'cur' for v of this step, 'active' for the node made in this step; links: one link from the node of last to its link node with state 'alt'); table 's' (head = positions; the cell i of this step 'cur', the cells of the palindrome found in this step 'range'); list '回文' (the palindromes found so far, in order).
Steps: first at [init] `根 -1 と根 0 から始める。`; per character, per failed check at [find] `s[${i}] = ${c}。「${str(v)}」の前の文字 s[${j}] は ${s[j]} で違うので、link をたどる。` (if j < 0: `「${str(v)}」の前に文字がないので、link をたどる。`); then at [find, exist, last] `「${str(v)}」の前後に ${c} をつけた「${p}」はもうある。` or at [find, new, link, last] `「${str(v)}」の前後に ${c} をつけた「${p}」は新しい回文。link は「${str(link) or '空'}」。` (for v = root -1 write `${c} 1 文字の「${c}」は新しい回文。link は「空」。`); last at [] `異なる回文は ${k} 個。`
Result: the number of distinct non-empty palindromic substrings.

## 愚直解
input: the string. Put every palindromic substring into a Set. Result: its size.
