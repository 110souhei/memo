# 原始根と位数

コード: [`Math/primitive-root.hpp`](../../Math/primitive-root.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Primitive Root](https://judge.yosupo.jp/problem/primitive_root) (`primitive_root(p)` そのまま)
- [ ] [ABC335 G - Discrete Logarithm Problems](https://atcoder.jp/contests/abc335/tasks/abc335_g) (`PrimitiveRoot` を 1 つ作って全員の位数を求め、A_j の位数が A_i の位数を割り切る組を数える)
- [ ] [ABC212 G - Power Pair](https://atcoder.jp/contests/abc212/tasks/abc212_g) (位数 d の元は φ(d) 個で、それぞれ d 個の y を作れる。`fs` から P - 1 の約数を列挙して φ(d) d を足し、(0, 0) の 1 を加える)

## 説明

素数 p について、次の 2 つを求める。

- x の位数: x^d ≡ 1 (mod p) となる最小の d >= 1。必ず p - 1 の約数になる
- 原始根: 位数が p - 1 の数 g。1 以上 p - 1 以下の数はすべて g^k の形で書けるので、掛け算を指数の足し算に直せる

p - 1 の素因数分解が要るので、Miller-Rabin と Pollard's rho を中に持っている。原始根は 1 から順に試し、p - 1 の素因数 q すべてで g^((p-1)/q) ≠ 1 となる最初の g を返す (最小の原始根)。

## 使い方

- `primitive_root(p)`: p の最小の原始根。p = 2 なら 1。素因数分解が期待 O(p^{1/4}) 程度
- `multiplicative_order(x, p)`: x の mod p での位数。x は負や p 以上でもよい。素因数分解は同じ

同じ p で何度も使うときは、素因数分解が 1 回で済む構造体を使う (ω は p - 1 の素因数の種類数)。

- `PrimitiveRoot pr(p)`: p - 1 を素因数分解する
- `pr.order(x)`: x の位数。O(ω log p)
- `pr.root()`: 最小の原始根。試す g 1 個につき O(ω log p)
- `pr.is_primitive_root(g)`: g が原始根か。O(ω log p)
- `pr.fs`: p - 1 の素因数分解 `{素数, 指数}` の列 (昇順)

## 注意

- p は素数であること (確かめない)。合成数の mod での位数には使えない。
- x が p の倍数だと位数がないので、`assert` で落ちる。
- 掛け算に `__int128` を使う。10^18 以下の p と 2^61 - 1 で確かめた。
- 中の関数は `namespace primitive_root_internal` に入れてあり、他のライブラリの `is_prime` や `factorize` とぶつからない。
- 手元で 10^18 近くの素数 100 個の原始根が 0.005 秒。p - 1 が 10^9 前後の素数 2 つを含む (分解しにくい) 100 個では 0.09 秒。
- 手元で同じ p (10^13 以下) の `order` 20 万回が 0.6 秒、ω = 11 のとき 1.4 秒。

## テスト

[`test/primitive-root/`](../../test/primitive-root/) にジェネレータ・解答・愚直解がある。

- p < 3000: 愚直解は x^d を順に計算して位数を求め、位数が p - 1 になる最小の g を探す。p = 2, 3、x = 1 や p - 1、負や p 以上の x を含む。
- 大きい p: 10^18 近くの素数 (p - 1 が 10^9 前後の素数 2 つ、2 の冪が多い、小さい素数が多い、など) と 998244353、2^61 - 1 など。愚直解では解けないので、`sol.cpp` の中で、ジェネレータが出した p - 1 の素因数分解を使って、原始根であること・最小であること・位数が正しいことを確かめる。
