# 横磁場イジング模型の Trotter 分解による時間発展

コード: [`Quantum/trotter-ising.py`](../../Quantum/trotter-ising.py)

## 説明

横場 Ising 連鎖の時間発展を 1 次元 Trotter 分割でシミュレートする。  
各ステップで、重ね合わせされた対称相互作用 `exp(iJdt Z_i Z_{i+1})` と横場 `exp(ihdt X_i)` をそれぞれ基本ゲートで実装する。  
量子ビット数は `n`、Trotter ステップ数は `steps`。  
全量子回路は `QuantumCircuit` で構築され、状態ベクトルは `Statevector` で取得される。

## 使い方

- `trotter_circuit(n, J, h, t, steps) -> QuantumCircuit`:  
  `n` 個の量子ビットを持つ回路を返す。  
  - `n` … 連鎖長。  
  - `J` … 近接相互作用強度。  
  - `h` … 横場強度。  
  - `t` … 合計時間。  
  - `steps` … Trotter ステップ数。  
  各ステップでは  
  1. `i=0..n-2` で `cx(i,i+1)`・`rz(-2Jdt, i+1)`・`cx(i,i+1)`（対称相互作用）  
  2. `i=0..n-1` で `rx(-2ht, i)`（横場）  
  を適用する。  
- `trotter_state(n, J, h, t, steps) -> np.ndarray`:  
  上記回路を |0…0> に適用し、まず最大振幅の位相を 0 に合わせる。  
  戻り値は複素振幅の 1 次元配列で長さは `2**n`。  
- `magnetization(n, J, h, t, steps) -> float`:  
  `trotter_state` で得た状態に対し、  
  `1/n Σ_i<Z_i>` の期待値を計算する。  
  期待値は実数で返される。

## 注意

- Qiskit はリトルエンディアンを採用しているので、量子ビット 0 が最下位ビットになる。  
- 状態ベクトルを厳密にシミュレートするため、量子ビットが多いとシミュレータの計算時間が指数関数的に増加する。  
- 依存ライブラリは Python 3.12、numpy、Qiskit 2.x（基本ゲートのみ使用）。  
- 未対応は、ステップ数 0 の入力や `n=0` のケースでの挙動は `ValueError` になる。

## テスト

`test/trotter-ising/` にジェネレータ・解答・愚直解 (Python) がある。  
愚直解は、各ステップで  
1. 対称相互作用行列 `exp(iJdt Σ Z_i Z_{i+1})` の対角部分を掛ける。  
2. `cos(ht) I + i sin(ht) X` の `n` 個の Kronecker 積を掛ける。  
を繰り返す純粋行列演算で実装されている。  
`gen` が含む端のケースは、`n=1` と `steps=1` の極小ケース、  
また `J` と `h` が `-1` または `1` となる最大振幅のケースである。
