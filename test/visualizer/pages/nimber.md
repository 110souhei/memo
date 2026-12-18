title: ニムの積 (nimber)
lead: XOR を足し算とする世界の掛け算。0〜15 の 16 個だけで、割り算までできる「体」になっている。
source: Math/nimber.hpp
complexity: 1 回の掛け算 O(log^1.58 A) (64 ビットなら、表を使ってさらに速くできる)

## 定義
ニムの和は XOR である。ニムの積 a ⊗ b は、a' < a と b' < b の全部について (a' ⊗ b) ⊕ (a ⊗ b') ⊕ (a' ⊗ b') を集め、その中に現れない最小の非負整数 (mex) と定める。この 2 つについて、分配法則も逆元も成り立つ。

定義どおりに計算すると遅いが、フェルマーの 2 べき F = 2^(2^k) (2, 4, 16, 256, …) には次の性質がある。x < F なら F ⊗ x は普通の積 F x になり、F ⊗ F = F ⊕ (F / 2) になる。

そこで a = a1 F ⊕ a0、b = b1 F ⊕ b0 と、上と下の半分のビットに分ける。分配法則と F ⊗ F の規則から、上の半分は (a1 ⊕ a0) ⊗ (b1 ⊕ b0) ⊕ (a0 ⊗ b0)、下の半分は (a0 ⊗ b0) ⊕ (a1 ⊗ b1 ⊗ (F / 2)) になる。それぞれは半分のビット数の積なので、再帰で求まる。

コインを裏返すゲームの積のように、2 つのゲームを縦と横に組み合わせたゲームの Grundy 数は、ニムの積になる。

## 疑似コード
base|a と b のどちらかが 1 以下なら、普通の積を返す
split|F = いまのビット数の半分の所。a = a1 F ⊕ a0、b = b1 F ⊕ b0 と分ける
low|  下どうしの積 x = a0 ⊗ b0 を求める
high|  上どうしの積 y = a1 ⊗ b1 を求める
cross|  z = (a1 ⊕ a0) ⊗ (b1 ⊕ b0) を求める
half|  w = y ⊗ (F / 2) を求める
join|  上の半分 = z ⊕ x、下の半分 = x ⊕ w

## 用語
mex: 集合に入っていない最小の非負整数。
⊕: XOR。ニムの和。
体: 足し算、引き算、掛け算、0 以外での割り算ができる数の集まり。

## 凡例
node active: いま計算する積
node done: 求まった積
node range: 待っている積

## 問題
- [Library Checker - Nim Product (F_2^64)](https://judge.yosupo.jp/problem/nim_product_64) そのまま解ける
- [ABC274 Ex - XOR Sum of Arrays](https://atcoder.jp/contests/abc274/tasks/abc274_h) ニムの積を使ったハッシュで、列の等しさを調べる

## 実装
Input text: one line "a b" (0 <= a, b <= 255). Write the parser yourself with Viz.fail: 「a b」を 1 行に書いてください (どちらも 0〜255). parse returns { a, b }. inputHelp: 「a b」を 1 行に (どちらも 0〜255)。
Presets: 基本の例 (6 11); F どうし (4 4); 8 ビット (25 18); 小さい数 (3 2).
Random: a, b random 2..15 (with probability 1/4 one of them random 16..255).
Recursion mul(a, b): if a <= 1 or b <= 1 return a * b. F = the largest of 16, 4, 2 with F <= max(a, b) (so the halves have 4, 2 or 1 bits), a1 = a / F floor, a0 = a mod F, and so on; x = mul(a0, b0), y = mul(a1, b1), z = mul(a1 ^ a0, b1 ^ b0), w = mul(y, F / 2); the result is ((z ^ x) * F) | (x ^ w) — w and x are smaller than F.
Views: tree 'ニムの積の再帰' (nodes are added when a call starts, in call order; label `${a}⊗${b}`, and `${a}⊗${b}=${value}` when it is finished; the current call 'active', the calls waiting above it 'range', finished calls 'done'); table 'いまの積' (head ['a', 'b', 'F', 'a1', 'a0', 'b1', 'b0', 'x', 'y', 'z', 'w', '値'], one row per call on the stack from the outside to the inside, named `深さ ${d}`; values not known yet null; after the last step the finished outermost call stays in the table).
Steps: per call that is not a base case: at [split] `${a}⊗${b}: F = ${F} で、${a} = ${a1}×${F} ⊕ ${a0}、${b} = ${b1}×${F} ⊕ ${b0}。`; then for each of x, y, z, w the steps of the inner call; a base case call has one step with the key of its role (low / high / cross / half) and base: at [base, low] `${a}⊗${b} は普通の積で ${value}。`; when all four are known: at [join] `上の半分は ${z}⊕${x} = ${z ^ x}、下の半分は ${x}⊕${w} = ${x ^ w}。値は ${value}。`. The split step of an inner call has the keys [split, its role]. If the first call is a base case: at [base].
Result: the product a ⊗ b.

## 愚直解
input: { a, b }. Build the table by the definition with the mex over all pairs (a' < a, b' < b) of t[a'][b] ^ t[a][b'] ^ t[a'][b'] when a <= 31 and b <= 31. For larger values return the product with the rules only: split a and b into their single bits, multiply the powers of two 2^i ⊗ 2^j with the Fermat rules (write 2^i as the product of the Fermat 2-powers 2, 4, 16 chosen by the bits of i; different Fermat powers multiply as usual; F ⊗ F = F ^ (F / 2)) recursively, and XOR the results. Result: the number.
