# Draper の QFT 加算器

コード: [`Quantum/draper-adder.py`](../../Quantum/draper-adder.py)

## 説明

Draper の QFT 加算器は 2n 個の量子ビットを使い、|a> を b レジスタに足し込み、結果を b レジスタに書き込む。アンサイルは使わない。  
QFT は `h` と `cp` だけで構成され、b レジスタ(最小桁が 0)に対して QFT を実行し、a レジスタからの制御位でフェーズシフトをかけ、逆 QFT で元に戻す。  

## 使い方

- `draper_adder_circuit(n: int) -> QuantumCircuit`: 2n-qubit 回路。  
  使い方: `circuit = draper_adder_circuit(3)`  
  入力: qubit 0..n-1 が a，qubit n..2n-1 が b。  
  出力: qubit n..2n-1 が (a+b) mod 2^n。

- `constant_adder_circuit(n: int, c: int) -> QuantumCircuit`: n-qubit 回路。  
  使い方: `circuit = constant_adder_circuit(3, 5)`  
  入力: qubit n-1..0 が b。  
  出力: qubit n-1..0 が (b+c) mod 2^n。

- `add(n: int, a: int, b: int) -> Tuple[int, float]`:  
  直列化した回路をシミュレーションし、b レジスタの最頻値と確率を返す。  
  使い方: `value, prob = add(3, a=2, b=5)`。

- `add_constant(n: int, b: int, c: int) -> Tuple[int, float]`:  
  定数加算をシミュレーションし、結果と確率を返す。  
  使い方: `value, prob = add_constant(3, b=5, c=2)`。

## 注意

- 量子ビット数が多くなると Statevector での計算が遅くなる。  
- QFT の順序は little‑endian であり、b ラジスタの各ビットは 2^k 位置に対応するフェーズを持つ。  
- 未対応: アンサイル付き増算、複数演算重算。  
- 依存: Python 3.12、numpy、Qiskit 2.x（基本ゲートのみ使用）。  

## テスト

[`test/draper-adder/`](../../test/draper-adder/) には `gen`、`naive`、`sol` がある。  
`naive` は `(a+b) mod 2^n` を計算し、確率 1 を返す。  
`gen` は 1〜5 ビットの全ケースを作成し、0 と 2^n-1 を含む。
