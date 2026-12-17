title: 最長増加部分列 (LIS)
lead: 数列から順番を保って選んだ、増え続ける並びの最大の長さを、二分探索で求める。
source: Misc/lis.hpp
complexity: O(N log N)

## 定義
数列 A からいくつかの要素を、順番を変えずに選んだもののうち、値が真に増え続けるものを増加部分列という。その中で最も長いものを、最長増加部分列 (LIS) と呼ぶ。

長さ k の増加部分列の「最後の値」は、小さいほど後ろに続けやすい。そこで、長さごとに最後の値の最小値だけを覚えておく。この列は必ず増加するので、次の値が入る場所を二分探索で決められる。

## 疑似コード
init|L ← 空の列
read|A の各要素 x を前から順に:
find|    p ← L の中で x 以上の値がある最初の位置
append|    p がなければ: x を L の末尾に加える
replace|    あれば: L[p] ← x に置き換える
prev|    x の 1 つ前の要素 ← L[p-1] だった要素
end|L の長さが答え。1 つ前の要素を逆にたどると LIS が求まる

## 用語
L[p]: 長さ p+1 の増加部分列の、最後の値の最小値。L 自体が LIS になるとは限らない。
置き換え: 長さは伸びないが、より小さい値で終われるようになるので、あとで伸ばしやすくなる。

## 凡例
bar cur: いま見ている要素
bar active: L に入っている要素
bar done: 復元した LIS

## 問題
- [Library Checker - Longest Increasing Subsequence](https://judge.yosupo.jp/problem/longest_increasing_subsequence) 復元まで必要
- [AOJ DPL_1_D - Longest Increasing Subsequence](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DPL_1_D) 長さだけ
- [ABC354 F - Useless for LIS](https://atcoder.jp/contests/abc354/tasks/abc354_f) 各要素が LIS に入れるかどうか

## 実装
Input: parseArray min 1, max 16, lo 1, hi 30. inputHelp: 数列を空白で区切って書く (1〜30 の整数、16 個まで)。
Presets: 基本の例 (5 1 8 3 4 9 2 6 7); ずっと減る (9 7 5 3 1); 同じ値を含む (2 2 5 3 3 7 5 7); 大きな置き換え (10 20 30 1 2 3 4).
Random: 10 values 1..20.
Keep tailIndex (the index in A of each element of L) and prevIndex for every element.
Views: bars '数列 A' (value v, label = index; states: cur for the element being read, active for the elements whose index is in tailIndex, off for the other elements already read; in the last step done (group 0) for the LIS and off for the others); table 'L' with head 0..len(A)-1 and rows L and 添字 (null for empty; in a find step range on position p); table '1 つ前' with head = indices of A, row prev (null if unknown, '-' if none).
Steps: first at [init] `L は空。`; per element two steps: at [read, find] before the change: `A[i] = x。L で x 以上の最初の位置は p。` or `A[i] = x。L に x 以上の値はない。`; then at [append, prev] `L の末尾に x を加える。長さ k の増加部分列ができた。` or at [replace, prev] `L[p] を y から x に置き換える。長さ p+1 の列を、より小さい値で終われる。` (if y = x: `L[p] はすでに x なので、値は変わらない。`); last at [end] `L の長さは k。1 つ前を逆にたどると、LIS は a, b, c。`
Result: the length k.

## 愚直解
input: an array of integers. Result: the length of the longest strictly increasing subsequence, by the O(N^2) DP over the last element.
