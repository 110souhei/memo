# 量子フーリエ変換

コード: [`Quantum/qft.py`](../../Quantum/qft.py)

## 説明

量子フーリエ変換 (QFT) は、`|x>` を `2^(-n/2) Σ_y exp(2πi x y / 2^n) |y>` に変換する演算である。  
本モジュールは `h`, `cp`, `swap` が使われている。  
前向きに実装する場合は、最下位ビットが qubit 0 であるリトルエンディアン表記を使用する。  
逆 QFT は逆位相を持ち、回路を逆にしたものである。  
ビット数は 1〜5、ゲート数は `O(n^2)` である（ヘッダ―ゲート n 個、CPゲート `n(n-1)/2` 個、SWAPゲート `n/2` 個）。

## 使い方

- `qft_circuit(n: int, inverse: bool = False) -> QuantumCircuit`: QFT 回路を生成する。`inverse=True` で逆 QFT。入力はビット数 `n`。  
- `apply_qft(amps: List[complex], inverse: bool = False) -> List[complex]`: 振幅リストを QFT で変換する。振幅リストの長さは `2^n` である。逆変換は `inverse=True`。戻り値は同じ長さの振幅リスト。  
- `import numpy as np`、`from qiskit import QuantumCircuit`、`from qiskit.quantum_info import Statevector` が必要である。  

## 注意

- 事前に振幅リストが正規化されている前提である。  
- 量子ビットが多いと計算量が増える（`O(n^2)` のゲート数）。  
- 公式の高水準関数は使っていない。  
- 依存: Python 3.12、numpy、Qiskit 2.x である。

## テスト

[`test/qft/`](../../test/qft/) にジェネレータ・解答・愚直解 (Python) がある。愚直解は DFT を直接計算する。gen が含む端のケースは、`n=1` と `n=5` の極端な入力を含む。
