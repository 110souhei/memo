# アダマールテスト

コード: [`Quantum/hadamard-test.py`](../../Quantum/hadamard-test.py)

## 説明

量子回路で ⟨ψ|U|ψ⟩ の実部・虚部を測定するアルゴリズムである。  
ancilla qubit（0番）と論理 qubit（1〜m）で構成し、2回に分けて回路を実行する。  
ancilla が 0 の確率から `2·P₀−1` を取ることで ⟨ψ|U|ψ⟩ の実数・虚数部を得る。  
`U` は `2ᵐ`×`2ᵐ` のユニタリ行列。

## 使い方

- `hadamard_test_circuit(U: np.ndarray, imag: bool) -> QuantumCircuit`:  
  量子ユニタリ `U` のハダマードテスト回路を作成する。  
  `imag=True` の場合 ancilla に `Sdg` を付加し、虚部を計算する。  
  回路は `m+1` qubit で ancilla が最下位ビット（0番）である。  
- `hadamard_test(U: np.ndarray, psi: np.ndarray) -> Tuple[float, float]`:  
  初期状態 `|ψ⟩⊗|0⟩` を作り、  
  実部は `hadamard_test_circuit(U, False)` を、  
  虚部は `hadamard_test_circuit(U, True)` を使用して測定する。  
  返り値は `(Re⟨ψ|U|ψ⟩, Im⟨ψ|U|ψ⟩)` で、  
  それぞれ `2·P₀−1` の形で計算される。

## 注意

- 初期状態は `Statevector(np.kron(psi, [1, 0]))` で厳密にシミュレートする。  
  量子ビット数が増えると計算量が急増する（`O(2ᵐ)`）。  
- 未対応: 大きな `m` で高速化する手法は実装していない。  
- 依存: Python 3.12, numpy, Qiskit 2.x (高水準アルゴリズム部品は使わず、基本ゲートで構成)。  

## テスト

[`test/hadamard-test/`](../../test/hadamard-test/) にジェネレータ・解答・愚直解 Python がある。  
愚直解は `np.vdot(psi, U @ psi)` を直接計算している。  
ジェネレータは `m` を 1〜3 で変え、`U` をランダム複素行列の QR 分解から作り、  
`psi` はランダム正規化ベクトルで、時々 `U` の固有ベクトルを用いる。  
出力は実部・虚部をそれぞれ 9 桁の小数で表示する。
