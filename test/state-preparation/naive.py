# 目標のアミプラをそのまま返し、最大振幅に合わせてグローバル位相を決定するブレートフォース
import sys, math, cmath

def main() -> None:
    data = sys.stdin.read().split()
    it = iter(data)
    T = int(next(it))
    out_lines = []
    for _ in range(T):
        n = int(next(it))
        N = 1 << n
        amps = [complex(float(next(it)), float(next(it))) for _ in range(N)]

        # 最大振幅に対応する最初の要素の位相を正に
        mags = [abs(a) for a in amps]
        maxmag = max(mags)
        idx = next(i for i, mag in enumerate(mags) if maxmag - mag <= 1e-6)
        phase = cmath.phase(amps[idx])
        gphase = cmath.exp(-1j * phase)
        prepared = [a * gphase for a in amps]

        for v in prepared:
            out_lines.append(f'{v.real:.9f} {v.imag:.9f}')
        out_lines.append('1.000000000')

    sys.stdout.write('\n'.join(out_lines))

if __name__ == "__main__":
    main()
