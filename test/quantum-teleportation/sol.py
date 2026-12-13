import importlib.util, os, sys, numpy as np

LIB = '../../Quantum/quantum-teleportation.py'
_spec = importlib.util.spec_from_file_location('lib', os.path.join(os.path.dirname(os.path.abspath(__file__)), *LIB.split('/')))
lib = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(lib)

def main() -> None:
    data = sys.stdin.read().split()
    idx = 0
    T = int(data[idx]); idx += 1
    out_lines = []

    for _ in range(T):
        opid = int(data[idx]); idx += 1
        if opid == 1:
            alpha_re = float(data[idx]); idx += 1
            alpha_im = float(data[idx]); idx += 1
            beta_re  = float(data[idx]); idx += 1
            beta_im  = float(data[idx]); idx += 1

            alpha = complex(alpha_re, alpha_im)
            beta  = complex(beta_re,  beta_im)

            rho, probs = lib.teleport(alpha, beta)

            # Normalise input state for fidelity calculation
            norm = np.sqrt(alpha_re**2 + alpha_im**2 + beta_re**2 + beta_im**2)
            psi = np.array([alpha / norm, beta / norm], dtype=complex)

            fidelity = np.real(psi.conj().T @ rho @ psi)
            # Format density matrix rows
            line1 = f'{rho[0,0].real:.9f} {rho[0,0].imag:.9f} {rho[0,1].real:.9f} {rho[0,1].imag:.9f}'
            line2 = f'{rho[1,0].real:.9f} {rho[1,0].imag:.9f} {rho[1,1].real:.9f} {rho[1,1].imag:.9f}'
            line3 = f'{probs[0]:.9f} {probs[1]:.9f} {probs[2]:.9f} {probs[3]:.9f}'
            line4 = f'{fidelity:.9f}'
            out_lines.extend([line1, line2, line3, line4])

    print('\n'.join(out_lines))

if __name__ == "__main__":
    main()
