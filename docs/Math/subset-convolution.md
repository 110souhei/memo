# 部分集合畳み込み (Subset Convolution)

コード: [`Math/subset-convolution.hpp`](../../Math/subset-convolution.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Subset Convolution](https://judge.yosupo.jp/problem/subset_convolution) (そのまま呼ぶ)

## 説明

長さ 2^n の列 f, g から、h[S] = Σ_{T ⊆ S} f[T] g[S \ T] を mod 998244353 で求める。素直にやると O(3^n)。

「T と S \ T が交わらない」は「popcount(T) + popcount(S \ T) = popcount(S)」と言い換えられるので、要素を popcount (ランク) ごとに分けてゼータ変換し、各 S でランクについての多項式の積をとり、メビウス変換で戻して h[S] のランク popcount(S) の係数を取り出す。O(2^n n^2)、メモリは 2 × 2^n × (n + 1) 個の 32 bit 整数 (n = 20 で約 176 MB)。

## 使い方

```cpp
vector<ll> f(1 << n), g(1 << n);   // 値は [0, mod)
vector<ll> h = subset_convolution(f, g);
```

- 長さは 2 のべき乗で、f と g は同じ長さ
- 剰余は prelude の `mod` (998244353)

## 注意

- 積は全てのランク k について計算する。k = popcount(S) だけを計算すると、メビウス変換で他の S の値が混ざらず答えが合わない
- n = 20 で手元 1.5 秒程度。メモリが多いので、n がもっと大きいときは使えない

## テスト

`test/subset-convolution/`: n = 0〜6、値は 0〜10 / mod 近く (積のあふれを見る) / 一様乱数を混ぜ、部分集合を全部たどる O(3^n) の愚直解と比べる。`gen <seed> big` は n = 20。
