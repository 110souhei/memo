title: Radix Heap (単調な優先度付きキュー)
lead: 最後に取り出した値 last との xor の桁数で、値をバケットに分ける。バケット 0 が空になったら、空でない最小のバケットを配り直す。
source: DataStructure/radix-heap.hpp
complexity: 追加 O(1)、取り出しはならし O(log C) (C は値の上限)

## 定義
取り出す値が単調に増える (取り出した値より小さい値は入れない) ときに使う、最小値を取り出す優先度付きキュー。Dijkstra 法がこの条件を満たす。

最後に取り出した値を last とし、値 x を「x xor last の 2 進数の桁数」番目のバケットに入れる (x = last ならバケット 0)。バケット b の値は、last と b 桁目より上が一致し、b 桁目が違う。取り出すとき、バケット 0 に値があればそれが最小。空なら、空でない最小のバケットの最小値を新しい last にして、そのバケットの値を配り直す。配り直した値は、last との xor の桁数が必ず減るので、各値が動く回数は桁数以下になる。

## 疑似コード
push|push(x): x xor last の桁数 b のバケットに x を入れる
pop|pop: バケット 0 の値を取り出す
move|  バケット 0 が空なら先に: 空でない最小のバケットの最小値を last にし、そのバケットの値を配り直す

## 用語
桁数: 2 進数で書いたときの長さ。0 の桁数は 0。

## 凡例
cell active: いま入れた / 配り直した値

## 問題
- [Library Checker - Shortest Path](https://judge.yosupo.jp/problem/shortest_path) Dijkstra 法のキューに使う

## 実装
Input: Viz.parseQueries(text, { forms: ['push x', 'pop'], maxQ: 14 }) (no array line); 0 ≦ x ≦ 63 ('x は 0〜63 にしてください'); push x needs x ≥ last (`push する値は、最後に取り出した値 ${last} 以上にしてください`); a pop on an empty heap fails ('空のときは pop できません'). parse returns the array of queries. inputHelp: 「push x」(x を入れる、0〜63) か「pop」(最小を取り出す) を 1 行ずつ。入れる値は、最後に取り出した値以上にする。
Presets: 基本の例 (push 5 / push 12 / push 7 / push 30 / pop / push 9 / pop / pop / push 40 / pop / pop); 同じ値 (push 3 / push 3 / push 8 / pop / pop / push 3 / pop / pop); 大きな値 (push 63 / push 32 / push 33 / pop / push 47 / pop / pop / pop).
Random: 12 valid queries: push (x in last..63) with probability 0.6 and always when empty, otherwise pop.
Buckets 0..6 (63 has 6 bits). A bucket keeps its values in insertion order; its minimum is found by scanning it. last starts at 0.
Views: table 'バケット (last との xor の桁数)' (rows 0..6 named `${b}`, no head, cells = the values of the bucket in order, padded with null to the longest bucket (at least 1 column); in a push step the new value 'active'; in a move step the redistributed values 'active'); list 'last' (one item: last); list '取り出した値' (state done).
Steps: per push at [push] `push ${x}: ${x} xor ${last} = ${d} の桁数は ${b} なので、バケット ${b} に入れる。`; per pop, if bucket 0 is empty, first at [move] `バケット 0 が空。空でない最小のバケット ${b} の最小値 ${m} を last にして、${values joined with ', '} を配り直す。`; then at [pop] `pop: バケット 0 の ${x} を取り出す。`; last at [] `全部の操作が終わった。`
Result: the popped values.

## 愚直解
input: the array of queries. Keep a plain array; push appends; pop removes and returns the minimum. Result: the popped values in order.
