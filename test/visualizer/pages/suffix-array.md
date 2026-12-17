title: Suffix Array (接尾辞配列)
lead: 文字列のすべての接尾辞を辞書順に並べる。比べる長さを 1, 2, 4, ... と倍にしながら並べ替える。
source: String/suffix-array.hpp
complexity: O(N log^2 N) (並べ替えに基数ソートを使うと O(N log N)、SA-IS 法なら O(N))

## 定義
文字列 s の i 文字目から最後までを、接尾辞 i という。N 個の接尾辞を辞書順に並べたときの、開始位置の列を Suffix Array という。ある文字列が s に現れる位置は、Suffix Array の中で 1 つの区間に固まるので、二分探索で見つけられる。

先頭の k 文字だけで比べたときの順位 rank がわかっているとする。接尾辞 i の先頭 2k 文字の大小は、(rank[i], rank[i + k]) という 2 つの数の組の大小と同じになる。そこで、組で並べ替えて順位をつけ直すと、比べる長さが倍になる。順位が全部違えば終わりである。

## 疑似コード
init|rank[i] ← s[i] の順位 (1 文字で比べる)
loop|k = 1, 2, 4, ... の順に (順位が全部違うまで):
key|    各 i の組 (rank[i], rank[i+k]) を作る (範囲の外は -1)
sort|    組の小さい順に i を並べ替える
rank|    同じ組には同じ順位、違えば 1 つ大きい順位をつける
end|並んだ順の開始位置が Suffix Array

## 用語
接尾辞: 文字列の途中から最後までの部分。
辞書順: 先頭から比べて、最初に違った文字で決める順番。片方が途中で終わるときは、短い方が先。
LCP 配列: Suffix Array で隣り合う接尾辞の、先頭から一致する長さの列。違う部分文字列の個数などが求まる。

## 凡例
cell range: 順位がほかと同じ (まだ決まっていない)
cell active: いま比べる組
cell done: 順位が決まった

## 問題
- [ALPC I - Number of Substrings](https://atcoder.jp/contests/practice2/tasks/practice2_i) LCP 配列と合わせて部分文字列を数える
- [Library Checker - Suffix Array](https://judge.yosupo.jp/problem/suffixarray) 大きい入力
- [ABC141 E - Who Says a Pun?](https://atcoder.jp/contests/abc141/tasks/abc141_e) LCP 配列を使う解き方もある

## 実装
Input: one word, Viz.parseWords(text, { min: 1, max: 1, maxLen: 14 })[0]. parse returns the string. Compare characters by their code. inputHelp: 文字列を 1 つ書く (英数字、14 文字まで)。
Presets: 基本の例 (banana); くり返しが多い (abababab); 全部違う文字 (cadbe); 長い例 (mississippi).
Random: Viz.randomWord(9, 'abc').
Ranks are dense: 0, 1, 2, ... (equal keys get equal ranks).
Views: main table '接尾辞 (上から小さい順)' without head values that change: head = ['開始位置', '接尾辞', '順位', '次の順位', '新しい順位'], N rows with name = the position in the order 0..N-1; cells: start i, the suffix text, rank[i] (state 'done' if this rank is unique, else 'range'), rank[i + k] or -1 (only while a round runs, 'active', else null), new rank (only in the rank step, else null); the rows are in the current order (before the first sort: order by the first character, then by i); list '比べる文字数' with one item; list 'Suffix Array' (empty until the end, then the start positions, state done).
Steps: first at [init] `1 文字目だけで並べて順位をつける。違う順位は c 種類。`; per round: at [loop, key] `k = K: 順位と、K 文字先の順位を組にする。` (the third cell also 'active' in this step); at [sort] `組の小さい順に並べ替える。先頭の 2K 文字で比べたことになる。`; at [rank] `順位をつけ直す。違う順位は c 種類。` (the new ranks are shown in the last column; they become rank in the next step); last at [end] `全部の順位が違うので、Suffix Array は a, b, ... 。` (ranks = new ranks). If N = 1 or all ranks are already different after init go directly to the end.
Result: the suffix array.

## 愚直解
input: a string s. Result: the start positions 0..n-1 sorted by s.slice(i), compared with < and > (not localeCompare).
