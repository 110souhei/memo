# アダマールテスト: 補助量子ビット 1 個で <psi|U|psi> の実部と虚部を求める
import numpy as np
from qiskit import QuantumCircuit
from qiskit.circuit.library import UnitaryGate
from qiskit.quantum_info import Statevector
from typing import Tuple


def hadamard_test_circuit(U: np.ndarray, imag: bool) -> QuantumCircuit:
    """Create a Hadamard test circuit for the unitary `U` on `m` logical qubits
    and an ancilla (qubit 0).  If `imag` is True an `Sdg` gate is applied to the ancilla
    before the final Hadamard to obtain the imaginary part.

    Construct a controlled‑unitary that respects Qiskit’s little‑endian ordering
    where qubit 0 is the least significant bit.  The ancilla is therefore the
    control qubit.
    """
    dim = U.shape[0]
    m = int(np.log2(dim))
    qc = QuantumCircuit(m + 1)

    qc.h(0)
    if imag:
        qc.sdg(0)

    # Build the controlled‑unitary matrix for little‑endian ordering.
    # ancilla 0 (control=0) -> identity, ancilla 1 (control=1) -> U.
    total = dim * 2
    controlled_U = np.zeros((total, total), dtype=complex)
    # identity block for control=0 (even indices)
    for j in range(dim):
        controlled_U[2 * j, 2 * j] = 1.0
    # U block for control=1 (odd indices)
    for j in range(dim):
        for k in range(dim):
            controlled_U[2 * j + 1, 2 * k + 1] = U[j, k]

    cu_gate = UnitaryGate(controlled_U)
    qc.append(cu_gate, list(range(m + 1)))

    qc.h(0)
    return qc


def hadamard_test(U: np.ndarray, psi: np.ndarray) -> Tuple[float, float]:
    """Compute (Re⟨ψ|U|ψ⟩, Im⟨ψ|U|ψ⟩) using the Hadamard test circuits.

    The initial state is |ψ⟩⊗|0⟩ with the ancilla as the least‑significant bit.
    The real part is obtained from a circuit with `imag=False`; the imaginary part
    uses `imag=True`.  The expectation values are returned as `2 P₀ − 1`."""
    dim = psi.shape[0]
    init_state = Statevector(np.kron(psi, np.array([1, 0], dtype=complex)))

    qc_real = hadamard_test_circuit(U, imag=False)
    vec_real = init_state.evolve(qc_real)
    p0_real = vec_real.probabilities(qargs=[0])[0]
    real_part = 2 * p0_real - 1

    qc_imag = hadamard_test_circuit(U, imag=True)
    vec_imag = init_state.evolve(qc_imag)
    p0_imag = vec_imag.probabilities(qargs=[0])[0]
    imag_part = 2 * p0_imag - 1

    return real_part, imag_part
