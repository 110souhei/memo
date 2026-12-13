# 反復位相推定

コード: [`Quantum/iterative-phase-estimation.py`](../../Quantum/iterative-phase-estimation.py)

## 説明

2 量子ビットで回路を構築し、φ の 2⁻ᵗ 精度の位相を順に 1 ビットずつ推定する。  
各ラウンドで ancilla (q0) を |+> で開始し、CP(2πφ·2^(t‑1‑r)) を作用させてから、これまでに推定したビットで補正。  
最後に H をかけて ancilla を測定準備。  
t ラウンドで得られる整数 y は φ ≈ y / 2ᵗ を表す。  
回路は中間測定を行わず、順次回路を適用する点に注意。

## 使い方

- `ipe_round_circuit(phi: float, t: int, r: int, omega: float) -> QuantumCircuit`:  
  1 ラウンドの回路を生成する。  
  引数は φ、精度 t、ラウンド r（0 基底）、ω（既に判定したビットから計算した補正量）で、返り値は 2 ビット回路。  
  qiskit はリトルエンディアンで、q0 が最下位ビット。  

- `ipe(phi: float, t: int) -> tuple[int, list[float]]`:  
  全ラウンドを実行し、整数 y と各ラウンドで選択したビットの確率を返す。  
  φ は 0 ≤ φ < 1、t は正の整数。  
  ビット判定は P1 > P0 + 1e‑12 のとき 1。  
  戻り値 (y, [p₀₁, …, pₜ₋₁])。  

## 注意

- φ が k / 2ᵗ の形の場合は必ず確定的に推定できる。  
- 状態ベクトルを厳密にシミュレートするため量子ビット数が増えると計算時間が指数関数的に増える。  
- 未対応は mid‑circuit measurement での測定結果の使用。  
- 依存: Python 3.12、numpy、Qiskit 2.x (基本ゲートのみ使用)。  

## テスト

[`test/iterative-phase-estimation/`](../../test/iterative-phase-estimation/) にジェネレータ・解答・愚直解 (Python) がある。  
愚直解は各ラウンドで P0 = cos²(π(2^(t‑1‑r)φ – ω)) を計算し、同じ tie ルールでビットを決定している。  
gen が含む端のケースは φ = 0, 0.5, 1 の三点と、ランダム φ が複数種である。
