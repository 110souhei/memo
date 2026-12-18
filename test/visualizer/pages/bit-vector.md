title: ビットベクタ (rank と select)
lead: 0 と 1 の列について、「先頭から r 個の中の 1 の個数」と「k 番目の 1 の場所」をすばやく答える。
source: DataStructure/bit-vector.hpp
complexity: 構築 O(N / 64)、rank O(1)、select O(log N)

## 定義
変化しない 0 と 1 の列について、次の 2 つを答える。rank(r) は先頭の r 個 (0 番目から r − 1 番目まで) の中の 1 の個数、select(k) は k 番目 (0 から数える) の 1 の位置。

列を決まった長さのブロックに分け、ブロックの手前までの 1 の個数 cnt だけを覚えておく。rank(r) は、r が入るブロックの cnt に、ブロックの中の残りの 1 の個数を足せばよい。64 ビットずつのブロックなら、残りは 1 回の命令 (popcount) で数えられるので O(1) になる。

select(k) は、cnt が k 以下の最後のブロックを二分探索で見つけ、その中を数えて求める。覚える数は 64 ビットにつき 1 つなので、累積和をそのまま持つより、ずっと少ないメモリで済む。ウェーブレット行列の部品として使う。

## 疑似コード
build|ブロックごとに、その手前までの 1 の個数 cnt を求める
rank|rank(r): r が入るブロックの cnt を取り出す
rest|  ブロックの中の、r より手前の 1 の個数を足す
select|select(k): cnt ≤ k となる最後のブロックを二分探索で探す
inside|  ブロックの中を左から数え、k 番目の 1 を見つける

## 用語
popcount: 整数を 2 進数で書いたときの 1 の個数。1 命令で求まる。

## 凡例
cell range: 使う cnt のブロック
cell active: 数えた 1 / 使う cnt
cell done: 答えの場所

## 問題
- [Library Checker - Range Kth Smallest](https://judge.yosupo.jp/problem/range_kth_smallest) ウェーブレット行列の中で、rank を何回も使う
- [Library Checker - Static Range Frequency](https://judge.yosupo.jp/problem/static_range_frequency) これもウェーブレット行列で解ける

## 実装
Input text: the first line is a string of 0/1 of length 1..24, then 1..6 lines "rank r" (0 <= r <= n) or "select k" (0 <= k < number of ones). Write the parser yourself with Viz.fail: 1 行目に 0 と 1 の列を書いてください (1〜24 文字) / 質問は「rank r」か「select k」の形で 1〜6 行書いてください / rank の r は 0〜${n} にしてください / select の k は 0 以上、1 の個数 ${ones} 未満にしてください. parse returns { s: the string, queries: [{ kind, x }] }. inputHelp: 1 行目に 0 と 1 の列 (24 文字まで)、続けて「rank r」(先頭 r 個の 1 の個数)「select k」(k 番目の 1 の位置、0 から数える) を 1 行ずつ (6 行まで)。
Presets: 基本の例 (10110100111010010110 / rank 7 / rank 12 / select 0 / select 6 / rank 20); 0 が多い (000010000001000100000001 / select 2 / rank 16 / select 3); 全部 1 (11111111 / rank 5 / select 5).
Random: 20 random bits with at least 6 ones; 4 random queries of both kinds.
Block length W = 4. The blocks are b = 0..ceil(n / 4) - 1, cnt[b] = the number of ones before position 4b; there is one more entry cnt[number of blocks] = all ones.
Views: table 'ビット列' (head 0..n-1, rows 'bit' and 'ブロック' (the number b); in a rank step the cells of the block used 'range'; in a rest step the ones of the block before r 'active' instead; in a select step the cells of the block 'range'; in an inside step the ones of the block before the answer 'active' and the answer cell 'done'); table 'cnt (ブロックの手前までの 1)' (head = b, one row; null until computed; the cell computed or used in this step 'active'); list '答え' (vertical, items `rank(${r}) = ${value}` and `select(${k}) = ${value}`).
Steps: first at [build] `長さ 4 のブロックに分ける。最初のブロックの手前に 1 はないので cnt は 0。`; per further entry at [build] `ブロック ${b - 1} に 1 が ${c} 個。cnt は ${cnt[b]}。`; per rank query at [rank] `rank(${r}): ブロック ${b} の手前までに 1 は ${cnt[b]} 個。` (b = floor(r / 4), it may be the entry after the last block), then at [rest] `ブロックの中の、${r} より手前に ${c} 個。答えは ${value}。`; per select query at [select] `select(${k}): cnt が ${k} 以下の最後のブロックは ${b} (cnt は ${cnt[b]})。` (only real blocks), then at [inside] `ブロックの中の ${k - cnt[b]} 番目の 1 は、位置 ${value} にある。`
Result: the array of the answers.

## 愚直解
input: { s, queries: [{ kind, x }] }. rank: count the characters '1' in s.slice(0, x). select: collect the positions of all '1' characters and take the element x. Result: the array of the answers.
