# 任意の量子状態の準備 (一様制御回転)

コード: [`Quantum/state-preparation.py`](../../Quantum/state-preparation.py)

## 説明

Mottonen 等の均一制御回転を用いて、入力の振幅ベクトルから量子回路を構築する。  
量子ビット数は `len(amps)=2**n` で決まり、回路は `|0...0>` から
``|ψ> = Σ_k amps[k] |k>
```
へ変換する。  
ビット順はリトルエンディアン。  
全体のビット数は 1 から 4、ゲート数は O(`2**n`) となる。

## 使い方

- `prepare_state(amps: np.ndarray) -> QuantumCircuit`:  
  `amps` は正規化済みの複素ベクトル。  
  戻り値は `QuantumCircuit` で、量子ビット数は `int(log2(len(amps)))`。  
  回路は `ry`（または `p`）ゲートとその多制御版で構成される。  
- `prepared_amplitudes(amps: np.ndarray) -> np.ndarray`:  
  上記回路を `Statevector` でシミュレートし、  
  最も大きな振幅の指数を 0 に合わせた全体の位相を掛けた状態ベクトルを返す。  
  返り値は長さ `2**n` の複素配列。  

## 注意

- 量子ビットが多いと計算量が指数的に増える。  
- `initialize`、`StatePreparation`、`Isometry` などの高水準 API は使わない。  
- 依存: Python 3.12、numpy、Qiskit 2.x。  
- 1 ビットの場合は `x-p-x` が自動的に付与される。  

## テスト

[`test/state-preparation/`](../../test/state-preparation/)  
にジェネレータ・解答・愚直解（Python）がある。  
愚直解は入力ベクトルをそのまま返し、最大振幅の位相を合わせるだけである。  
ジェネレータは 1≤n≤4 の状態ベクトルを作成し、境界にあるケース（幅が 0 の係数や単位ベクトル）も含む。
