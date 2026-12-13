# 区間内の値の出現回数 (Static Range Frequency)

コード: [`DataStructure/static-range-frequency.hpp`](../../DataStructure/static-range-frequency.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Static Range Frequency](https://judge.yosupo.jp/problem/static_range_frequency) (RangeFrequencyクラスを使って、count(l,r,x)で[l,r)区間内のxの出現回数を取得する。)

## 説明

静的配列に対して `a[i] == x` となる要素の数を `[l, r)` の区間で高速に求めることができる。  
内部では `(value, index)` のペアを値でソートし、二分探索で対象値の領域を決定したあと、インデックスでさらに範囲検索を行う。  
計算量は `count` 関数で `O(log N)`、構築は `O(N log N)` である。

## 使い方

- `RangeFrequency<T>(const vector<T>& a)`: 配列 `a` で構築する。`O(N log N)`
- `int count(int l, int r, T x) const`: 区間 `[l, r)` で `a[i] == x` となる個数を返す。`l, r` は 0-indexed で半開区間。`O(log N)`

## 注意

- `a[i]` は任意の型 `T` で構いないが、`operator<` が定義されている必要がある。
- `l < r` でない場合は 0 を返す。
- `l`, `r` は配列長 `a.size()` を超えない値を前提とする。
- 速度: 手元で `N = Q = 5 × 10^5`、`values` が `10^9` までの最大ケース (`gen 1 big`) が `0.38 秒`（`sol.cpp` 全体）である。

## テスト

[`test/static-range-frequency/`](../../test/static-range-frequency/) にジェネレータ・解答・愚直解がある。  
愚直解は各クエリを `O(N)` で処理し、`count(l,r,x)` の値を出力する。  
`gen` は端点を含むケース（`l = r`, `l = 0`, `r = n` など）を含む。
