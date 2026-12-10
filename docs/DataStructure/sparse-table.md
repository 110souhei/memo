# Sparse Table

コード: [`DataStructure/sparse-table.hpp`](../../DataStructure/sparse-table.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker: Static RMQ](https://judge.yosupo.jp/problem/staticrmq)
- [ ] [ABC189 C - Mandarin Orange](https://atcoder.jp/contests/abc189/tasks/abc189_c) (区間 min を O(1) で引いて全区間を試す)

## 説明

更新のない列で、区間の min / max / gcd などを O(1) で求める。前計算は O(N log N)。

使える演算は結合的で冪等 (f(x, x) = x) なもの。min, max, gcd, and, or など。和には使えない。

## 使い方

- `SparseTable st(v, f)`: `vector<T> v` と二項演算 f (ラムダでよい) から作る。O(N log N)
- `st.query(l, r)`: 半開区間 [l, r) の f の値。l < r であること。O(1)

```cpp
SparseTable st(a, [](ll x, ll y) { return min(x, y); });
ll m = st.query(l, r);
```

## 注意

- 空区間 (l == r) は渡さない (単位元を持たないため)。
- メモリは N log N 個の T。

## テスト

[`test/sparse-table/`](../../test/sparse-table/) にジェネレータ・解答・愚直解がある。min, max, gcd を区間を直接なめた結果と比べる。
