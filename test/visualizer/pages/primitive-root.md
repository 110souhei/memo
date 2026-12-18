title: 原始根
lead: g をかけ続けると 1〜p−1 を全部通る数を探す。p − 1 の素因数ごとに 1 回ずつべき乗を計算するだけで確かめられる。
source: Math/primitive-root.hpp
complexity: p − 1 の素因数分解 + 候補 1 つあたり O(log^2 p)

## 定義
素数 p について、1 から始めて g を何回もかけて p で割った余りをとっていくと、いつか 1 に戻る。戻るまでの回数を g の位数という。位数が p − 1 で、1, 2, ..., p − 1 を全部通るものを、p の原始根という。原始根は必ずある。

位数は必ず p − 1 の約数になる。だから、位数が p − 1 より小さければ、p − 1 の素因数 q のどれかについて、位数は (p − 1) / q の約数になり、g^((p − 1) / q) ≡ 1 となる。逆に、全部の素因数 q で 1 にならなければ、位数はちょうど p − 1 である。

原始根は割合が多いので、g = 2, 3, ... の順 (または乱数) に試せばすぐ見つかる。原始根があると、0 以外の数を g^k の形で表せるので、かけ算が指数の足し算になる。数論変換でも使う。

## 疑似コード
factor|p − 1 を素因数分解する
cand|g = 2, 3, ... の順に試す:
test|  素因数 q ごとに: g^((p − 1) / q) mod p が 1 なら、g は原始根ではない
ok|  どれも 1 でなければ、g が原始根
end|g のべき乗は、1〜p−1 を全部 1 回ずつ通る

## 用語
位数: g^k ≡ 1 (mod p) となる最小の正の k。

## 凡例
node done: g のべき乗で通る数
node cur: 1 (始まり)
node active: いま確かめている g^((p − 1) / q)
edge use: g をかける矢印
cell active: いまの値
cell off: 1 になった (原始根ではない)

## 問題
- [Library Checker - Primitive Root](https://judge.yosupo.jp/problem/primitive_root) そのまま解ける (p が大きいので、素因数分解は Pollard のロー法で行う)
- [ABC335 G - Discrete Logarithm Problems](https://atcoder.jp/contests/abc335/tasks/abc335_g) 全部の数の位数を求め、約数の関係になる組を数える
- [ABC212 G - Power Pair](https://atcoder.jp/contests/abc212/tasks/abc212_g) 数を g のべき乗で表し、位数ごとに数える

## 実装
Input text: one prime p (3..23). Write the parser yourself with Viz.fail('3〜23 の素数を 1 つ書いてください'). parse returns the number p. inputHelp: 3〜23 の素数 p を 1 つ。
Presets: 基本の例 (7); 何回も外れる (23); p = 17 (17); p = 13 (13).
Random: a random prime from 3, 5, 7, 11, 13, 17, 19, 23.
The candidates start with g = 2.
Views: graph 'かけ算の道' (directed; p - 1 nodes, node index x - 1, label = x; no pos (the circle layout is used); edges: for the current candidate g the path 1 → g → g^2 → ... until it returns to 1 (as many edges as the order of g), all 'use'; no edges before the first candidate; nodes: the numbers on the path 'done', in a test step the value g^((p - 1) / q) mod p 'active' instead, node 1 always 'cur' (added)); table '判定' (head = `q = ${q} (${(p - 1) / q} 乗)` for every prime factor q of p - 1, one row per candidate so far named `g = ${g}`; null until tested; the value just computed 'active', values equal to 1 'off'); list '位数' (per finished candidate `${g}: ${order}`).
Steps: at [factor] `p − 1 = ${p - 1} の素因数は ${qs joined with ', '}。`; per candidate and per q at [cand, test] `${g}^${(p - 1) / q} mod ${p} = ${value}。` followed by `1 なので、${g} は原始根ではない。` if the value is 1 (then the remaining q are skipped and the next candidate starts) or `1 ではない。` otherwise; after all q passed at [ok] `${g} はどの素因数でも 1 にならないので、原始根。`; last at [end] `${g} のべき乗は ${powers g^0, g^1, ..., g^(p-2) mod p joined with ', '}。1〜${p - 1} が 1 回ずつ出る。`
Result: the smallest primitive root g >= 2.

## 愚直解
input: the number p (a prime, 3..23). For g = 2, 3, ...: multiply until the value is 1 again and count the steps; the first g that needs p - 1 steps is the answer. Result: g.
