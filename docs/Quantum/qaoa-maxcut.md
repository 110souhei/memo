# QAOA による MaxCut

コード: [`Quantum/qaoa-maxcut.py`](../../Quantum/qaoa-maxcut.py)

## 説明

MaxCut を解くための QAOA を p=1 で構築する。  
量子ビットの数は頂点数 `n` に等しい。  
回路はハダマード層、エッジごとの段階の CX- RZ- CX、最後に RX 層の 3 段で構成される。  
ゲート数は `n + 2|edges| + n` 未満で、基本ゲートのみ使用している。

## 使い方

- `qaoa_circuit(n, edges, gamma, beta)`:  
  量子回路を生成する。  
  返り値は `QuantumCircuit`。  
  引数：`n`（頂点数）、`edges`（タプルのリスト）、`gamma`、`beta`（実数）。  
  ビット番号は Qiskit のリトルエンディアン（0 が最下位）。

- `expected_cut(n, edges, gamma, beta)`:  
  与えられた回路で得られる状態の期待カットサイズを数値で返す。  
  返り値は実数。  
  確定的に計算するので、ビット数が増えると `O(2^n)` の計算量になる。

- `qaoa_grid(n, edges, k)`:  
  `gamma` を `π·i/k`、`beta` を `π·j/(2k)` の格子点で探索し、最良値を返す。  
  返り値は `(best_expected_cut, best_gamma, best_beta)` のタプル。  
  目安として `k` は 2〜5 の整数を使う。

## 注意

- 期待値は状態ベクトルを厳密にシミュレートするので、n = 10 などビット数が多いと時間が増える。  
- 直線的なグラフ構造や無辺グラフにも対応しているが、エッジが空の場合はすべての結合が 0。  
- 依存ライブラリは Python 3.12、numpy、Qiskit 2.x（高水準 API は使用していない）。  

## テスト

[`test/qaoa-maxcut/`](../../test/qaoa-maxcut/) にジェネレータ・解答・愚直解 (Python) がある。  
愚直解は全ビット状態を列挙し、`qaoa_circuit` で作られた状態ベクトルの確率を走査して期待値を計算する。  
`gen` で作られる入力は、頂点数、エッジリスト、パラメータ `gamma beta`、格子サイズ `k` を並べたもので、  
それぞれ `T` 個のテストケースが生成される。  
グリッド探索は `gamma` を `π·i/k`、`beta` を `π·j/(2k)` で検討し、  
閾値 `1e-9` で最良値を更新するロジックを使用している。
