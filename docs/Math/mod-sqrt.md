# mod p の平方根 (Tonelli-Shanks)

コード: [`Math/mod-sqrt.hpp`](../../Math/mod-sqrt.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Sqrt Mod](https://judge.yosupo.jp/problem/sqrt_mod) (そのまま)

## 説明

素数 p について、x^2 ≡ a (mod p) となる x を Tonelli-Shanks 法で求める。p - 1 = q × 2^s として、O(log p + s^2) 回の乗算。オイラーの規準 a^((p-1)/2) ≡ 1 で解があるかを判定する。

## 使い方

- `mod_sqrt(a, p)`: x^2 ≡ a (mod p) となる x のうち小さいほう (もう一方は p - x)。なければ -1。a は負や p 以上でもよい

## 注意

- p は素数であること (合成数では正しく動かない)。
- 乗算は `__int128` を通すので、p は 10^18 程度まで使える。
- 平方非剰余は 2 から順に探す。
- p = 998244353 で 10^5 回 0.24 秒 (手元)。

## テスト

[`test/mod-sqrt/`](../../test/mod-sqrt/) にジェネレータ・解答・愚直解がある。愚直解は x = 0 から順に試す。p = 2 と、p - 1 が 2 で何度も割れる素数 (257, 769 など) を含む。
