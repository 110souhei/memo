title: Trie (トライ木)
lead: 文字列の集まりを、先頭が同じ部分を共有する木にまとめる。先頭が一致する相手の数がすぐにわかる。
source: String/trie.hpp
complexity: 1 つの文字列につき O(長さ)

## 定義
いくつかの文字列を、根から 1 文字ずつ辺をたどる木で表したものを Trie という。先頭の部分 (接頭辞) が同じ文字列は、その部分の頂点を共有する。根からある頂点までの文字をつなげたものが、1 つの接頭辞に対応する。

各頂点に「そこを通った文字列の本数」を持たせると、その接頭辞を持つ文字列の本数になる。ここでは、文字列を順に加えながら、前に加えた文字列それぞれとの「先頭から一致する長さ」の合計を求める。新しい文字列がたどる各頂点の本数を足すと、ちょうどその合計になる。

## 疑似コード
init|根だけの木から始める, 答え ← 0
word|各文字列 s について: v ← 根
char|    s の各文字 c について:
go|        v から c の子があれば: そこへ進む
new|        なければ: 新しい頂点を作って進む
count|        答え ← 答え + count[v], count[v] ← count[v] + 1
mark|    最後の頂点に「文字列の終わり」の印をつける
end|答えが、全部の組の一致する長さの合計

## 用語
接頭辞: 文字列の先頭からの一部分。
count[v]: 頂点 v を通った文字列の本数。

## 凡例
node cur: いまいる頂点
node active: いまの文字列で通った頂点
node done: 文字列の終わり
edge now: いま通った辺

## 問題
- [ABC353 E - Yet Another Sigma Problem](https://atcoder.jp/contests/abc353/tasks/abc353_e) このページと同じ値を求める
- [ABC287 E - Karuta](https://atcoder.jp/contests/abc287/tasks/abc287_e) ほかの文字列と一致する長さの最大値
- [ABC377 G - Edit to Match](https://atcoder.jp/contests/abc377/tasks/abc377_g) 頂点に最小の手間を持たせる

## 実装
Input: Viz.parseWords(text, { min: 1, max: 7, maxLen: 6 }). parse returns the array of words. inputHelp: 文字列を 1 行に 1 つずつ書く (英数字 6 文字まで、7 個まで)。
Presets: 基本の例 (cat / car / card / dog / do / cart); 同じ文字列 (aba / aba / ab / abab); 共通部分なし (ab / ba / cd).
Random: 5 words Viz.randomWord(Viz.rand(2, 4), 'ab').
Views: tree 'Trie' (node 0 = root with label '根'; others label = the character, sub = count if it is at least 1; 'done' (group 0) if a word ends there and it is not on the path of the current word, 'active' if it is on the path of the current word, plus 'cur' for v; edgeState 'now' on the edge to v when it was just walked; in the last step no 'active' and no 'cur'); list '文字列' (the words read so far, the current one 'active'); list '答え' (one item).
Steps: first at [init] `根だけの木から始める。答えは 0。`; at [word] `「${s}」を加える。根から始める。`; per character at [char, go, count] `文字 ${c} の子があるので進む。前に通った ${k} 本を答えに足して ${total}。` (k = count before the increment) or at [char, new, count] `文字 ${c} の子がないので、新しい頂点を作る。`; at [mark] `「${s}」の終わりの印をつける。`; last at [end] `全部の組の、先頭から一致する長さの合計は ${total}。`
Result: total.

## 愚直解
input: an array of strings. Result: the sum over all pairs i < j of the length of the longest common prefix of the two strings, by direct comparison.
