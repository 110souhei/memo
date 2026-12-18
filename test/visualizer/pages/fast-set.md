title: 64 分木の整数集合
lead: 整数の集合を 64 個ずつの 01 の塊にまとめ、塊が空かどうかをまた 64 個ずつまとめる。次の要素も前の要素も、数段で見つかる。
source: DataStructure/fast-set.hpp
complexity: 1 操作あたり O(log_64 N)

## 定義
0 以上 N 未満の整数の集合について、追加、削除と、「x 以上で最小の要素」(next)、「x 以下で最大の要素」(prev) に答える。

一番下の段では、整数 x が集合にあるかを 1 ビットで持ち、64 ビットずつ 1 つの語にまとめる。1 つ上の段では、下の段の語が空でないかを 1 ビットで持つ。これを語が 1 つになるまで重ねる。N = 2^24 でも 4 段で済む。

next(x) では、まず x のいる語の、x 以上の位置に 1 があるかを見る。なければ 1 段上がり、自分より右の語に空でないものがあるかを見る。見つかったら、一番左の 1 を選びながら下の段へ降りる。1 語の中で一番左 (右) の 1 を探すのはビット演算 1 回で済む。

このページでは、見やすいように 1 語を 4 ビットにした 3 段の木 (N = 48) で見せる。

## 疑似コード
ins|insert(x): 下の段から順に、x のいる位置のビットを 1 にする
era|erase(x): 下の段のビットを 0 にする。語が空になったら、上の段のビットも 0 にする
up|next(x) / prev(x): いまの語の、x から右 (左) に 1 があるか見る。なければ 1 段上がって隣から探す
down|  見つかったら、一番左 (右) の 1 を選びながら下の段へ降りる
none|  一番上でも見つからなければ、答えはない

## 用語
語: まとめて 1 回で扱えるビットの並び。ライブラリでは 64 ビット、このページでは 4 ビット。

## 凡例
node active: いま見た / 書き換えた語
node cur: 上がっていく / 降りていく途中の語
node done: 空でない語
cell active: 操作で変わった / 答えになった要素

## 問題
- [Library Checker - Predecessor Problem](https://judge.yosupo.jp/problem/predecessor_problem) そのまま解ける
- [ABC228 D - Linear Probing](https://atcoder.jp/contests/abc228/tasks/abc228_d) 空いている位置の集合で next を使う
- [ABC370 D - Cross Explosion](https://atcoder.jp/contests/abc370/tasks/abc370_d) 行ごと・列ごとに残っている壁の集合を持つ
- [ABC330 E - Mex and Update](https://atcoder.jp/contests/abc330/tasks/abc330_e) 「個数が 0 の値」の集合の最小値が mex

## 実装
Input: Viz.parseQueries(text, { forms: ['insert x', 'erase x', 'next x', 'prev x'], maxQ: 14 }); Viz.fail('x は 0〜47 にしてください') if an x is outside 0..47. parse returns the queries array. inputHelp: 「insert x」「erase x」「next x」「prev x」を 1 行ずつ (x は 0〜47、14 行まで)。
Presets: 基本の例 (insert 5 / insert 6 / insert 30 / insert 41 / next 7 / prev 29 / erase 30 / next 7 / prev 4); 近くにある (insert 12 / insert 14 / insert 15 / next 13 / prev 13 / erase 12 / prev 13); 空になる (insert 20 / erase 20 / next 0 / prev 47 / insert 47 / next 0).
Random: 5 random inserts, then 5 random operations of the 4 kinds.
Data: bits[0] = 12 words of 4 bits (x is bit x % 4 of word floor(x / 4)), bits[1] = 3 words (bit i % 4 of word floor(i / 4) is 1 iff word i of level 0 is not 0), bits[2] = 1 word (bits 0..2 for the 3 words of level 1). The text of a word lists bit 0 first (left = small numbers): word with bits 1 and 2 set -> '0110'.
next(x): i = x; for h = 0, 1, 2: word index q = floor(i / 4), position p = i % 4; if q < number of words of level h and some bit >= p is set in word q: i = 4q + the smallest such bit, then for g = h - 1 down to 0: i = 4i + the smallest set bit of word i of level g; return i. Otherwise i = q + 1. Return none after h = 2. prev(x) is symmetric: the largest bit <= p; otherwise i = q - 1; return none if i < 0.
Views: tree '語の木' (16 nodes: 0 = the top word, 1..3 = level 1, 4..15 = level 0, parent of level-0 word k = 1 + floor(k / 4); label = the 4-character text of the word (the top word has only 3 characters); sub for level 0: `${4k}-${4k+3}`, null for the others; state 'done' if the word is not 0, otherwise ''; the word looked at or changed in this step 'active', the other words already visited in this operation 'cur' (added to 'done')); list '集合' (the elements in ascending order; an element inserted or found as the answer in this step 'active'); list '答え' (per next / prev query the number or 'なし').
Steps: first at [] `空の集合から始める。`; insert: per level from the bottom at [ins] `insert ${x}: ${h + 1} 段目の語 ${q} のビット ${p} を 1 にする。`, stop after the first level whose bit was already 1 (message there: `insert ${x}: ${h + 1} 段目の語 ${q} のビット ${p} はもう 1。上の段も変わらない。`); erase: if x is not in the set one step at [era] `erase ${x}: 集合にない。`; otherwise per level at [era] `erase ${x}: ${h + 1} 段目の語 ${q} のビット ${p} を 0 にする。` and, if the word is now 0 and there is a higher level, in addition `語が空になったので、上の段へ。`, otherwise stop; next / prev: per level looked at without success at [up] `${kind} ${x}: ${h + 1} 段目の語 ${q} の、ビット ${p} から${'右' for next, '左' for prev}に 1 はない。` (if there is no such word or position because i is out of range: `${kind} ${x}: ${h + 1} 段目にはもう語がない。`), with success at [up] `${kind} ${x}: ${h + 1} 段目の語 ${q} に 1 がある。ビット ${b} を選ぶ。`; per level while going down at [down] `${g + 1} 段目の語 ${i} で、一番${'左' or '右'}の 1 はビット ${b}。`; then at [down] `${kind} ${x} の答えは ${ans}。` or at [none] `一番上の段まで見ても 1 がない。${kind} ${x} の答えはない。`; last at [] `全部の操作が終わった。`
Result: the array of the answers of next / prev (-1 for none).

## 愚直解
input: array of { kind, args: [x] }. Keep a boolean array of size 48. next x = the smallest element >= x, prev x = the largest element <= x, -1 if there is none. Result: the answers of the next and prev queries in order.
