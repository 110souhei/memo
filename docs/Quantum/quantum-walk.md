# 離散時間量子ウォーク

コード: [`Quantum/quantum-walk.py`](../../Quantum/quantum-walk.py)

## 説明

サイクル上の離散時コイン付き量子歩行を実装する。  
位置は q1..qn で表し、q0 がコイン。1ステップは  
`H(0)` → 位置を +1 → 位置を −1 で構成。  
+1 は coin が 1 の時に行い、−1 は coin が 0 の時に逆順で行う。  
全ての操作は `h`、`x`、`mcx` のみで実装する。  
量子ビット数は n+1。ステップ数に応じて回路長は O(steps · n) になる。

## 使い方

- `walk_circuit(n: int, steps: int) -> QuantumCircuit`:  
  サイクル回路を返す。n は位置ビット数、steps は歩数。  
- `walk_distribution(n: int, steps: int, coin0: tuple[complex, complex]) -> np.ndarray`:  
  初期状態 |pos=0>⊗|coin0> から `steps` ステップ後の位置確率を返す。  
  戻り値は長さ 2ⁿ の配列で、インデックス k は位置 k の確率を表す。

## 注意

- 前提は、`initial_state` が正規化されていること。  
- `walk_distribution` は `Statevector` を使用して厳密にシミュレートするため、  
  量子ビット数が多いと計算が遅くなる。  
- 未対応は、量子ビット数 0、マイナス歩数、非正規化コイン状態。  
- 依存: Python 3.12、numpy、Qiskit 2.x。高水準アルゴリズムは使用せず、  
  基本ゲートで構成している。

## テスト

[`test/quantum-walk/`](../../test/quantum-walk/) にジェネレータ・解答・愚直解 (Python) がある。愚直解は  
Hadamard でコインを初期化し、coin 1 で位置を +1、coin 0 で位置を −1 (mod N) を再帰的に行い、  
得られる振幅を直接計算して確率を出力する。  
ジェネレータは 1 ≤ n ≤ 4、0 ≤ steps ≤ 10、coin0 は |0>, |1>, (|0>+i|1>)/√2 およびランダム系。  
各ケースに対して 9 桁の確率が出力される。
