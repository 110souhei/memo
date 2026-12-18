title: 平方剰余の平方根 (Tonelli–Shanks)
lead: 素数 p を法として、x^2 ≡ a となる x を求める。p − 1 を 2 で割り切れるだけ割っておくのが鍵になる。
source: Math/mod-sqrt.hpp
complexity: O(log^2 p)

## 定義
素数 p と整数 a について、x^2 を p で割った余りが a になる x を求める。なければ、ないと答える。

0 でない a に平方根があるかどうかは、a^((p − 1) / 2) が 1 か −1 かでわかる (オイラーの規準)。1 なら平方根が 2 つ (x と p − x) ある。

p − 1 = q × 2^s (q は奇数) と書く。r = a^((q + 1) / 2)、t = a^q とすると、いつも r^2 ≡ a t が成り立つ。t が 1 になれば、r が答えになる。

t は「2 乗を何回かくり返すと 1 になる」数なので、平方根を持たない数 z から作った c = z^q のべき乗を使って直す。t が 2^i 乗で初めて 1 になるとき、b = c^(2^(m − i − 1)) を r に掛け、b^2 を t に掛けると、r^2 ≡ a t を保ったまま i が必ず小さくなる。よって、多くても s 回で t = 1 になる。

## 疑似コード
euler|a^((p − 1) / 2) が 1 でなければ、平方根はない
split|p − 1 = q × 2^s と分ける
nonres|平方根を持たない数 z を探す
init|m = s、c = z^q、t = a^q、r = a^((q + 1) / 2)
order|t ≠ 1 の間: t を 2 乗していき、1 になる回数 i を求める
fix|  b = c^(2^(m − i − 1))、r ← r b、c ← b^2、t ← t b^2、m ← i
end|r と p − r が答え

## 用語
平方剰余: 平方根を持つ数。

## 凡例
cell active: いま変わった値
cell done: 1 になった t

## 問題
- [Library Checker - Sqrt Mod](https://judge.yosupo.jp/problem/sqrt_mod) そのまま解ける

## 実装
Input text: one line "a p" (p a prime, 3 <= p <= 97, 0 <= a < p). Write the parser yourself with Viz.fail: 「a p」を 1 行に書いてください / p は 3〜97 の素数にしてください / a は 0 以上 p 未満にしてください. parse returns { a, p }. inputHelp: 「a p」を 1 行に (p は 3〜97 の素数、a は 0 以上 p 未満)。
Presets: 基本の例 (5 41); p − 1 が 2 で何回も割れる (2 97); 平方根がない (3 17); p を 4 で割ると 3 余る (11 43).
Random: p random from 13, 17, 29, 41, 73, 89, 97, 43; a = y * y mod p for a random y in 1..p-1 (with probability 1/6 any a in 1..p-1).
a = 0: the only further step after the first is at [end] with the message `0 の平方根は 0。`, result 0.
Views: table '変数' (head ['m', 'c', 't', 'r', 'r² mod p', 'a t mod p'], one row per state: `はじめ`, then `${k} 回目` after every fix step; the newest row: cells 'active', and the cell t 'done' if it is 1); table 't を 2 乗していく' (head 0..s, one row: t, t^2, t^4, ... up to the first 1; the others null; recomputed in every order step; the cell with 1 'done'); list 'わかったこと' (vertical; items added as they are found: `a^((p − 1) / 2) = ${value}`, `p − 1 = ${q} × 2^${s}`, `平方根を持たない数 z = ${z}`, `答え: ${r} と ${p - r}`).
Steps: first at [euler] `${a}^${(p - 1) / 2} = ${1 or p - 1}` followed by `。平方根がある。` or ` で、1 ではない。平方根はない。` (then stop, result -1); at [split] `${p - 1} = ${q} × 2^${s} と分ける。`; at [nonres] `${z} は ${(p - 1) / 2} 乗が ${p - 1} なので、平方根を持たない。` (z = the smallest such number from 2); at [init] `m = ${m}、c = ${c}、t = ${t}、r = ${r} から始める。`; per round at [order] `t = ${t} は、${i} 回 2 乗すると 1 になる。` then at [fix] `b = ${b} を r に、b² = ${b * b mod p} を t に掛ける。t = ${t}、r = ${r}。`; last at [end] `t = 1 になった。答えは ${r} と ${p - r}。`
Result: min(r, p - r), or -1 if there is no square root.

## 愚直解
input: { a, p }. Try x = 0, 1, ..., p - 1 and return the first x with x * x mod p = a, or -1 if there is none.
