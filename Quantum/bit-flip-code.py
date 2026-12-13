# 3 量子ビットのビット反転符号: 符号化、シンドローム抽出、遅延測定による訂正
import numpy as np
from qiskit import QuantumCircuit
from qiskit.quantum_info import Statevector, partial_trace


def bitflip_circuit(error_qubit: int, theta: float) -> QuantumCircuit:
    """
    Return a 5‑qubit circuit that encodes, applies an error on *error_qubit*,
    extracts a two‑bit syndrome on q3,q4, corrects the error using
    controlled X and CCX gates, and decodes.
    """
    qc = QuantumCircuit(5)

    # Encode data qubit q0 into q1,q2
    qc.cx(0, 1)
    qc.cx(0, 2)

    # Apply an RX(theta) error on the specified qubit
    if error_qubit >= 0:
        qc.rx(theta, error_qubit)

    # Syndrome extraction on q3 (least significant) and q4
    qc.cx(0, 3)
    qc.cx(1, 3)
    qc.cx(1, 4)
    qc.cx(2, 4)

    # Correction: conditional X gates
    # 1) q3=1, q4=0 -> flip q0
    qc.x(4)
    qc.ccx(3, 4, 0)
    qc.x(4)

    # 2) q3=1, q4=1 -> flip q1
    qc.ccx(3, 4, 1)

    # 3) q3=0, q4=1 -> flip q2
    qc.x(3)
    qc.ccx(3, 4, 2)
    qc.x(3)

    # Decode
    qc.cx(0, 2)
    qc.cx(0, 1)

    return qc


def bitflip(
    alpha: complex,
    beta: complex,
    error_qubit: int,
    theta: float,
) -> tuple[float, list[float]]:
    """
    Simulate the bit‑flip code starting from the state
    |ψ⟩ = α|0⟩ + β|1⟩ on qubit 0, and return
    (fidelity, [P(00), P(01), P(10), P(11)]).
    """
    qc = bitflip_circuit(error_qubit, theta)

    # Initial state vector: qubit 0 contains |ψ⟩, others |0⟩
    vec = np.zeros(32, dtype=complex)
    vec[0] = alpha
    vec[1] = beta
    state = Statevector(vec).evolve(qc)

    # Reduced state of qubit 0
    rho_q0 = partial_trace(state, [1, 2, 3, 4])

    # Fidelity <ψ|ρ0|ψ>
    psi = np.array([alpha, beta], dtype=complex)
    # Convert DensityMatrix to a plain numpy array for matrix multiplication
    fidelity = np.real(np.conj(psi) @ np.array(rho_q0) @ psi)

    # Syndrome probabilities for bits q3 (LSB) and q4
    probs = list(state.probabilities(qargs=[3, 4]))

    return fidelity, probs
