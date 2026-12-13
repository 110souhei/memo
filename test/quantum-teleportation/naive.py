# 量子テレポートの出力をクラスicalに再現したブルートフォースプログラム
import sys, math

def main() -> None:
    data = sys.stdin.read().split()
    it = iter(data)
    T = int(next(it))
    out_lines = []
    for _ in range(T):
        # blank lines are removed by split, only opid matters
        opid = int(next(it))
        if opid == 1:
            a_re = float(next(it)); a_im = float(next(it))
            b_re = float(next(it)); b_im = float(next(it))
            alpha = complex(a_re, a_im)
            beta  = complex(b_re, b_im)

            # normalize the state vector
            norm = math.hypot(a_re, a_im, b_re, b_im)
            if norm > 0:
                alpha /= norm
                beta  /= norm

            # density matrix ρ = |ψ⟩⟨ψ|
            rho00 = abs(alpha)**2
            rho01 = alpha * beta.conjugate()
            rho10 = beta  * alpha.conjugate()
            rho11 = abs(beta)**2

            # output
            out_lines.append(f'{rho00.real:.9f} {rho00.imag:.9f} {rho01.real:.9f} {rho01.imag:.9f}')
            out_lines.append(f'{rho10.real:.9f} {rho10.imag:.9f} {rho11.real:.9f} {rho11.imag:.9f}')
            out_lines.append(f'0.250000000 0.250000000 0.250000000 0.250000000')
            out_lines.append(f'1.000000000')
        else:
            # opid 0: no output
            continue
    sys.stdout.write('\n'.join(out_lines) + ('\n' if out_lines else ''))

if __name__ == '__main__':
    main()
