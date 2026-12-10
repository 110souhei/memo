# Zobrist Hash

コード: [`Misc/zobrist-hash.hpp`](../../Misc/zobrist-hash.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ABC250 E - Prefix Equality](https://atcoder.jp/contests/abc250/tasks/abc250_e) (`prefix_set`)
- [ ] [ABC367 F - Rearrange Query](https://atcoder.jp/contests/abc367/tasks/abc367_f) (`prefix_multiset`)

## 説明

値ごとにランダムな 64bit 整数を割り当て、集合や多重集合のハッシュを作る。2 つの集合 (多重集合) が等しいかを、ハッシュの比較で O(1) で判定できる。

- 集合: 要素の乱数の XOR。同じ値を何回入れても 1 回分になるよう、初めて出たときだけ XOR する。
- 多重集合: 要素の乱数の和 (mod 2^64)。引き算ができるので、累積和で区間の多重集合を比べられる。

典型的な使い方:

- 2 つの数列の接頭辞 A[0, i) と B[0, j) が、値の集合として一致するか (`prefix_set`)。
- 区間 A[l1, r1) と B[l2, r2) が、並べ替えで一致するか (`prefix_multiset`)。

## 使い方

- `ZobristHash zh;`: 作る。A と B を比べるときは、同じ `zh` を使う (値の割り当てを共有するため)。
- `zh(x)`: 値 x に割り当てた乱数 (`unsigned long long`)。初めての値なら新しく割り当てる。O(log V)。V は割り当て済みの値の数
- `zh.prefix_set(a)`: `h[i]` = a[0, i) の値の集合のハッシュ (長さ |a|+1)。O(N log N)
- `zh.prefix_multiset(a)`: `h[i]` = a[0, i) の多重集合のハッシュ (長さ |a|+1)。区間 [l, r) は `h[r] - h[l]`。O(N log V)

自分でハッシュを組み立てるときは `zh(x)` を XOR したり足したりすればよい (例: 集合に x を追加・削除 → `h ^= zh(x)`)。

## 注意

- 確率的な判定。異なる集合のハッシュが一致する確率は 1 回の比較で約 2^-64。
- 乱数のシードは実行ごとに変わる (同じ入力でもハッシュ値は毎回違う。答えは変わらない)。
- 値の割り当ては `map` なので 1 回 O(log V)。値が 0..N-1 に収まるなら、`vector` に置き換えると速い。

## テスト

[`test/zobrist-hash/`](../../test/zobrist-hash/) にジェネレータ・解答・愚直解がある。
