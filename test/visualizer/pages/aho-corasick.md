title: Aho-Corasick 法
lead: たくさんのパターンを、文章を 1 回読むだけで同時に探す。トライ木に失敗リンクを足して作る。
source: String/aho-corasick.hpp
complexity: 構築 O(パターンの長さの合計 × 文字の種類)、検索 O(|T| + 一致の数)

## 定義
いくつかのパターンと文字列 T が与えられたとき、T の中にどのパターンがどこで現れるかを全部求める。パターンごとに検索すると、T をパターンの個数だけ読むことになる。

パターンを全部入れたトライ木を作り、各頂点 v に失敗リンク fail[v] を張る。fail[v] は「v が表す文字列の末尾の一部 (全体は除く) のうち、トライ木にある最長のもの」を指す。次の文字へ進めないときは失敗リンクをたどると、一致している部分を捨てずに続けられる。

## 疑似コード
trie|全パターンをトライ木に入れる
|
bfs|根から近い順に、各頂点 v (親 p、辺の文字 c) について:
fail|    q ← fail[p] から、c で進める頂点まで失敗リンクをたどる
fail|    fail[v] ← q から c で進んだ頂点 (なければ根)
|
scan|v ← 根。T の各文字 c について:
back|    v から c で進めない間: v ← fail[v]
go|    v ← c で進んだ頂点 (なければ根)
hit|    v と、v から失敗リンクで届く頂点のパターンが現れた

## 用語
トライ木: 共通の先頭をまとめた木。根から頂点までの文字をつなぐと、パターンの先頭部分になる。
fail[v]: v の文字列の末尾と一致する、トライ木の中で最長の (v 自身を除く) 頂点。
KMP 法との関係: パターンが 1 つだけのとき、失敗リンクは KMP 法の失敗関数と同じものになる。

## 凡例
node: トライ木の頂点
node done: パターンの終わり
node cur: いまの頂点
edge alt: 失敗リンク (根へのものは省略)

## 問題
- [Library Checker - Aho Corasick](https://judge.yosupo.jp/problem/aho_corasick) トライ木と失敗リンクを出力する
- [ABC362 G - Count Substring Query](https://atcoder.jp/contests/abc362/tasks/abc362_g) パターンごとの出現回数
- [ABC268 Ex - Taboo](https://atcoder.jp/contests/abc268/tasks/abc268_h) 現れないように文字を変える

## 実装
Input: parseWords min 2, max 7, maxLen 20 -> { text: first word, words: the others }; Viz.fail('パターンは 8 文字以内にしてください') if a pattern is longer than 8. inputHelp: 1 行目に文字列 T (20 文字まで)、2 行目からパターンを 1 行に 1 つずつ書く (6 個まで、8 文字以内)。
Presets: 基本の例 (ushersheis / he / she / his / hers); 入れ子のパターン (abcabcd / a / ab / bc / bca / c); 1 個だけ (KMP と同じ) (aabaabaaab / aabaaa).
Random: text of length 12 and 3 patterns of length 2..4, letters 'abc'.
Vertices are numbered in the order of creation, 0 is the root. A vertex is an end if some pattern ends there.
Views: tree 'トライ木と失敗リンク' (node label = vertex number, edgeLabel = the letter; state done (group 0) for pattern ends, done group 1 for the vertices whose pattern is reported in the current step; plus cur for the current vertex; edgeState 'now' for the edge used in the current step; links: every known fail[v] that is not the root, state 'alt', and 'alt now' when it is used or set in this step); table 'T' with head = positions 0.., one row T with the letters (cur on the letter being read, off on letters already read; done group 1 on the letters of a match reported in this step); list '見つかったもの' (vertical) with items `${start}〜${end}: ${pattern}` (state done, group 1).
Steps: first at [] with only the root: `パターンを順にトライ木に入れる。`; at [trie] one step per pattern: `「word」を入れる。新しい頂点は k 個。`; then in BFS order for every vertex at depth >= 2 at [bfs, fail]: `頂点 v (文字列「abc」) の失敗リンクは、頂点 f (「bc」) を指す。` or `頂点 v (文字列「abc」) の末尾で始まるものはないので、失敗リンクは根を指す。` (all depth 1 vertices together in one step before: `深さ 1 の頂点の失敗リンクは、全部根を指す。`); at [scan] `T を先頭から読む。根から始める。`; per letter: for every failure move one step at [back] `頂点 v から「c」で進めないので、失敗リンクで頂点 f へ。`, then at [go] `「c」を読んで頂点 v へ進む。` or `根から「c」で進めないので、根にとどまる。`, and if patterns end at v or at a vertex reachable by failure links, one step at [hit]: `頂点 v で「she」「he」が見つかった。`; last at [] `T を読み終えた。見つかったのは全部で k 個。`
Result: the array of found [start, pattern] in the order found (for one letter: longest pattern first).

## 愚直解
input: { text, words }. Result: an array of [start, pattern]: for every end position e = 0, 1, ... in the text, for all distinct words from the longest to the shortest, if text.slice(e + 1 - w.length, e + 1) === w (and the start is >= 0) push [start, w].
