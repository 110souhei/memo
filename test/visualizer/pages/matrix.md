title: 行列累乗
lead: 漸化式を行列の掛け算で表すと、N 回分の計算が 2 乗のくり返しで O(log N) 回にまとまる。
source: Math/matrix.hpp
complexity: O(K^3 log N) (K は行列の大きさ)

## 定義
K × K の正方行列 A と 0 以上の整数 N について、A を N 回掛けた A^N を求める。

行列の掛け算は結合法則を満たすので、A^N は A, A^2, A^4, A^8, … のうち、N の 2 進数で 1 が立っているところだけを掛けたものになる。A^(2k) は A^k を 2 乗すれば求まるので、掛け算は log N 回程度で済む。

フィボナッチ数のような漸化式は「いまの状態のベクトルに決まった行列を掛けると、次の状態になる」と書けるので、N 項目が行列累乗で求まる。グラフの隣接行列 A では、A^N の (i, j) 成分が、i から j への長さ N の歩き方の数になる。

## 疑似コード
init|R = 単位行列、B = A、n = N
bit|n > 0 の間: n の一番下のビットを見る
mul|  1 なら R ← R × B
sq|  B ← B × B とし、n を 2 で割る (切り捨て)
end|R が A^N

## 用語
単位行列: 対角成分だけが 1 の行列。掛けても相手を変えない。

## 凡例
cell active: いま計算した行列
cell range: 掛け算に使う行列
cell cur: いま見ているビット

## 問題
- [Library Checker - Pow of Matrix](https://judge.yosupo.jp/problem/pow_of_matrix) そのまま解ける
- [EDPC R - Walk](https://atcoder.jp/contests/dp/tasks/dp_r) 長さ K の歩き方の数
- [ABC009 D - 漸化式](https://atcoder.jp/contests/abc009/tasks/abc009_4) 足し算と掛け算を、XOR と AND に置き換えた行列累乗

## 実装
All numbers are modulo 998244353. Input text: the first line is "K N" (1 <= K <= 4, 0 <= N <= 1000), then K lines with K integers 0..9. Write the parser yourself with Viz.fail: 1 行目に「K N」を書いてください (K は 1〜4、N は 0〜1000) / 行列を ${K} 行、${K} 列で書いてください (値は 0〜9). parse returns { N, a: K x K numbers }. inputHelp: 1 行目に「K N」(K は 4 まで、N は 1000 まで)、続けて K × K の行列 (値は 0〜9)。998244353 で割った余りで計算する。
Presets: フィボナッチ (2 13 / 1 1 / 1 0); 長さ 6 の歩き方の数 (4 6 / 0 1 1 0 / 1 0 1 1 / 1 1 0 1 / 0 1 1 0); 3 項間の漸化式 (3 20 / 1 1 1 / 1 0 0 / 0 1 0).
Random: K random 2..3, N random 5..60, entries random 0..3.
Use BigInt or split multiplication so that the products of two numbers below 998244353 are exact.
Views: table 'R' and table 'B' (K x K, head 0..K-1; the matrix computed in this step 'active' in all cells; in the mul step B is 'range'); table 'N の 2 進数' (head = the weights 2^i from the highest bit to 1, one row with the bits; for N = 0 one cell 0; the bit examined in this round 'cur', it stays 'cur' for the mul and sq steps of the round); list '掛けたもの' (items `A^${2^i}` for every multiplied power).
Steps: first at [init] `R を単位行列、B を A とする。N = ${N} は 2 進数で ${binary}。`; per round: if the bit is 1 at [bit, mul] `2^${i} の位は 1。R に B = A^${2^i} を掛ける。`, otherwise at [bit] `2^${i} の位は 0。R はそのまま。`; then, if there is a further bit, at [sq] `B を 2 乗して A^${2^(i+1)} にする。`; last at [end] `R = A^${N} が求まった。`
Result: the matrix A^N.

## 愚直解
input: { N, a }. Multiply the identity matrix by a N times with exact BigInt arithmetic modulo 998244353. Result: the matrix as an array of rows of Numbers.
