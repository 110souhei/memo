title: Lyndon 分解 (Duval のアルゴリズム)
lead: 文字列を、辞書順で大きい順に並ぶ「Lyndon 文字列」に切り分ける。3 つの位置を動かすだけの線形時間。
source: String/lyndon-factorization.hpp
complexity: O(N)

## 定義
自分の真の接尾辞 (途中から最後までの部分) のどれよりも辞書順で小さい文字列を、Lyndon 文字列という。たとえば ab や aab は Lyndon 文字列だが、aba や aa は違う。どんな文字列も、Lyndon 文字列を辞書順で大きい順 (同じものの続きもよい) に並べた形に、ちょうど 1 通りに切り分けられる。これを Lyndon 分解という。

Duval のアルゴリズムは、まだ切っていない部分の先頭 i から読み進め、読んだ部分がいつも「同じ Lyndon 文字列のくり返し + その途中まで」になるようにする。くり返しの長さは j - k である。次の文字が期待より大きければ、読んだ部分全体が 1 つの新しい Lyndon 文字列になる。小さければ、くり返しの分だけ切り出す。

## 疑似コード
start|i < N の間: j ← i + 1, k ← i
loop|    j < N で s[k] ≦ s[j] の間:
greater|        s[k] < s[j] なら: k ← i  (全体が 1 つの Lyndon 文字列)
equal|        s[k] = s[j] なら: k ← k + 1  (くり返しの続き)
next|        j ← j + 1
cut|    長さ j - k ずつ、k を超えない間切り出し、i を進める
end|全部切り分けた

## 用語
辞書順: 先頭から比べて、最初に違った文字で決める順番。片方が途中で終わるときは、短い方が先。
最小の巡回シフト: 文字列を 2 回つなげて Lyndon 分解すると、回転させた中で辞書順最小のものが見つかる。

## 凡例
cell active: いま読んでいる部分
cell cur: 比べている s[k] と s[j]
cell done: 切り出した Lyndon 文字列 (色は順番)

## 問題
- [Library Checker - Lyndon Factorization](https://judge.yosupo.jp/problem/lyndon_factorization) そのまま
- [ABC223 B - String Shifting](https://atcoder.jp/contests/abc223/tasks/abc223_b) 最小の巡回シフト (小さいので愚直でもよい)

## 実装
Input: one word, Viz.parseWords(text, { min: 1, max: 1, maxLen: 18 })[0]. parse returns the string. Compare characters by their code. inputHelp: 文字列を 1 つ書く (英数字、18 文字まで)。
Presets: 基本の例 (abcababcaab); 全部同じ文字 (aaaa); 1 つの Lyndon 文字列 (aabab); 大きい順 (edcba).
Random: Viz.randomWord(12, 'ab').
Views: main table 's' (head = indices, row 's' with the characters: cells of finished factors 'done' with group = factor number % 8, cells i..j-1 'active', plus 'cur' at k and j in the comparison steps; row '位置' with 'i', 'k', 'j' under their positions, several letters in one cell joined with a comma, null elsewhere, j = N is not shown); list '分解' (the factors, state done, group as in the table).
Steps: first at [] `「${s}」を先頭から切り分ける。`; at [start] `i = ${i} から読み始める。j = ${i + 1}、k = ${i}。`; per comparison one step before k and j move at [loop, greater, next] `s[${k}] = ${a} < s[${j}] = ${b}。ここまで全体が 1 つの Lyndon 文字列になるので、k を ${i} に戻す。` or at [loop, equal, next] `s[${k}] = s[${j}] = ${a}。くり返しの続きなので、k も 1 つ進める。`; at [cut] (after the cut) `s[${k}] = ${a} > s[${j}] = ${b} なので切る。` or, if j = N, `終わりまで読んだので切る。` followed by `長さ ${len} の ${factors as 「...」 joined with '、'} を切り出す。`; last at [end] `Lyndon 分解は ${factors joined with ' | '}。`
Result: the array of the factors.

## 愚直解
input: a string s. Result: the Lyndon factorization as an array of strings, slowly: start with the list of single characters, and while some neighbouring pair has list[i] < list[i + 1] (string comparison with <), join the first such pair; repeat until there is none.
