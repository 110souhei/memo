# Deutsch-Jozsa アルゴリズム

コード: [`Quantum/deutsch-jozsa.py`](../../Quantum/deutsch-jozsa.py)

## 説明

Deutsch‑Jozsa アルゴリズムは、真理表 `f` が定数関数かバランス関数かを判定する量子アルゴリズムである。  
`n` 個の量子ビットを使い、全ビットにハダマードゲートを適用し、フェーズオラクルを配置してから再度ハダマードを適用する。  
オラクルは `|x>` を `(-1)^{f[x]}` 倍して反転させる。  
`n ≤ 5` で実装され、回路に計測は含まない。  

## 使い方

- `dj_oracle(n: int, f: list[int]) -> QuantumCircuit`:  `n` 個の量子ビットでフェーズオラクルを生成する。`f` は長さ `2^n` の真理表。  
- `deutsch_jozsa_circuit(n: int, f: list[int]) -> QuantumCircuit`: オラクルを含む完成回路。  
- `deutsch_jozsa(n: int, f: list[int]) -> tuple[str, float]`: 回路を状態ベクトルでシミュレートし、`('constant' または 'balanced', p0)` を返す。p0 は全量子ビットが `0` になる確率。

## 注意

- 真理表は `0` または `1` のみでなければならない。  
- シミュレーションは `Statevector` で行うため、ビット数が増えると計算時間が急増する。  
- 未対応: テストケースが必ず 1 か 0 のみで提示される前提。  
- 依存: Python 3.12、numpy、Qiskit 2.x。高水準パッケージは使用せず、基本ゲートで構築している。

## テスト

[`test/deutsch-jozsa/`](../../test/deutsch-jozsa/) にジェネレータ・解答・愚直解 (Python) がある。  
愚直解は真理表をそのまま調査し、`f` が `0` だけ、または `1` だけの場合に `p0 = 1`、それ以外では `p0 = 0` として判定する。  
gen が含む端のケースは、`n = 1` と `n = 5` の極端なサイズと、真理表がすべて 0 またはすべて 1 のケースである。
