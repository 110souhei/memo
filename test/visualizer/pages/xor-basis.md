title: XOR 基底
lead: たくさんの数から、XOR で同じ数を全部作れる、できるだけ少ない数の組を取り出す。
source: Math/xor-basis.hpp
complexity: 1 個の追加につき O(桁数)

## 定義
いくつかの整数から好きなものを選んで XOR をとったときに作れる数の集合を考える。同じ集合を作れる、個数が最小の整数の組を XOR 基底という。整数を 0 と 1 のベクトルとみなしたときの、線形代数の基底と同じものである。

各桁について、「その桁がいちばん上の 1 である数」を高々 1 つ持つようにする。新しい数 x を入れるときは、上の桁から順に見て、x のその桁が 1 で、担当の数がすでにあれば XOR して消す。担当がなければ、x がその桁の担当になる。最後に 0 になったら、x はいまの基底だけで作れる数なので、増えない。

作れる最大の数は、上の桁から順に「XOR すると大きくなるなら XOR する」と求まる。

## 疑似コード
|追加(x):
bit|    桁 b を上から順に見る (x の桁 b が 1 のとき):
reduce|        B[b] があれば: x ← x XOR B[b]
set|        なければ: B[b] ← x として終わる
zero|    0 になったら: x はいまの基底で作れる
|
|最大値:
max|    ans ← 0, 桁 b を上から順に: ans XOR B[b] の方が大きければ置き換える

## 用語
XOR: 2 進数の桁ごとに、違えば 1、同じなら 0 にする演算。
作れる数の個数: 基底の個数が k なら、0 も含めてちょうど 2^k 個。

## 凡例
cell range: いまの x
cell cur: いま見ている桁
cell active: 使った基底
cell done: 基底

## 問題
- [ABC141 F - Xor Sum 3](https://atcoder.jp/contests/abc141/tasks/abc141_f) 2 つに分けて XOR の和を最大にする
- [ABC283 G - Partial Xor Enumeration](https://atcoder.jp/contests/abc283/tasks/abc283_g) 作れる数を小さい順に並べる

## 実装
Input: parseArray min 1, max 8, lo 0, hi 63. The numbers have 6 bits (bit 5 is the highest). inputHelp: 整数を空白で区切って書く (0〜63、8 個まで)。
Presets: 基本の例 (45 38 11 27 52); 増えない数がある (12 10 6 3 5); 1 桁ずつ (32 16 8 4 2 1); 同じ数 (21 21 13).
Random: 5 numbers 1..63.
Views: main table '基底 B (2 進表示)' (head = 5, 4, 3, 2, 1, 0 (the bit numbers); the first row 'x' shows the digits of the current x ('range', plus 'cur' for the bit looked at; all null when there is no x); then the rows `B[${b}]` for b = 5..0: the 6 digits of B[b] with state 'done', 'active' if it was used in this step, null cells if empty); table '10 進表示' (head = 5..0, one row B with the decimal values, null if empty); list '入力' (the numbers, 'range' for the current one); list 'ans' (one item in the max steps, otherwise empty).
Steps: first at [] `基底は空。`; per number first at [bit] `${x} = ${6 digits} を追加する。`; then for b from 5 down to 0 only where bit b of the current x is 1: at [bit, reduce] `桁 ${b} は 1 で、B[${b}] がある。${x} XOR ${B[b]} = ${y}。` (after the change of x) or at [bit, set] `桁 ${b} は 1 で、担当がない。B[${b}] = ${x} とする。` and stop; if x became 0 at [zero] `0 になった。${original} はいまの基底で作れるので、基底は増えない。`; then for the maximum for every b from 5 down to 0 with B[b] present one step at [max] `${ans} XOR B[${b}] = ${y} の方が大きいので、ans = ${y}。` or `${ans} XOR B[${b}] = ${y} は大きくならないので、そのまま。`; last at [] `基底は ${k} 個。作れる数は ${2 ** k} 個で、最大は ${ans}。`
Result: { rank: k, max: ans }.

## 愚直解
input: an array of integers. Compute the set of all XOR values of subsets (including the empty one, value 0) by enumerating bitmasks. Result: { rank: log2 of the number of different values, max: the largest value }.
