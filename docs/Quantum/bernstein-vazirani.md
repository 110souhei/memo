# Bernstein-Vazirani アルゴリズム

コード: [`Quantum/bernstein-vazirani.py`](../../Quantum/bernstein-vazirani.py)

## 説明

Bernstein–Vazirani アルゴリズムは、1つだけ問合せ (`query`) で秘密ビット列 `s` を求める量子アルゴリズムである。  
入力ビットは `n` 個、1 つのターゲットビットを使い、合計 `n+1` 個の量子ビットで回路を構成する。  
回路は、入力ビットに Hadamard を適用し、オラクル (f(x) = popcount(s ∧ x) xor b) を施し、再度入力ビットに Hadamard を掛けることで構築される。  
実行は Statevector シミュレータで行い、入力ビットの最も確率の高い基底状態を返す。  
最終的に得られる値は必ず `s` である。  

## 使い方

- `bv_oracle(n: int, s: int, b: int = 0) -> QuantumCircuit`:  
  `n+1` 個のビットでオラクルを作る。  
  引数 `n`: 入力ビット数。  
  引数 `s`: 秘密ビット列。  
  引数 `b`: 余分なパリティビット（0 か 1）。  
  戻り値: `|x>|y> → |x>|y xor f(x)>` を実現する `QuantumCircuit`。  
- `bernstein_vazirani(n: int, s: int, b: int = 0) -> Tuple[int, float]`:  
  アルゴリズム全体を実行し、最も頻度が高い入力レジスタの値とその確率を返す。  
  戻り値は `(整数, 確率)`。  

## 注意

- 量子ビットが多いと Statevector シミュレータの計算量が指数関数的に増える。  
- `b` が 1 の場合、ターゲットビットに初期 X ゲートを適用する。  
- 回路は Qiskit 2.x の低レベルゲートだけで構成されている。  
- 依存: Python 3.12、numpy、Qiskit 2.x。  

## テスト

`test/bernstein-vazirani/` に、ジェネレータ・解答・愚直解（Python）がある。  
愚直解は `n, s, b` の全入力に対して BV アルゴリズムを古典的に再現し、  
最高確率のビット列（＝ `s`）とその確率（1.000000000）を算出する。  
ジェネレータは `n` を 1〜8、`s` を 0〜2^n−1 (端点を含む)、`b` を {0,1} で取り、  
それぞれのケースで「`s 1.000000000`」を出力するように設計されている。
