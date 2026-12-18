title: Zobrist ハッシュ (集合のハッシュ)
lead: 値ごとに乱数を割り当て、集合の値を XOR でまとめる。2 つの集合が等しいかを、数 1 つの比較で判定できる。
source: Math/zobrist-hash.hpp
complexity: 前計算 O(N)、質問 O(1) (まちがえる確率は 2^−64 ほど)

## 定義
数列 a, b の先頭 x 個、y 個に現れる値の「集合」が等しいかを、何回も判定する。並び順や、同じ値が何回現れるかは無視する。

値ごとに、ばらばらな乱数 (ふつうは 64 ビット) を 1 つずつ割り当て、集合のハッシュを、要素の乱数を全部 XOR したものとする。XOR は順番によらないので、同じ集合なら必ず同じハッシュになる。違う集合が、たまたま同じハッシュになる確率は、64 ビットなら約 2 の 64 乗分の 1 しかない。

先頭から見ていき、初めて現れた値のときだけ乱数を XOR すれば、先頭 i 個の集合のハッシュが全部求まる。個数も区別したいとき (多重集合) は、XOR ではなく足し算を使えばよい。

## 疑似コード
random|値ごとに、乱数を 1 つずつ割り当てる
first|先頭から順に: 初めて現れた値なら、ハッシュに乱数を XOR する
again|  もう現れた値なら、ハッシュは前と同じ
query|質問 (x, y): a の先頭 x 個と b の先頭 y 個のハッシュを比べる

## 用語
XOR: 2 進数の桁ごとに、違えば 1、同じなら 0 とする計算。
集合: 並び順と、同じものの個数を区別しない集まり。

## 凡例
cell active: いま求めたハッシュ
cell range: XOR する乱数
cell off: もう現れた値
cell done: 質問で比べるハッシュ

## 問題
- [ABC250 E - Prefix Equality](https://atcoder.jp/contests/abc250/tasks/abc250_e) そのまま解ける
- [ABC367 F - Rearrange Query](https://atcoder.jp/contests/abc367/tasks/abc367_f) 個数も区別するので、足し算のハッシュを使う

## 実装
Input text: the first line is a (1..12 integers 1..8), the second line is b (1..12 integers 1..8), then 1..4 lines "x y" (1 <= x <= length of a, 1 <= y <= length of b). Write the parser yourself with Viz.fail: 1 行目に a、2 行目に b を書いてください (1〜12 個、値は 1〜8) / 質問は「x y」の形で 1〜4 行書いてください / x は 1〜${n}、y は 1〜${m} にしてください. parse returns { a, b, queries: [[x, y], ...] }. inputHelp: 1 行目に a、2 行目に b (どちらも 12 個まで、値は 1〜8)、続けて質問「x y」(a の先頭 x 個と b の先頭 y 個の集合が等しいか) を 1 行ずつ (4 行まで)。
Presets: 基本の例 (1 2 3 4 5 / 1 2 2 4 3 / 2 2 / 2 3 / 4 5 / 5 5); くり返しが多い (3 3 1 1 2 / 1 3 1 3 2 2 / 2 1 / 4 4 / 5 6); ずっと違う (1 2 3 / 4 5 6 / 1 1 / 3 3).
Random: a and b: 6..10 values random 1..5; 3 random queries.
The random numbers are fixed 8-bit numbers so that the page is always the same: R[1..8] = 0x9d, 0x53, 0xe8, 0x2b, 0xc6, 0x74, 0x1f, 0xb1. Show them and the hashes in binary with 8 digits. They are linearly independent over F2, so two different sets never get the same hash on this page.
Views: table '値の乱数' (head = the values 1..8, one row with the 8 digits; the random number used in this step 'range'); table 'a' and table 'b' (head = 1..length, rows '値' and 'ハッシュ' (null until computed); values that occurred before 'off' from their step on; the hash computed in this step 'active'; in a query step the hashes at x and at y 'done'); list '答え' (vertical, items `(${x}, ${y}): 等しい` or `(${x}, ${y}): 違う`).
Steps: first at [random] `値ごとに、8 ビットの乱数を割り当てる。ここでは、違う集合のハッシュが重ならない数を選んである。`; per element of a, then of b at [first] `a の ${i} 個目の ${v} は初めて現れた。乱数を XOR して ${hash}。` or at [again] `a の ${i} 個目の ${v} はもう現れている。ハッシュは変わらない。` (with b for the second array); per query at [query] `a の先頭 ${x} 個と b の先頭 ${y} 個のハッシュは` followed by `同じ。集合は等しい。` or `違う。集合は違う。`
Result: the array of true / false.

## 愚直解
input: { a, b, queries: [[x, y], ...] }. Compare the sorted distinct values of a.slice(0, x) and b.slice(0, y). Result: the array of true / false.
