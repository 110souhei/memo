# 量子位相推定

コード: [`Quantum/phase-estimation.py`](../../Quantum/phase-estimation.py)

## 説明

入力単位行列 \(U\) と入力状態 \(|\psi\rangle\) に対し、フェーズ \(\phi\) を \(t\) ビット精度で推定する。  
カウント量子ビットは 0..t‑1、タゲットは t..t+m‑1 で構成する。  
逆 QFT は H, CP, SWAP で実装される。計算コストは \(O(t\,2^m)\) のゲート数になる。

## 使い方

- `phase_estimation_circuit(t, u)`  
  - `t`: カウントビット数  
  - `u`: \(2^m\times2^m\) のユニタリ行列  
  - 戻り値: 量子回路（カウントレジスタに対してフェーズを計算）  
- `phase_distribution(t, u, psi)`  
  - `psi`: タゲットレジスタの状態ベクトル  
  - 戻り値: 長さ \(2^t\) の確率配列  
- `estimate_phase(t, u, psi)`  
  - 戻り値: 最も確率が高いインデックスを \(2^{-t}\) で割った実数

## 注意

- 状態ベクトルで厳密にシミュレートするため、ビット数が増えると実行時間が長くなる。  
- 未対応: QFT 以外の高水準アルゴリズム呼び出し。  
- 依存: Python 3.12、numpy、Qiskit 2.x（基本ゲートのみ使用）。

## テスト

[`test/phase-estimation/`](../../test/phase-estimation/)  
に生成器 `gen.py`、解答 `sol.py`、愚直解 `naive.py` がある。  
愚直解は  
```
P(k) = |2^{-t} Σ_{j<2^t} exp(2πi j (φ₀ - k/2^t))|²
```  
を計算し、最大確率に 1e‑9 以内の最小 \(k\) を選び \(\frac{k}{2^t}\) を返す。  
`gen` は t, φ₀, φ₁, 角度 θ を出力し、両解答とも 2^t 行の確率と推定位相を小数点以下 9 桁で表示する。
