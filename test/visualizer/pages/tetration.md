title: べき乗の塔 (テトレーション)
lead: a^(a^(a^…)) を m で割った余りを、オイラーの定理で指数を小さくしながら求める。
source: Math/tetration.hpp
complexity: O(√m log m)

## 定義
a を b 段重ねたべき乗の塔 a^(a^(…^a)) を、m で割った余りを求める。塔の値そのものは、すぐに宇宙の原子の数を超える。

a と m が互いに素なら、オイラーの定理 a^φ(m) ≡ 1 (mod m) から、指数は φ(m) で割った余りに取り替えてよい。互いに素でないときも、指数 e が φ(m) 以上なら、a^e ≡ a^((e mod φ(m)) + φ(m)) (mod m) が成り立つ。

そこで「m で割った余りを求めるには、1 段上を φ(m) で割った余りがわかればよい」と考えて、法を m, φ(m), φ(φ(m)), … と取り替えながら上の段へ進む。φ を 2 回取ると必ず半分以下になるので、約 2 log m 回で法が 1 になり、そこで止まる。

計算では「値が法以上になったら、余りに法を足しておく」という約束にすると、指数が φ(m) 以上だったかどうかを、別に覚えなくて済む。

## 疑似コード
chain|法の列 m, φ(m), φ(φ(m)), … を、1 になるか b 段になるまで作る
top|一番上の段から下へ、指数 e = 1 で始める
pow|  その段の法 M で a^e を求める。途中の積が M 以上なら (余り) + M とする
down|  その値を、1 つ下の段の指数にする
end|一番下の段の値を m で割った余りが答え

## 用語
φ(m): 1〜m のうち、m と互いに素な整数の個数 (オイラー関数)。

## 凡例
cell active: いま計算する段
cell done: 計算が終わった段
cell range: 指数として使う値

## 問題
- [Library Checker - Tetration Mod](https://judge.yosupo.jp/problem/tetration_mod) そのまま解ける
- [ABC228 E - Integer Sequence Fair](https://atcoder.jp/contests/abc228/tasks/abc228_e) 指数の方を φ で割った余りにする
- [ARC113 B - A^B^C](https://atcoder.jp/contests/arc113/tasks/arc113_b) 3 段の塔の一番下の桁

## 実装
Input text: one line "a b m" (1 <= a <= 99, 1 <= b <= 9, 1 <= m <= 1000). Write the parser yourself with Viz.fail: 「a b m」を 1 行に書いてください (a は 1〜99、b は 1〜9、m は 1〜1000). parse returns { a, b, m }. inputHelp: 「a b m」を 1 行に (a は 1〜99、段の数 b は 1〜9、m は 1〜1000)。
Presets: 基本の例 (3 5 1000); 互いに素でない (6 4 72); 段が少ない (2 3 100); 大きな底 (97 9 999).
Random: a random 2..30, b random 2..9, m random 10..1000.
The chain: mods[0] = m, mods[i + 1] = phi(mods[i]); stop when mods has b entries or after a 1 was added. Evaluation from the last index down to 0: e = 1 at first; value(i) = a^e with the rule: after every multiplication, if the product x >= M then x = x mod M + M; the start value 1 follows the same rule for M = 1 (1 mod 1 + 1 = 1). e = value(i) for the next lower index.
Views: table '段' (head ['法 M', '指数 e', 'a^e の値'], one row per entry of the chain from the bottom of the tower to the top named `${i + 1} 段目`; 指数 and 値 null until they are known; rows are added in the chain steps; the row computed in this step 'active', finished rows 'done'; in a down step the value of the upper row and the exponent of the lower row 'range'); list 'べき乗の計算' (in a pow step: for e <= 12 the values after each of the e multiplications, for larger e the values after each squaring-or-multiply step of the binary method; empty otherwise).
Steps: at [chain] per entry of the chain: the first `一番下の段の法は ${m}。`, then `φ(${M}) = ${phi}。1 段上の法は ${phi}。`; then at [top] `${k} 段目で止める。そこから上は、値によらず答えが変わらない。` if the chain is shorter than b or ends with 1, otherwise `一番上は ${k} 段目。指数は 1 とする。`; per index from the last to 0: at [pow] `${i + 1} 段目: ${a}^${e} を法 ${M} で計算して ${value}。` and, if i > 0, at [down] `${value} を ${i} 段目の指数にする。`; last at [end] `${value} を ${m} で割った余りは ${ans}。`
Result: ans = value(0) mod m.

## 愚直解
input: { a, b, m }. Compute with exact reasoning: function tower(h) returns the exact value of the tower of height h as a BigInt if it is at most 10^6, otherwise null (too large). f(h, M) = the tower of height h modulo M: if tower(h) is known, take the remainder; otherwise find by simulation the sequence a^0, a^1, a^2, ... modulo M, its tail length s and its period c (first repeated value); the exponent E = the tower of height h - 1; if tower(h - 1) is known and smaller than s, use a^E directly; otherwise the exponent is s + ((E - s) mod c) with E mod c = f(h - 1, c). Result: f(b, m) as a Number.
