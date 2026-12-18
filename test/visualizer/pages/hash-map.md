title: ハッシュマップ (線形探査)
lead: キーから計算した場所に入れ、ふさがっていたら隣を見る。消した場所には印を残し、込んできたら表を 2 倍にして作り直す。
source: DataStructure/hash-map.hpp
complexity: 1 操作あたり平均 O(1)

## 定義
キーと値の組を持ち、追加、検索、削除を平均 O(1) で行う。

長さ C (2 のべき乗) の表を用意し、キー k を、ハッシュ関数の値 h(k) を C で割った余りの場所に入れる。そこが別のキーでふさがっていたら、空いた場所に当たるまで 1 つずつ右を見る (端まで行ったら先頭へ戻る)。これを線形探査という。検索も同じ順に見ていき、空の場所に当たったら「ない」とわかる。

削除で場所を空に戻すと、その先にあるキーの検索が途中で止まってしまう。そこで「削除済み」の印を残し、検索では飛ばして先へ進む。キーと印が増えると探す距離が延びるので、表の半分を超えたら長さを 2 倍にして、キーだけを入れ直す。

ライブラリのハッシュ関数は、乱数の種を混ぜた splitmix64。このページでは、動きを追えるように h(k) = 7k + 3 を使う。

## 疑似コード
hash|i = h(k) mod C
probe|場所 i が空でない間: 同じキーなら見つかった。違えば i = (i + 1) mod C
put|set(k, v): 見つかれば値を書き換え、なければ空の場所に入れる
get|get(k): 見つかれば値、空の場所に当たれば「なし」
del|erase(k): 見つかった場所を「削除済み」にする
grow|キーと「削除済み」の合計が C / 2 を超えたら、C を 2 倍にして入れ直す

## 用語
線形探査: ふさがっていたら 1 つ隣、また隣、と順に空きを探す方法。
ハッシュ関数: キーを、散らばった整数に変える関数。

## 凡例
cell active: 入れた / 見つかった場所
cell cur: 探しはじめの場所
cell range: 見て、通りすぎた場所
cell off: 削除済みの場所

## 問題
- [Library Checker - Associative Array](https://judge.yosupo.jp/problem/associative_array) そのまま解ける
- [ABC228 D - Linear Probing](https://atcoder.jp/contests/abc228/tasks/abc228_d) 線形探査そのものの問題 (続けて埋まると遅いので、次の空きを別に管理する)

## 実装
Input: Viz.parseQueries(text, { forms: ['set k v', 'get k', 'erase k'], maxQ: 14 }); Viz.fail('キーと値は 0〜99 にしてください') for arguments outside 0..99. parse returns the queries array. inputHelp: 「set k v」「get k」「erase k」を 1 行ずつ (キーと値は 0〜99、14 行まで)。
Presets: 基本の例 (set 1 10 / set 9 20 / set 4 30 / get 9 / erase 1 / get 9 / get 17 / set 9 25 / set 2 40 / set 6 50 / get 6); 同じ場所に集まる (set 3 1 / set 11 2 / set 19 3 / get 19 / get 27); 消して入れ直す (set 5 7 / erase 5 / get 5 / set 5 8 / get 5).
Random: 10 operations with keys from 6 random different keys of 0..40: set with probability 1/2, get 1/4, erase 1/4; the first three are sets.
The table starts with C = 8. Slots have flag 0 (empty), 1 (used), 2 (deleted). A set of a new key uses the first slot with flag 0 (deleted slots are not reused). After a set that added a key: if (used + deleted) * 2 > C then grow: C *= 2, all flags cleared, the used entries of the old table reinserted in the order of the old slots. C becomes at most 32. There is always an empty slot.
Views: table '表' (the slots in rows of 8: head 0..7, the rows `${8 * row}〜` + 'キー' and '値' alternating: for every block of 8 slots one row `${s}〜${s + 7} キー` and one row `${s}〜${s + 7} 値`; empty slots null, deleted slots '×' in the key row and null in the value row with state 'off'; states in the key row: the start slot of the search 'cur', the slots passed by 'range', the slot where the entry was put, found or deleted 'active'; a slot may have 'cur active'); list '計算' (one item: `7 × ${k} + 3 = ${7 * k + 3}、mod ${C} = ${i}`; empty in the first, grow and last step); list '答え' (the results of get: the value or 'なし').
Steps: first at [] `長さ 8 の空の表から始める。`; per operation one step after the change: set of a new key at [hash, probe, put] `set ${k} ${v}: ${i0} から探し、空いている ${i} に入れる。` (if i = i0: `set ${k} ${v}: 場所 ${i} が空いているので、入れる。`); set of an existing key at [hash, probe, put] `set ${k} ${v}: 場所 ${i} に ${k} があるので、値を ${v} に書き換える。`; get at [hash, probe, get] `get ${k}: 場所 ${i} で見つかった。値は ${v}。` or `get ${k}: ${i0} から探し、空の場所 ${i} に当たったので、ない。`; erase at [hash, probe, del] `erase ${k}: 場所 ${i} を「削除済み」にする。` or `erase ${k}: 空の場所 ${i} に当たったので、ない。`; after a set that needs it at [grow] `キーと「削除済み」が合わせて ${used + deleted} 個で、半分を超えた。長さを ${C} にして、キー ${used} 個を入れ直す。` (the view shows the new table, all reinserted entries 'active'; C = the new length); last at [] `全部の操作が終わった。キーは ${used} 個。`
Result: the array of the results of get (the value, or -1 if there is none).

## 愚直解
input: array of { kind: 'set' | 'get' | 'erase', args: [...] }. Use a plain JavaScript Map. Result: for every get the value or -1.
