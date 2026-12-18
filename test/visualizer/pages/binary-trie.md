title: Binary Trie (XOR の最小値)
lead: 整数を 2 進数の上の桁から順にたどる木に入れて、「x との XOR が最小の数」を桁の数だけの手間で見つける。
source: DataStructure/binary-trie.hpp
complexity: 1 回あたり O(桁数)

## 定義
0 以上の整数の集合に対して、数の追加と削除をしながら、「x との XOR がいちばん小さくなる要素」を答えるデータ構造。

整数を 2 進数で書き、いちばん上の桁から順に、0 なら左、1 なら右へ進む木を考える。1 つの整数が 1 つの葉に対応する。各頂点には、その下にある整数の個数を持たせる。

XOR を小さくするには、上の桁から順に、x と同じ桁の方へ進めばよい。上の桁が 0 になる方が、下の桁がどうなっても小さいからである。同じ桁の方に 1 つも数がないときだけ、反対へ進む。このとき、XOR のその桁は 1 になる。

## 疑似コード
|追加・削除(x):
walk|    根から、x の桁を上から順にたどる
count|        通った頂点の個数を 1 増やす (削除なら 1 減らす)
|
|XOR の最小値(x):
good|    上の桁から順に: x と同じ桁の子に数があれば、そちらへ進む
other|        なければ反対の子へ進む。答えのその桁は 1
ret|    着いた葉の数 y が答え (x XOR y が最小)

## 用語
XOR: 2 進数の桁ごとに、違えば 1、同じなら 0 にする演算。
個数: 削除に対応するための数。0 になった頂点は、ないものとして扱う。

## 凡例
node off: 下に数がない
node active: 下に数がある
node cur: いまいる頂点
node done: 見つけた数
edge now: 通った道

## 問題
- [Library Checker - Set Xor-Min](https://judge.yosupo.jp/problem/set_xor_min) そのまま
- [ABC308 G - Minimum Xor Pair Query](https://atcoder.jp/contests/abc308/tasks/abc308_g) 集合の中の 2 つの XOR の最小値

## 実装
Input: parseQueries forms ['add x', 'del x', 'min x'] without array, maxQ 12. The numbers have 4 bits: 0 <= x <= 15 else Viz.fail('x は 0〜15 にしてください'). Simulate the set: add of a number that is in the set: Viz.fail(`${x} はもう入っています`); del of a number that is not in it: Viz.fail(`${x} は入っていません`); min on the empty set: Viz.fail('集合が空のときは min を使えません'). parse returns { queries }. inputHelp: 操作を 1 行ずつ: 「add x」は追加、「del x」は削除、「min x」は x との XOR が最小の要素を答える (x は 0〜15、同じ数は 1 つまで)。
Presets: 基本の例 (add 5 / add 12 / add 3 / add 14 / min 6 / min 9 / del 5 / min 6); 近い数 (add 8 / add 9 / add 10 / min 11 / min 0 / del 10 / min 11); 遠い数しかない (add 0 / add 1 / min 15 / add 15 / min 14).
Random: 9 valid operations (first three add).
The tree always has all 31 nodes (heap numbering k = 1..31, node index k - 1, parent floor(k / 2) - 1, root -1), so 0 is always left.
Views: tree 'Binary Trie (4 桁)' (label = the count, for a leaf with count 1 its number as label; sub null; edgeLabel 0 or 1; state 'off' if the count is 0 (label ''), else 'active'; plus 'cur' for the current vertex; a leaf that was found is 'done' instead of 'active'; edgeState 'now' on the path walked so far in this operation); list '集合' (the numbers in increasing order); list '答え' (items `${y}`, state done).
Steps: first at [] `集合は空。`; add and del: one step after the change at [walk, count] `${x} = ${x as 4 binary digits} を追加する。通った頂点の個数を 1 増やす。` or `${x} = ${bits} を削除する。通った頂点の個数を 1 減らす。` (the whole path is 'now'); min: per digit one step at [good] `${x} = ${bits} の上から ${i} 桁目は ${c}。同じ ${c} の子に数があるので進む。` or at [other] `${x} = ${bits} の上から ${i} 桁目は ${c}。${c} の子には数がないので、${1 - c} の子へ進む。`; then at [ret] `着いた数は ${y}。${x} XOR ${y} = ${x ^ y} が最小。`; last at [] `全部の操作が終わった。`
Result: the array of the values x XOR y of the min operations.

## 愚直解
input: { queries: [{ kind: 'add' | 'del' | 'min', args: [x] }] }. Keep a Set; min x answers the smallest value of x ^ y over all y in the set; result: the array of these values.
