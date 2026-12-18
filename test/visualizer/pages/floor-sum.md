title: floor sum
lead: Σ floor((a i + b) / m) を、a と b を m で割った余りに減らしては、縦と横を入れ替える、をくり返して O(log) で求める。
source: Math/floor-sum.hpp
complexity: O(log m)

## 定義
Σ_{i=0}^{n-1} floor((a i + b) / m) を求める。これは直線 y = (a x + b) / m の下にある格子点 (x = 0, ..., n - 1、y ≥ 1) の個数でもある。

a ≥ m なら、floor(a/m) × i の部分は和の公式でまとめて足せるので、a を a mod m に減らせる。b ≥ m も同じで、b を b mod m に減らせる。a, b < m になったら、格子点を数える向きを縦と横で入れ替えると、同じ形で (n, m, a, b) が小さい別の和になる。y_max = a n + b とすると、新しい和は n' = floor(y_max / m), m' = a, a' = m, b' = y_max mod m である。m と a がユークリッドの互除法のように小さくなるので、O(log m) 回で終わる。

## 疑似コード
amod|a ≥ m なら: 答え += floor(a / m) × n(n - 1)/2, a ← a mod m
bmod|b ≥ m なら: 答え += floor(b / m) × n, b ← b mod m
stop|y_max ← a n + b。y_max < m なら終わり
swap|n ← floor(y_max / m), b ← y_max mod m, m と a を入れ替えて続ける

## 用語
格子点: x 座標も y 座標も整数の点。

## 凡例
cell cur: いまの値
bar done: 元の和の各項

## 問題
- [ACL Practice C - Floor Sum](https://atcoder.jp/contests/practice2/tasks/practice2_c) このページと同じ和
- [Library Checker - Sum of Floor of Linear](https://judge.yosupo.jp/problem/sum_of_floor_of_linear) このページと同じ和

## 実装
Input: Viz.parseArray(text, { min: 4, max: 4, lo: 0, hi: 20 }) = [n, m, a, b]; check 1 <= n <= 12, 1 <= m <= 12 else Viz.fail('n と m は 1〜12、a と b は 0〜20 にしてください'). parse returns { n, m, a, b }. inputHelp: 「n m a b」を 1 行に書く (Σ_{i=0}^{n-1} floor((a i + b) / m) を求める。n, m は 1〜12、a, b は 0〜20)。
Presets: 基本の例 (8 5 3 2); a が大きい (6 4 9 1); 入れ替えが何回も (12 7 5 3).
Random: n 4..12, m 2..12, a 0..20, b 0..20.
Views: main table '変数の移り変わり' (head = 0, 1, 2, ... (one column per step so far); rows n, m, a, b, 答え; the newest column 'cur'); bars '元の和の各項 floor((a i + b) / m)' (for the original n, m, a, b: one bar per i with v = floor((a i + b) / m), label = i, state 'done'; constant in every step).
Steps: first at [] `Σ_{i=0}^{${n - 1}} floor((${a} i + ${b}) / ${m}) を求める。答えは 0 から。`; when a >= m at [amod] `a = ${a} ≥ m = ${m}: ${q} × ${n}(${n} - 1)/2 = ${add} を足し、a = ${a % m} にする。答えは ${ans}。`; when b >= m at [bmod] `b = ${b} ≥ m = ${m}: ${q} × ${n} = ${add} を足し、b = ${b % m} にする。答えは ${ans}。`; at [stop] `y_max = ${a} × ${n} + ${b} = ${y} < m = ${m} なので終わり。答えは ${ans}。` or at [swap] `y_max = ${a} × ${n} + ${b} = ${y}。n = ${n'}、b = ${b'} とし、m と a を入れ替えて m = ${m'}、a = ${a'}。`
Result: the sum.

## 愚直解
input: { n, m, a, b }. Sum floor((a i + b) / m) for i = 0..n-1 directly. Result: the sum.
