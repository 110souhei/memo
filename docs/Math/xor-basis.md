# XOR 基底 (GF(2) 上の線形基底)

コード: [`Math/xor-basis.hpp`](../../Math/xor-basis.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ABC141 F - Xor Sum 3](https://atcoder.jp/contests/abc141/tasks/abc141_f) (全体の xor のビットが立っている桁を消してから `max_xor`)
- [ ] [ABC283 G - Partial Xor Enumeration](https://atcoder.jp/contests/abc283/tasks/abc283_g) (`kth`)

## 説明

整数をいくつか追加し、それらの部分集合の xor で作れる値の集合 (GF(2) 上の線形空間) を扱う。作れるかの判定、作れる値の最大・最小・k 番目を求める。

## 使い方

- `XorBasis<B> xb`: 値は 0 以上 2^B 未満 (B <= 64、既定 60)。
- `xb.insert(x)`: x を足す。基底が増えた (今までの値で x を作れなかった) なら true。O(B)
- `xb.contains(x)`: x を作れるか。O(B)
- `xb.max_xor(x = 0)` / `xb.min_xor(x = 0)`: 作れる値 y についての (x xor y) の最大値 / 最小値。O(B)
- `xb.kth(k)`: 作れる値 (0 を含めて 2^rank 個) を小さい順に並べた k 番目 (0-indexed)。k < 2^rank。O(B^2)
- `xb.rank`: 基底の本数。作れる値は 2^rank 個。
- `xb.merge(o)`: 別の基底 o の値もまとめて足す。O(B^2)

## 注意

- 何も足していなくても 0 は作れる扱い (空集合の xor)。空でない部分集合に限るときは、0 が作れるかを別に数える。
- `kth` は毎回基底を簡約し直すので、何度も呼ぶならその外で簡約した結果を持つほうがよい。

## テスト

[`test/xor-basis/`](../../test/xor-basis/) にジェネレータ・解答・愚直解がある。愚直解は作れる値を全部 set で持つ。merge は、値を 2 つの基底に分けて入れてからまとめたものの rank で確かめる。
