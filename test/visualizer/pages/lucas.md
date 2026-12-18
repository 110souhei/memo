title: Lucas の定理 (二項係数 mod p)
lead: p が小さい素数のとき、n と k を p 進数で書き、桁ごとの二項係数を掛ければ C(n, k) mod p が求まる。
source: Math/lucas.hpp
complexity: 前計算 O(p^2)、質問 O(log_p n)

## 定義
素数 p で割った余りで、二項係数 C(n, k) を求める。n が p 以上だと、階乗が p の倍数になって逆元がなく、階乗を使う方法ではうまくいかない。

Lucas の定理によると、n と k を p 進数で n = (… n1 n0)、k = (… k1 k0) と書くとき、C(n, k) ≡ C(n0, k0) × C(n1, k1) × … (mod p) となる。1 つでも n_i < k_i の桁があれば 0 になる。

理由は、(1 + x)^p ≡ 1 + x^p (mod p) だから。(1 + x)^n は、桁ごとに (1 + x^(p^i))^(n_i) を掛けたものになり、x^k の係数は桁ごとに 1 通りずつ決まる。

桁は p 未満なので、0 以上 p 未満の範囲の二項係数だけを先に求めておけばよい。パスカルの三角形を p で割った余りで塗ると、同じ形が入れ子になって現れるのも、この定理のためである。

## 疑似コード
pre|0 ≤ i, j < p の C(i, j) mod p を、パスカルの三角形で求めておく
digit|n と k を p 進数で書く
mul|下の桁から順に: 答えに C(n_i, k_i) を掛ける
zero|  n_i < k_i の桁があれば、答えは 0
end|全部の桁を掛けたものが C(n, k) mod p

## 用語
パスカルの三角形: C(i, j) = C(i − 1, j − 1) + C(i − 1, j) で作る、二項係数の表。

## 凡例
cell active: いま使う C(n_i, k_i)
cell done: 求める C(n, k) の場所
cell off: p の倍数 (余り 0) の場所
cell cur: いま見ている桁

## 問題
- [ARC117 C - Tricolor Pyramid](https://atcoder.jp/contests/arc117/tasks/arc117_c) mod 3 の二項係数を使う
- [Library Checker - Binomial Coefficient (Prime Mod)](https://judge.yosupo.jp/problem/binomial_coefficient_prime_mod) p が小さく、n が p 以上になる場合がある

## 実装
Input text: one line "n k p" with p in {2, 3, 5}, 0 <= k <= n <= 17. Write the parser yourself with Viz.fail: 「n k p」を 1 行に書いてください / p は 2、3、5 のどれかにしてください / 0 ≦ k ≦ n ≦ 17 にしてください. parse returns { n, k, p }. inputHelp: 「n k p」を 1 行に (0 ≦ k ≦ n ≦ 17、p は 2、3、5 のどれか)。
Presets: 基本の例 (17 13 3); 0 になる (14 8 3); p = 2 (13 9 2); p = 5 (17 6 5).
Random: p random from 2, 3, 5; n random 8..17; k random 0..n.
Digits: the base-p digits of n, least significant first, D = the number of digits of n (at least 1); k gets the same number of digits.
Views: table 'パスカルの三角形 mod p' (head 0..17 (j), rows `${i}` for i = 0..17; only the cells with i < p and j <= i in the pre step and the following steps; the whole triangle (j <= i) only in the last step; null elsewhere; cells with value 0 and j <= i 'off'; in a mul step the cell (n_i, k_i) 'active' if k_i <= n_i, and nothing if k_i > n_i; in the last step the cell (n, k) 'done' instead of 'off'); table '桁' (head = the digit positions in the order D-1..0 written as `${p}^${i} の桁`, rows n, k, C(n_i, k_i): the digits from the digit step on (null before), the third row null until the digit is processed; the cells of the current digit 'cur'); list '積' (empty before the first mul step, then the running product mod p).
Steps: at [pre] `0 以上 ${p} 未満の二項係数 mod ${p} を求めておく。`; at [digit] `${p} 進数で、${n} は ${digits of n, most significant first, joined without separator}、${k} は ${digits of k the same way}。`; per digit i from 0 at [mul] `${p}^${i} の桁: C(${ni}, ${ki}) = ${c}。積は ${product}。`, or if ni < ki at [mul, zero] `${p}^${i} の桁: ${ni} < ${ki} なので 0。答えは 0。` (the third row gets 0, the product 0, and the remaining digits are skipped); last at [end] `C(${n}, ${k}) mod ${p} = ${ans}。三角形には、同じ形が入れ子になって現れる。`
Result: ans.

## 愚直解
input: { n, k, p }. Compute the exact binomial coefficient with BigInt by the recurrence of Pascal's triangle (without mod), then the remainder modulo p. Result: a Number.
