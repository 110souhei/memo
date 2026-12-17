title: 転倒数
lead: 「前にある方が大きい」組の個数を、値ごとの個数を数えながら左から順に求める。
source: Misc/inversion-count.hpp
complexity: O(N log N) (個数の管理に BIT を使う)

## 定義
数列 A で、i < j なのに A[i] > A[j] となる組 (i, j) を転倒といい、その個数を転倒数という。隣り合う 2 つを入れ替えて小さい順に並べるときの、最小の入れ替え回数と等しい (バブルソートの交換回数)。

左から順に見て、各 A[j] について「それより前にあって、A[j] より大きい数の個数」を足していけばよい。いままでに出た値の個数を値ごとに数えておけば、A[j] より大きいところの和として求まる。和を BIT で計算すると、1 回が O(log N) になる。

## 疑似コード
init|count[v] ← 0, 答え ← 0
loop|j = 0, 1, ..., N-1 の順に:
query|    c ← A[j] より大きい値の count の和
add|    答え ← 答え + c
put|    count[A[j]] ← count[A[j]] + 1
end|答えが転倒数

## 用語
転倒: 大きい数が小さい数より前にある組。同じ値の組は数えない。
座標圧縮: 値を、小さい順の順位に置き換えること。値が大きくても count の表が小さくて済む。

## 凡例
bar cur: いま見ている A[j]
bar active: A[j] より大きい、前の値
bar range: 見終わった値
cell range: A[j] より大きい値の個数

## 問題
- [AOJ ALDS1_5_D - The Number of Inversions](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_5_D) そのまま
- [ABC190 F - Shift and Inversions](https://atcoder.jp/contests/abc190/tasks/abc190_f) 先頭を末尾へ移したときの変化
- [ABC264 D - "redocta".swap(i,i+1)](https://atcoder.jp/contests/abc264/tasks/abc264_d) 隣の入れ替えの最小回数

## 実装
Input: parseArray min 1, max 16, lo 1, hi 20. parse returns the array. inputHelp: 数列を空白で区切って書く (1〜20 の整数、16 個まで)。
Presets: 基本の例 (3 8 5 1 9 4 7 2); 小さい順 (1 2 3 4 5 6); 大きい順 (6 5 4 3 2 1); 同じ値を含む (3 1 3 2 1 2).
Random: 10 values 1..12.
Views: bars '数列 A' (value v, label = index; 'cur' for j, 'active' for earlier elements larger than A[j] during the steps of j, 'range' for the other earlier elements; after the end all 'range'); table 'count (値ごとの個数)' (head = the distinct values of A in increasing order, row 個数; cells of values larger than A[j] 'range' in the query step, cell of A[j] 'cur' in the put step); table '前にある大きい数の個数' (head = indices, row c, null if unknown); list '答え' (one item).
Steps: first at [init] `count は全部 0、答えは 0。`; per j two steps: at [loop, query, add] `A[j] = x より大きい数が、前に c 個ある。答えは a + c = b。` (after the addition); at [put] `count[x] を k に増やす。`; last at [end] `転倒数は b。`
Result: the number of inversions.

## 愚直解
input: an array of integers. Result: the number of pairs i < j with a[i] > a[j], by two loops.
