# 完備辞書 (rank / select)

コード: [`DataStructure/bit-vector.hpp`](../../DataStructure/bit-vector.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定はローカル LLM の推測 (Library Checker にある問題のうち、問題文を読ませて解けると判断したもの)。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

ビット列を 64bit 単位で圧縮して表現するデータ構造である。  
`set` で 1 へ設定したあと `build` を呼び、`rank1`, `rank0`, `select1`, `select0` が高速に実行できる。  
`rank1(r)` は `[0, r)` の 1 の個数を返し、`select1(k)` は k‑番目（0‑index）の 1 の位置を返す。  
計算量は `rank` O(1) で、`select` は O(log N) で実行される。  

## 使い方

- `BitVector(int n)`: ビット数 `n` で初期化する。 `n` は 0‑index で扱う。O(1)
- `void set(int i)`: 位置 `i` を 1 に設定する。 `build` 前に呼ぶ。O(1)
- `void build()`: `set` で設定したビットから内部構造を作成する。O(N/64)
- `bool get(int i) const`: 位置 `i` のビットを取得する。O(1)
- `int rank1(int r) const`: `[0, r)` の 1 の個数。O(1)
- `int rank0(int r) const`: `[0, r)` の 0 の個数。O(1)
- `int select1(int k) const`: k‑番目（0‑index）の 1 の位置。存在しなければ `-1`。O(log N)
- `int select0(int k) const`: k‑番目（0‑index）の 0 の位置。存在しなければ `-1`。O(log N)

## 注意

- `set` は `build` の前に必ず呼ぶ。`build` 後に `set` を呼んでも内部状態は更新されない。  
- `rank` の引数 `r` は `0 ≤ r ≤ n` とする。  
- `select` の引数 `k` は 0‑index。`k < 0`、あるいは 1/0 の個数を超える値は `-1` を返す。  
- 速度: 手元で `N = 10^7` bits, `10^6` queries の最大ケース (`gen 1 big`) が 1.91 秒 (sol.cpp 全体)。

## テスト

[`test/bit-vector/`](../../test/bit-vector/) にジェネレータ・解答・愚直解がある。  
愚直解は `vector<bool>` を使い、各クエリを直接計算している。  
`gen` はビット数 `n`、クエリ数 `q`、1 の数 `k`、1 の位置リスト、そして `q` 行のクエリを出力し、端のケースとして `k = 0` と `k = n` を含む。
