title: 離散対数 (Baby-step Giant-step)
lead: a を何乗すると b になるか (mod p) を、√p 歩の小さい歩みと √p 歩の大きい歩みで挟み撃ちにして求める。
source: Math/discrete-log.hpp
complexity: O(√p) (表の検索を O(1) とする)

## 定義
素数 p と、p で割り切れない整数 a, b に対して、a^x を p で割った余りが b になる、最小の x ≧ 0 を求める問題を離散対数問題という。順に試すと p 回近くかかる。

m を √p 以上の整数とする。どんな x も x = i × m - j (1 ≦ i, 0 ≦ j < m) と書けるので、a^x = b は a^(i×m) = b × a^j と同じである。そこで、右辺の値を j = 0, 1, ..., m-1 について全部表に入れておく (小さい歩み)。次に、左辺を i = 1, 2, ... と動かし、表にある値が出るのを待つ (大きい歩み)。どちらも m 回ほどで済む。

## 疑似コード
zero|b = 1 なら: 答えは 0
baby|j = 0, 1, ..., m-1: 表に (b × a^j mod p → j) を書く (同じ値は大きい j で上書き)
giant|i = 1, 2, ..., m: y ← a^(i×m) mod p
hit|    y が表にあれば: 答えは i × m - j
miss|    なければ: 次の i へ
none|最後まで見つからなければ: 解なし

## 用語
mod p: p で割った余り。
大きい j で上書きする理由: x = i × m - j なので、同じ i なら j が大きい方が x は小さい。
中間一致: 2 つに分けて、片方を全部覚えておき、もう片方と突き合わせる考え方。

## 凡例
cell cur: いま計算した値
cell active: 表にある値
cell done: 一致した値

## 問題
- [Library Checker - Discrete Logarithm](https://judge.yosupo.jp/problem/discrete_logarithm_mod) 法が素数でない場合も含む
- [ABC270 G - Sequence in mod P](https://atcoder.jp/contests/abc270/tasks/abc270_g) 漸化式を a^x の形に直す
- [ABC222 G - 222](https://atcoder.jp/contests/abc222/tasks/abc222_g) 10^x = 1 となる最小の x ≧ 1

## 実装
Input: three integers "a b p": p a prime with 3 <= p <= 199, 1 <= a, b < p; else Viz.fail('「a b p」を整数 3 つで書いてください') / Viz.fail('p は 3〜199 の素数にしてください') / Viz.fail('a と b は 1 以上 p 未満にしてください'). parse returns { a, b, p }. inputHelp: 「a b p」を空白で区切って書く (p は 199 までの素数)。a を何乗すると、p で割った余りが b になるかを求める。
Presets: 基本の例 (3 13 101) ; 大きい法 (2 100 197); 解がない (4 3 23); 小さい法 (5 6 23).
Random: p from [23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 97], a 2..p-1, b 2..p-1.
m = the smallest integer with m * m >= p.
Views: main table '小さい歩み: b × a^j' (head = j = 0..m-1, row 値 (null if not computed yet): 'cur' for the new one, 'active' for the others; 'done' for the matching cell in the hit step); table '大きい歩み: a^(i×m)' (head = i = 1..m, row 値: 'cur' for the new one, 'done' for the matching one); list '答え' (empty until it is known, state done).
Steps: first at [] `${a}^x を ${p} で割った余りが ${b} になる x を探す。m = ${m}。`; if b = 1 at [zero] `b = 1 なので、x = 0。` and finish; per j at [baby] `j = ${j}: ${b} × ${a}^${j} mod ${p} = ${v} を表に書く。`; per i at [giant, miss] `i = ${i}: ${a}^${i * m} mod ${p} = ${y} は表にない。` or at [giant, hit] `i = ${i}: ${a}^${i * m} mod ${p} = ${y} は j = ${j} のところにある。x = ${i} × ${m} - ${j} = ${x}。` (the largest j with this value) and finish; if nothing was found at [none] `どの i でも表にない。${a} を何乗しても ${b} にはならない。`
Preset and random inputs never have b = 1 except a fourth kind: add the preset 0 乗 (7 1 11).
Result: x, or -1.

## 愚直解
input: { a, b, p }. Result: the smallest x with 0 <= x < p and a^x mod p = b, or -1, by multiplying step by step.
