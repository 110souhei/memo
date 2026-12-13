# 量子計数 (Grover 演算子の位相推定)

コード: [`Quantum/quantum-counting.py`](../../Quantum/quantum-counting.py)

## 説明

量子計数は、Grover の検索演算子を用いて入力ビット列にマークされた要素数を推定するアルゴリズムである。  
`grover_circuit(n, marked)` で n 個の検索量子ビットに対し、oracle と拡散演算子を組み合わせた Grover 操作 `G = (2|s⟩⟨s| - I) O` を実装する。  
`quantum_counting(n, marked, t)` は t 個の計数ビットに対して `H^t ⊗ H^n` で初期化し、各計数ビット k で `G^(2^k)` を制御演算子として適用、最後に逆 QFT を行う。結果は計数ビットだけの確率分布と、最大確率をもつアウトカムから求める推定値 `M_est` を返す。

## 使い方

- `grover_circuit(n: int, marked: List[int]) -> QuantumCircuit`:  
  n 個の検索ビットを持つ Grover 回路を返す。oracle では `marked` に含まれる計算ベース状態にだけ位相反転を行う。  
  戻り値は `QuantumCircuit`。  
- `quantum_counting(n: int, marked: List[int], t: int) -> Tuple[List[float], float]`:  
  n 個の検索ビットと t 個の計数ビットで量子計数を実行し、計数ビットの 2^t 個の出力確率と推定マーク数 `M_est` を返す。  
  戻り値は `(probabilities, M_est)`。ビット順はリトルエンディアンで、検索量子ビットは 0 が最下位ビットである。

## 注意

- ビット数が増えると状態ベクトルのシミュレーションが指数関数的に遅くなる。  
- oracle と拡散演算子、逆 QFT はすべて基本ゲートで実装している。高水準の Qiskit 処理は使用していない。  
- 依存: Python 3.12、numpy、Qiskit 2.x。  

## テスト

[`test/quantum-counting/`](../../test/quantum-counting/) には生成器 `gen.py`、答え `naive.py`、愚直解がある。  
愚直解は Grover 行列の固有分解を直接計算し、  
`P(y) = Σ_j |c_j|^2 |(1 / 2^t) Σ_k exp(2πi k (φ_j - y/2^t))|^2`  
を用いて確率分布を求める。  
`gen.py` で生成されるケースは、`n` を 1〜4、`t` を 2〜5、`marked` を 0〜2^n のランダム部分集合（空集合・全集合も含む）とし、端のケースも網羅している。
