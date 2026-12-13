# VQE (変分量子固有値ソルバー)

コード: [`Quantum/vqe.py`](../../Quantum/vqe.py)

## 説明

2 量子ビットの実ハミルトニアン `H = Σ c_k P_k` を、パラメータ付き回路 `θ` を用いて最小固有値を近似する。  
Ansatz は `ry(θ0, 0) → ry(θ1, 1) → cx(0, 1) → ry(θ2, 0) → ry(θ3, 1)` の構成で、4 つの実数パラメータで全ての 2 量子ビット状態を表せる。  
`energy` で `|ψ(θ)⟩` のエネルギーを求め、`vqe` は複数初期点から BFGS を走らせて最小値を返す。  
計算は `Statevector` と `SparsePauliOp` を用いており、真の量子シミュレーションである。

## 使い方

- `ansatz(theta: Sequence[float]) -> QuantumCircuit`:  
  `theta` は長さ4の実数列。量子ビット 0 は最下位ビット。戻り値は 2 ビット回路。  
- `energy(terms: List[Tuple[str, float]], theta: Sequence[float]) -> float`:  
  `terms` は `(Pauli文字列, 係数)` のリスト。文字列の右端が q0 に作用。戻り値は実部の期待値。  
- `vqe(terms: List[Tuple[str, float]]) -> float`:  
  同上の `terms` を入力にとり、最小励起エネルギーを返す。戻り値は `float`。

## 注意

- 量子ビットが多いと `Statevector` のサイズ `O(2^n)` で遅くなる。  
- ハミルトニアンは実係数、Pauli文字列は `II, IZ, ZI, ZZ, XX, YY, IX, XI, XZ, ZX` のみ。  
- 依存: Python 3.12、numpy、Qiskit 2.x（高水準アルゴリズム部品は使用していない、基本ゲートで構成）。  

## テスト

[`test/vqe/`](../../test/vqe/) には入力を生成する `gen.py`、正解を算出する `sol.py` と愚直解 `naive.py` がある。  
愚直解は `numpy` で Pauli 行列を直接組み合わせ、4×4 行列を構成した後、ansatz で得られる状態ベクトルを掛けて期待値を計算している。  
`gen` が作るケースは 1〜6 個のランダム項目を持ち、係数は `[-2, 2]` の範囲で 2 桁精度。  
テストは `energy(theta)` の値を 9 桁精度で出力し、`vqe(terms)` が実際の最小固有値と `1e-6` 以内に収束するかを判定する。
