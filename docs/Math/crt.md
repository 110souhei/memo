# 中国剰余定理 (CRT)

コード: [`Math/crt.hpp`](../../Math/crt.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ABC193 E - Oversleeping](https://atcoder.jp/contests/abc193/tasks/abc193_e)
- [ ] [ABC186 E - Throne](https://atcoder.jp/contests/abc186/tasks/abc186_e) (`ext_gcd` で一次合同式を解く)
- [ ] [yukicoder No.187 中華風 (Hard)](https://yukicoder.me/problems/no/187)

## 説明

連立合同式 x ≡ r_1 (mod m_1), ..., x ≡ r_k (mod m_k) を解く。法どうしは互いに素でなくてよく、解がないことも判定できる。

解があるとき、解全体は x ≡ y (mod z) (z は m_1, ..., m_k の最小公倍数) の形になるので、その (y, z) を返す。

## 使い方

- `crt(r, m)`: `vector<ll> r, m` (同じ長さ) を受け取り、`{y, z}` を返す。0 <= y < z。解がなければ `{0, -1}`。k = 0 なら `{0, 1}`。O(k log max m)
  - r は負でも法以上でもよい (中で mod を取る)。
- `ext_gcd(a, b, x, y)`: a x + b y = gcd(a, b) となる (x, y) を 1 組求め、gcd(a, b) を返す。a, b >= 0。O(log max(a, b))

## 注意

- m[i] >= 1 であること。
- 最小公倍数 z が long long に収まること (約 9.2 * 10^18 まで)。途中の掛け算は `__int128` で計算しているので、z が収まればオーバーフローしない。
- `ext_gcd` は再帰だが、深さは O(log) なので問題ない。

## テスト

[`test/crt/`](../../test/crt/) にジェネレータ・解答・愚直解がある。愚直解は候補を全部試すので、小さい法と「大きい法 1 つ + 小さい法」の組み合わせで比べている。法が 10^9 規模どうしのケースは `sol.cpp` の中で答えを直接確かめている。
