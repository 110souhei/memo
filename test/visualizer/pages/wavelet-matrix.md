title: Wavelet Matrix
lead: 値を上の桁から 1 ビットずつ見て、0 のものを前、1 のものを後ろへ順序を保って並べ替えた表を作る。区間の k 番目に小さい値が、桁の数だけ下りるだけで求まる。
source: DataStructure/wavelet-matrix.hpp
complexity: 前計算 O(N log V)、問い合わせ O(log V)

## 定義
長さ N の数列に対して、「区間 [l, r) で k 番目に小さい値」などを答えるデータ構造。値を 2 進で書き、上の桁から段を作る。各段では、いまの並びの各値のその桁のビットを記録し、ビットが 0 のものを前、1 のものを後ろへ、順序を保ったまま並べ替えて次の段に渡す。段ごとに 0 の個数 Z も覚える。

問い合わせでは、上の段から区間 [l, r) の中の 0 の個数 c を数える。k < c なら答えのその桁は 0 で、区間は 0 の側 (前の方) の対応する位置に移る。そうでなければ桁は 1 で、k から c を引き、区間は 1 の側 (Z より後ろ) に移る。区間の新しい位置は「そこまでの 0 (または 1) の個数」でわかるので、各段 O(1) (ビットの個数を数える表を使う) で進める。

## 疑似コード
build|上の桁から順に、各段で: いまの並びのそのビットを記録し、0 のものを前、1 のものを後ろへ (順序を保って) 並べ替える
zeros|    その段の 0 の個数 Z を覚える
kth|kth(l, r, k): 上の段から:
cnt|    [l, r) の中の 0 の個数 c を数える
go0|    k < c なら: その桁は 0。l, r を 0 の側の位置 (そこまでの 0 の個数) に移す
go1|    そうでなければ: その桁は 1。k ← k - c、l, r を 1 の側の位置 (Z + そこまでの 1 の個数) に移す
ans|最後に集めたビットが答え

## 用語
段: 1 つの桁に対応する行。上の段ほど上の桁。
Z: その段でビットが 0 の値の個数。

## 凡例
cell range: いま見ている区間
cell cur: 答えの桁が決まった段の区間

## 問題
- [Library Checker - Range Kth Smallest](https://judge.yosupo.jp/problem/range_kth_smallest) このページと同じ問い合わせ
- [Library Checker - Static Range Frequency](https://judge.yosupo.jp/problem/static_range_frequency) 区間の中の値 x の個数

## 実装
Input: Viz.parseQueries(text, { forms: ['kth l r k'], array: { min: 1, max: 10, lo: 0, hi: 7 }, maxQ: 4 }); check 0 <= l < r <= N else Viz.fail(`0 ≦ l < r ≦ ${N} にしてください`), 0 <= k < r - l else Viz.fail('k は 0 以上 r - l 未満にしてください'). parse returns { a, queries }. inputHelp: 1 行目に数列 (10 個まで、0〜7)。2 行目から「kth l r k」(A[l] から A[r-1] の中で k 番目 (0 から数える) に小さい値) を 1 行ずつ。
Presets: 基本の例 (5 4 5 5 2 1 5 6 1 3 / kth 1 7 2 / kth 0 10 9 / kth 4 6 0); 同じ値が多い (3 3 1 3 1 / kth 0 5 2 / kth 1 4 1); 小さい順 (0 1 2 3 4 5 6 7 / kth 2 6 3).
Random: 10 values 0..7, 2 queries.
3 levels: bit 2, bit 1, bit 0 (values 0..7).
Views: main table '段ごとの並びとビット' (head = positions 0..N-1; for each level i = 0, 1, 2 (bit 2 - i) two rows: `段 ${i} の並び` (the values in the order of that level) and `段 ${i} のビット` (the bit of each); in a query the cells [l, r) of the current level in both rows 'range', 'cur' instead of 'range' for the level just decided); list 'Z (段ごとの 0 の個数)' (items `段 ${i}: ${Z}`); list '答え' (state done).
Steps: per level at [build, zeros] `段 ${i}: 桁 ${bit} のビットを書き、0 のものを前、1 のものを後ろへ並べる。0 は ${Z} 個。` (one step per level, the rows of that level appear in it); per query at [kth] `kth ${l} ${r} ${k}: A[${l}] から A[${r - 1}] で ${k} 番目に小さい値を求める。`; per level at [cnt, go0] `段 ${i}: [${l}, ${r}) の 0 は ${c} 個。k = ${k} < ${c} なので桁は 0。区間は [${nl}, ${nr})。` or at [cnt, go1] `段 ${i}: [${l}, ${r}) の 0 は ${c} 個。k = ${k} ≥ ${c} なので桁は 1。k は ${k - c}、区間は [${nl}, ${nr})。`; at [ans] `答えは ${v} (2 進で ${3 bits})。`
Result: the array of the answers.

## 愚直解
input: { a, queries }. Sort a.slice(l, r) and take index k. Result: the answers.
