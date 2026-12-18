title: 区間の集合
lead: 数の集合を、重ならない区間の並びとして持つ。足すときは触れる区間を 1 つにまとめ、取り除くときは切り分ける。
source: DataStructure/interval-set.hpp
complexity: 1 回あたりならし O(log N)

## 定義
整数の集合に対して、「区間 [l, r) を全部足す」「区間 [l, r) を全部取り除く」「x 以上で、入っていない最小の整数 (mex) を答える」を行うデータ構造。

集合を、重ならず、となり合ってもいない区間の並びで表す。区間を足すときは、重なる区間やとなり合う区間を取り除き、全部をまとめた 1 つの区間を入れる。1 回でたくさんの区間が消えることがあるが、区間は 1 回の操作で高々 2 個しか増えないので、消える回数の合計も操作の回数で抑えられる。ならすと 1 回 O(log N) になる。

## 疑似コード
|足す([l, r)):
touch|    [l, r) に触れる区間 [a, b) がある間: 取り除き、l ← min(l, a), r ← max(r, b)
insert|    [l, r) を入れる
|
|取り除く([l, r)):
hit|    [l, r) と重なる区間 [a, b) をそれぞれ取り除く
rest|    はみ出した部分 [a, l) と [r, b) を入れ直す
|
|mex(x):
mex|    x を含む区間 [a, b) があれば b, なければ x を返す

## 用語
[l, r): l 以上 r 未満。[1, 3) と [3, 5) はとなり合っているので、足すと [1, 5) にまとまる。
触れる: 重なっているか、となり合っていること (a ≦ r かつ l ≦ b)。

## 凡例
cell active: 集合に入っている数
cell range: 操作の区間
cell cur: 答え

## 問題
- [ABC256 D - Union of Interval](https://atcoder.jp/contests/abc256/tasks/abc256_d) 足すだけ
- [ABC228 D - Linear Probing](https://atcoder.jp/contests/abc228/tasks/abc228_d) 空いている場所を mex で探す
- [ABC330 E - Mex and Update](https://atcoder.jp/contests/abc330/tasks/abc330_e) 変更しながら mex を答える

## 実装
Input: parseQueries forms ['add l r', 'del l r', 'mex x'] without array, maxQ 12. Check 0 <= l < r <= 20 else Viz.fail('0 ≦ l < r ≦ 20 にしてください'), 0 <= x < 20 else Viz.fail('x は 0〜19 にしてください'). parse returns { queries }. inputHelp: 操作を 1 行ずつ: 「add l r」は l 以上 r 未満の整数を全部足す、「del l r」は全部取り除く、「mex x」は x 以上で入っていない最小の整数 (0〜20)。
Presets: 基本の例 (add 2 5 / add 8 11 / add 14 17 / mex 3 / add 4 9 / del 6 7 / mex 2 / add 6 14 / mex 2); となり合う区間 (add 0 3 / add 5 7 / add 3 5 / mex 0 / del 2 4 / mex 0); 広く取り除く (add 1 4 / add 6 9 / add 11 14 / del 2 13 / mex 1 / mex 12).
Random: 7 operations (add about half; lengths 1..6).
Views: main table '数直線' (head = 0..19, one row 集合 with cells { v: '●' or '', state }: 'active' if the number is in the set; during add and del the numbers of [l, r) 'range' in the first step of the operation instead; plus 'cur' on the answer of a mex if it is < 20); list '区間' (items `[${a}, ${b})` in increasing order); list '答え' (state done).
Steps: first at [] `集合は空。`; add: first at [touch] `add ${l} ${r}: ` followed by `触れる区間はない。` or `触れる区間は ${list joined with ' と '}。取り除いて、全部をまとめた区間にする。` (before the change), then at [insert] `[${l2}, ${r2}) を入れる。` (after the change); del: first at [hit] `del ${l} ${r}: ` followed by `重なる区間はない。` or `重なる区間は ${list joined with ' と '}。` (before the change), then, if something overlaps, at [rest] `${rest parts joined with ' と '} を入れ直す。` or `はみ出した部分はない。` (after the change); mex: at [mex] `mex ${x}: ${x} を含む区間 [${a}, ${b}) があるので、答えは ${b}。` or `mex ${x}: ${x} は入っていないので、答えは ${x}。`; last at [] `全部の操作が終わった。`
Result: { answers: array of the mex answers, intervals: the final intervals as [[a, b], ...] in increasing order }.

## 愚直解
input: { queries: [{ kind: 'add' | 'del', args: [l, r] } or { kind: 'mex', args: [x] }] }. Keep a boolean array for 0..20 (20 is never in the set). add and del set l..r-1, mex scans upwards from x. Result: { answers: [mex answers], intervals: the maximal runs of the final set as [[a, b], ...] half-open, in increasing order }.
