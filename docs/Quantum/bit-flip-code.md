# 3 量子ビットのビット反転符号

コード: [`Quantum/bit-flip-code.py`](../../Quantum/bit-flip-code.py)

## 説明

三ビットのビットフリップコードを実装する。データビットは q0、コードビットは q1 と q2 にエンコードし、q3 と q4 で 2 ビットのシンドロームを計算してエラーを訂正する。再度エンコードを逆にしてデコードする。全体で 5 個の量子ビットと 10 個程度の基本ゲートを使用する。

## 使い方

- `bitflip_circuit(error_qubit: int, theta: float) -> QuantumCircuit`  
  error_qubit で示すビット（-1 ならエラーなし）に RX(theta) を適用し、シンドローム抽出と訂正を行う 5 量子ビットの回路を返す。  
- `bitflip(alpha: complex, beta: complex, error_qubit: int, theta: float) -> tuple[float, list[float]]`  
  初期状態 |ψ⟩ = α|0⟩ + β|1⟩ を q0 に置き、回路を演算した結果の q0 上の確率密度行列から Fidelity を計算し、シンドロームビット q3 (LSB) と q4 の組み合わせ 00,01,10,11 の確率を列挙する。戻り値は `(fidelity, [P(00), P(01), P(10), P(11)])` である。

## 注意

- 量子ビットが増えるとシミュレーション時間が指数関数的に増大する。  
- すべての演算は基本ゲート（CX, RX, CCX, X）で構成され、高水準のアルゴリズム部品は使用されていない。  
- 依存: Python 3.12、numpy、Qiskit 2.x。  
- このコードはシンメトリックなビットフリップエラーを訂正できる。CX/CCX のパーミューテーション行列を使って 32×32 行列で直接演算するので、精度は double で十分である。

## テスト

[`test/bit-flip-code/`](../../test/bit-flip-code/) にジェネレータ・解答・愚直解 (Python) がある。愚直解は 4 つのシンドローム確率を直接計算し、エラーなしでは `(1, [1,0,0,0])` を返す。gen が含む端のケースは theta=0、theta=π、error_qubit=-1、0、1、2 のすべてを網羅している。
