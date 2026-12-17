title: KMP 法
lead: 長い文字列の中からパターンを全部見つける。一致しなかったときに、読んだ文字を読み直さない。
source: String/kmp.hpp
complexity: O(|S| + |T|)

## 定義
文字列 T の中で、パターン S と一致する場所を全部見つける問題を、文字列検索という。1 文字ずつずらして比べると、最悪で |S| × |T| 回の比較がいる。

KMP 法では、先に失敗関数 fail を作る。fail[i] は「S の先頭 i 文字の、先頭と末尾で一致する部分 (全体は除く) の最大の長さ」。途中まで一致してから外れたとき、一致していた部分の末尾は S の先頭 fail[i] 文字と同じなので、そこから比較を続けられる。

## 疑似コード
init|fail[0] ← -1, j ← -1
fback|i = 0..|S|-1 の順に:
fback|    j ≧ 0 かつ S[i] ≠ S[j] の間: j ← fail[j]
fset|    j を 1 増やし、fail[i+1] ← j
|
start|j ← 0
back|i = 0..|T|-1 の順に:
back|    j ≧ 0 かつ T[i] ≠ S[j] の間: j ← fail[j]
match|    j を 1 増やす
found|    j = |S| なら: 位置 i-|S|+1 で一致。j ← fail[j]

## 用語
fail[i]: S の先頭 i 文字について、先頭と末尾で一致する部分 (全体は除く) の最大の長さ。fail[0] は -1 とする。
j: いま一致している文字数。S の次に比べる位置でもある。
計算量: i は戻らず、j が増えるのは 1 文字につき 1 回だけなので、戻る回数の合計も O(|T|)。

## 凡例
cell cur: いま比べている文字
cell range: 一致している部分
cell done: 見つかった場所

## 問題
- [AOJ ALDS1_14_B - String Search](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_14_B) そのまま
- [ABC150 F - Xor Shift](https://atcoder.jp/contests/abc150/tasks/abc150_f) 隣どうしの xor の列に直して検索
- [ABC257 G - Prefix Concatenation](https://atcoder.jp/contests/abc257/tasks/abc257_g) 先頭との一致の長さを使う

## 実装
Input: parseWords min 2, max 2, maxLen 24 -> { t, s } (line 1 the text T, line 2 the pattern S); Viz.fail('パターンは 10 文字以内にしてください') if |S| > 10. inputHelp: 1 行目に探される文字列 T (24 文字まで)、2 行目にパターン S (10 文字まで) を書く。
Presets: 基本の例 (ababcabababcab / ababcab); 重なって現れる (aaaabaaa / aaa); 見つからない (abcabcabd / abce).
Random: pattern of length 3..4 and text of length 14, letters 'ab'.
Views: main table '照合' with head = 0..|T|-1 and two rows: T (its letters) and S, where S is drawn shifted so that S[j] is below T[i]: the cell at column c shows S[c - (i - j)] if that index is valid, else null (columns outside of the table are dropped). While building fail, the same view shows S in both rows instead (row names 'S', 'S (ずらす)'), head = 0..|S|-1. To keep the view the same in every step always give it exactly |T| columns; fill with null. States: cur on the compared cells in both rows, range on the j matched cells before them in both rows, done on the T cells of every occurrence found so far (done wins over range). table '失敗関数' with head = 0..|S|, rows S (S[i] at column i, null at the end) and fail (null until known; state cur on fail[j] when it is used); list '見つかった位置' (state done).
Steps: first at [init] `パターンどうしを比べて fail を作る。fail[0] = -1。`; building: for every move back at [fback] `S[i] = a と S[j] = b が違うので、j を fail[j] = x に戻す。`, then at [fset] `S の先頭 i+1 文字は、先頭と末尾の x 文字が一致する。fail[i+1] = x。`; at [start] `fail ができた。T を先頭から読む。`; searching: for every move back at [back] `T[i] = a と S[j] = b が違うので、j を fail[j] = x に戻す。T は読み直さない。` (if x = -1: `T[i] = a は S の先頭とも違うので、次の文字へ進む。`); at [match] `T[i] = a が一致。j 文字まで一致した。` (only when j >= 1 after the increase); at [found] `S 全体が一致。位置 p で見つかった。j を fail[|S|] = x に戻して続ける。`; last at [] `T を読み終えた。見つかった位置は k 個: p, q。` or `T を読み終えた。S は見つからなかった。`
Result: the array of positions.

## 愚直解
input: { t, s }. Result: all p in increasing order with t.slice(p, p + s.length) === s.
