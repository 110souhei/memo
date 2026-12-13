# 整数の多重集合 (Fenwick Tree)

コード: [`DataStructure/fenwick-multiset.hpp`](../../DataStructure/fenwick-multiset.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明
整数 `0 .. n-1` を要素とする多重集合を Fenwick 木で管理する。  
挿入、削除、個数照会、順位照会、k 番目の小さい値照会、およびサイズ取得を `O(log n)` で行う。  
計算量は全操作で `O((N+Q) log n)`。  

## 使い方

- `FenwickMultiset(int n)`: 要素範囲 `[0, n)` の Fenwick 多重集合を構築する。O(1)
- `void insert(int x, long long c = 1)`: 要素 `x` を `c` 個挿入する。`c <= 0` なら何もしない。O(log n)
- `bool erase(int x)`: 要素 `x` を 1 個削除する。存在すれば `true`、そうでなければ `false`。O(log n)
- `long long count(int x) const`: 要素 `x` の個数を返す。O(log n)
- `long long rank(int x) const`: 要素 `x` より小さい総数を返す。O(log n)
- `int kth(long long k) const`: 0‑indexed k‑番目に小さい値を返す。範囲外なら `-1`。O(log n)
- `long long size() const`: 全体の要素数を返す。O(1)

## 注意

- `0 <= x < n` が前提。範囲外の `x` に対しては 0 もしくは `false` を返す。
- 要素数は `long long` で管理。 `n` は `int` で表せる範囲に限定。
- `kth` は二分探索で実装しているため、最大パワー 2 以内で計算。
- 速度: 手元で `N = 10^6` values, `10^6` operations の最大ケース (`gen 1 big`) が 0.19 秒 (sol.cpp 全体)。

## テスト

[`test/fenwick-multiset/`](../../test/fenwick-multiset/) にジェネレータ・解答・愚直解がある。  
愚直解は `std::multiset` で全操作を実装し、線形走査で答えを求める。  
`gen` は端ケース（最大値・最小値・ランダム `k`）を含むテストを生成する。
