# Berlekamp-Massey 法・線形漸化式の第 N 項

コード: [`Math/berlekamp-massey.hpp`](../../Math/berlekamp-massey.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Find Linear Recurrence](https://judge.yosupo.jp/problem/find_linear_recurrence) (`berlekamp_massey`)
- [ ] [TDPC T - フィボナッチ](https://atcoder.jp/contests/tdpc/tasks/tdpc_fibonacci) (`linear_recurrence_nth`。K <= 1000 なので O(K^2 log N) で間に合う)

## 説明

数列の先頭 N 項から、それを満たす最短の線形漸化式を O(N^2) で求める (Berlekamp-Massey 法)。漸化式の長さが L なら、先頭 2L 項あれば漸化式は一意に決まる。DP の値を数十〜数百項計算して漸化式を見つけ、第 10^18 項などを求めるのに使う。

第 n 項は、x^n を特性多項式で割った余りを繰り返し二乗法で求め、初項との内積をとる (Kitamasa 法、O(L^2 log n))。

## 使い方

型 `T` は体 (modint など。`+ - * /`, `+= -=`, 単項 `-`, `==`)。

- `berlekamp_massey(a)`: a[i] = Σ_{j=1}^{L} c[j-1] a[i-j] (L <= i < N) を満たす最短の c (長さ L)。O(N^2)
- `linear_recurrence_nth(a, c, n)`: 上の形の漸化式 c と先頭 L 項以上の a で決まる数列の第 n 項 (0 始まり)。n < a のサイズなら a[n]。O(L^2 log n)

```cpp
vector<mint> a = dp の先頭 2L 項以上;
auto c = berlekamp_massey(a);
mint ans = linear_recurrence_nth(a, c, n);
```

## 注意

- 先頭の項が少なすぎると、本当の漸化式より短い (間違った) ものが返る。想定される長さの 2 倍より多めに項を渡す。
- L が 10^4 を超えるような第 n 項は、FPS の Bostan-Mori (`nth_term`) のほうが速い。
- 手元で、N = 10^4 の `berlekamp_massey` が 0.11 秒、L = 1000、n = 10^18 の `linear_recurrence_nth` が 0.11 秒 (mod 998244353)。

## テスト

[`test/berlekamp-massey/`](../../test/berlekamp-massey/) にジェネレータ・解答・愚直解がある。mod 3 の短い数列で、最短の漸化式の長さを、係数を全通り試す愚直解と比べる。解答側では、返した係数が漸化式になっているかを確かめる。第 n 項は mod 998244353 で、順に計算する愚直解と比べる。漸化式の数列から `berlekamp_massey` で戻した係数で、先の項が一致するかも確かめる。L = 0 や空の数列を含む。
