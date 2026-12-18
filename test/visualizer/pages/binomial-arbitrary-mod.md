title: 二項係数 (任意の mod)
lead: m を素数のべき p^q に分け、階乗から p の倍数を取り除いて計算する。最後に中国剰余定理でまとめる。
source: Math/binomial-arbitrary-mod.hpp
complexity: 前計算 O(Σ p^q)、質問 O(Σ log_p n)

## 定義
m が素数とは限らないとき、二項係数 C(n, k) mod m を求める。m と共通の素因数を持つ数には逆元がないので、階乗の逆元を使う方法はそのままでは使えない。

m を素因数分解し、素数のべき p^q ごとに C(n, k) mod p^q を求めてから、中国剰余定理で合わせる。

p^q については、階乗から素因数 p だけを取り除いた数を考える。n! の中の p の倍数 p, 2p, 3p, … を p で割ると 1, 2, 3, … となり、⌊n / p⌋! が現れる。残りは「p の倍数を飛ばした積」で、周期 p^q でくり返すので、表 f を 1 つ作れば求まる。これを n が 0 になるまで続ける。

取り除いた p の個数は、n! から k! と (n − k)! の分を引いて e 個になる。よって C(n, k) ≡ p^e × (取り除いた残りの比) となり、残りの比は p と互いに素なので逆元が使える。

## 疑似コード
factor|m を素数のべき p^q に分ける
table|p^q ごとに: f(i) = 1〜i のうち、p の倍数でないものの積 (mod p^q) を表にする
level|  n, k, n − k を p で割りながら: f の値を、n の分は掛け、k と n − k の分は割る。取り除いた p の個数 e も数える
value|  C(n, k) mod p^q = p^e × (残りの比)
crt|中国剰余定理で、全部の p^q での余りを合わせる

## 用語
中国剰余定理: 互いに素な数それぞれでの余りから、積での余りが 1 つに決まること。

## 凡例
cell active: いま求めた値
cell done: いま使う f の値 (n の分)
cell range: いま使う f の値 (k と n − k の分)

## 問題
- [Library Checker - Binomial Coefficient](https://judge.yosupo.jp/problem/binomial_coefficient) そのまま解ける
- [ARC012 D - Don't worry. Be Together](https://atcoder.jp/contests/arc012/tasks/arc012_4) 任意の mod で、道の数を数える

## 実装
Input text: one line "n k m" (0 <= k <= n <= 60, 2 <= m <= 1000, every prime power p^q of m is at most 25). Write the parser yourself with Viz.fail: 「n k m」を 1 行に書いてください / 0 ≦ k ≦ n ≦ 60 にしてください / m は 2〜1000 で、素因数分解したときの p^q がどれも 25 以下の数にしてください. parse returns { n, k, m }. inputHelp: 「n k m」を 1 行に (n は 60 まで、m は 1000 まで。m の素数のべきはどれも 25 以下)。
Presets: 基本の例 (20 8 72); m = 100 (50 13 100); 素数のべき (30 11 25); 0 になる (16 5 12).
Random: n random 15..60, k random 1..n-1, m a random element of [12, 18, 24, 36, 45, 60, 72, 75, 90, 100].
For a prime power pq = p^q: f[0] = 1, f[i] = f[i-1] * i mod pq if p does not divide i, else f[i-1], for i = 0..pq-1. part(x) = f[pq-1]^floor(x / pq) * f[x mod pq] mod pq. ratio = 1, e = 0; while n_ > 0 (n_ = n, k_ = k, l_ = n - k at first): ratio = ratio * part(n_) * inverse(part(k_)) * inverse(part(l_)) mod pq; divide n_, k_, l_ by p (floor); e += n_ - k_ - l_. value = p^e * ratio mod pq.
Views: table 'f (p の倍数を飛ばした積)' (head = i = 0..25 always 26 columns, one row per prime power named `mod ${pq}`, null until its table step and for i >= pq; in the table step the cells of the row 'active'; in a level step the cell n_ mod pq of the row 'done', the cells k_ mod pq and l_ mod pq 'range' (done wins)); table '段' (head ['n', 'k', 'n − k', '残りの比', 'e'], one row per level of the current prime power named `${i} 回目` with the values n_, k_, l_ before the division and ratio and e after it; the row of this step 'active'; emptied at the table step of the next prime power); list '余り' (vertical, items `mod ${pq}: ${value}`).
Steps: at [factor] `${m} = ${prime powers joined with ' × '} に分ける。`; per prime power at [table] `mod ${pq}: ${p} の倍数を飛ばした積を表にする。`; per level at [level] `${n_}、${k_}、${l_} について f の値を使い、比は ${ratio}。${p} は合計 ${e} 個。`; at [value] `mod ${pq} では ${p}^${e} × ${ratio} = ${value}。`; last at [crt] `余りを合わせて、C(${n}, ${k}) mod ${m} = ${ans}。`
Result: ans.

## 愚直解
input: { n, k, m }. Compute the exact binomial coefficient with BigInt by Pascal's triangle, then the remainder modulo m. Result: a Number.
