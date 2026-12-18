title: ローリングハッシュ
lead: 文字列を 1 つの数 (ハッシュ値) に直し、どの部分文字列のハッシュ値も O(1) で取り出して比べる。
source: String/rolling-hash.hpp
complexity: 前計算 O(N), 比較 O(1)

## 定義
文字列を B 進法の数とみなし、M で割った余りをハッシュ値とする。同じ文字列のハッシュ値は必ず同じになる。違う文字列のハッシュ値が同じになること (衝突) もあるが、M を十分大きくし、B をランダムに選べば、ほとんど起きない。

先頭から i 文字のハッシュ値を H[i] とすると、H[i + 1] = H[i] × B + (i 文字目) で順に求まる。部分文字列 s[l..r) のハッシュ値は、H[r] から、先頭の l 文字の分 H[l] × B^(r-l) を引いたものになる。だから、どこを切り出しても O(1) で求まる。

ここでは、本文 s の中から、文字列 t が現れる場所を全部探す。値を見やすくするため M = 101, B = 31 とし、文字は文字コードをそのまま使う。実際には M = 2^61 - 1 のような大きい素数を使う。

## 疑似コード
pre|H[0] ← 0, H[i+1] ← (H[i] × B + s[i]) mod M
goal|t のハッシュ値 h を求める
loop|l = 0, 1, 2, ... の順に (r = l + t の長さ):
get|    x ← (H[r] - H[l] × B^(r-l)) mod M
eq|    x = h なら: t と同じとみなす (衝突が心配なら文字も比べる)
ne|    x ≠ h なら: 必ず違う

## 用語
衝突: 違う文字列のハッシュ値が同じになること。M が 101 だと、100 回に 1 回ほど起きる。
mod: 割った余り。引き算で負になったら M を足す。

## 凡例
cell range: いま比べている部分
cell active: いま使っている H
cell done: t が見つかった場所

## 問題
- [ABC141 E - Who Says a Pun?](https://atcoder.jp/contests/abc141/tasks/abc141_e) 二分探索と組み合わせる
- [ABC284 F - ABCBAC](https://atcoder.jp/contests/abc284/tasks/abc284_f) 部分文字列と、逆から読んだ文字列を比べる
- [Library Checker - Z Algorithm](https://judge.yosupo.jp/problem/zalgorithm) 一致する長さを二分探索で求める

## 実装
Input: Viz.parseWords(text, { min: 2, max: 2, maxLen: 16 }) = [s, t]; Viz.fail('2 行目の文字列は 1 行目より長くできません') if t is longer than s. parse returns { s, t }. inputHelp: 1 行目に本文 s、2 行目に探す文字列 t を書く (英数字、16 文字まで)。
Presets: 基本の例 (abracadabra / abra); 重なって現れる (aababaabaab / aab); 現れない (abcabcab / cc).
Random: s = Viz.randomWord(12, 'ab'), t = Viz.randomWord(3, 'ab').
Character value = charCodeAt. M = 101, B = 31; all numbers stay small, use ((x % M) + M) % M.
Views: main table 's と H' (head = 0..s.length, row 's' (the last cell null), row 'H' (null if unknown); in a compare step the cells l..r-1 of row s 'range' and H[l], H[r] 'active'; in the steps after a match all cells of row s that belong to a found occurrence are 'done' (if not 'range'); while H is computed the new cell is 'active'); table 't' (head = 0..t.length-1, one row t); list 'h (t のハッシュ値)' (one item when known); list '見つかった位置' (state done).
Steps: first at [pre] `H[0] = 0。文字は文字コード (${s[0]} なら ${code}) で表す。`; per character at [pre] `H[${i + 1}] = (${H[i]} × 31 + ${code}) mod 101 = ${H[i + 1]}。`; at [goal] `t = 「${t}」のハッシュ値は ${h}。`; per position at [loop, get, eq] `l = ${l}: 「${sub}」のハッシュ値は ${x} で、h と同じ。見つかった。` (if the strings differ although the hashes are equal: `l = ${l}: 「${sub}」のハッシュ値は ${x} で h と同じだが、文字を比べると違う (衝突)。` and it is not counted) or at [loop, get, ne] `l = ${l}: 「${sub}」のハッシュ値は ${x} で、h と違う。`; last at [] `見つかったのは ${count} か所。` (if 0: `t は現れない。`)
Result: the array of the positions.

## 愚直解
input: { s, t } (strings). Result: the array of all positions l with s.slice(l, l + t.length) === t.
