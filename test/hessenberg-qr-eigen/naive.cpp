// test/hessenberg-qr-eigen/naive.cpp
// Brute‑force implementation of eigenvalues using the same
// Faddeev–LeVerrier algorithm as the library (but in long double)
// followed by the Durand–Kerner root finder.

#include <bits/stdc++.h>
using namespace std;

using ld = long double;
using cld = complex<ld>;

// ---- Faddeev–LeVerrier to obtain characteristic polynomial coef. ----
static vector<ld> characteristic_polynomial(const vector<vector<ld>>& a) {
    const int n = (int)a.size();
    vector<ld> poly(n + 1);
    // convert matrix to long double
    vector<vector<ld>> A = a;         // already long double

    // B0 = I
    vector<vector<ld>> Bprev(n, vector<ld>(n, 0.0L));
    for (int i = 0; i < n; ++i) Bprev[i][i] = 1.0L;

    poly[0] = 1.0L; // leading coefficient λⁿ

    for (int k = 1; k <= n; ++k) {
        // C = A * Bprev
        vector<vector<ld>> C(n, vector<ld>(n, 0.0L));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                for (int p = 0; p < n; ++p)
                    C[i][j] += A[i][p] * Bprev[p][j];

        // tr = trace(C)
        ld tr = 0.0L;
        for (int i = 0; i < n; ++i) tr += C[i][i];

        // ck = -tr / k
        ld ck = -tr / (ld)k;
        poly[k] = ck;

        // Bk = C + ck * I
        vector<vector<ld>> Bk = C;
        for (int i = 0; i < n; ++i) Bk[i][i] += ck;

        Bprev.swap(Bk);
    }
    return poly;
}

// ---- Evaluate polynomial (long double) ----
static inline cld evaluate_poly(const vector<ld>& poly, const cld& z) {
    cld res = poly[0];
    for (size_t i = 1; i < poly.size(); ++i) res = res * z + poly[i];
    return res;
}

// ---- Durand–Kerner root finder (long double) ----
static vector<cld> durand_kerner(const vector<ld>& poly) {
    const int n = (int)poly.size() - 1;
    vector<cld> roots(n);
    const cld r0(0.4L, 0.9L);
    roots[0] = 1.0L;
    for (int k = 1; k < n; ++k) roots[k] = roots[k-1] * r0;

    const int MAX_IT = 20000;
    const ld EPS = 1e-12L;

    for (int it = 0; it < MAX_IT; ++it) {
        ld maxDiff = 0.0L;
        vector<cld> newRoots(n);
        for (int i = 0; i < n; ++i) {
            cld f = evaluate_poly(poly, roots[i]);

            cld denom = 1.0L;
            for (int j = 0; j < n; ++j) if (j != i)
                denom *= (roots[i] - roots[j]);

            newRoots[i] = roots[i] - f / denom;
            ld diff = std::abs(newRoots[i] - roots[i]);
            if (diff > maxDiff) maxDiff = diff;
        }
        roots.swap(newRoots);
        if (maxDiff < EPS) break;
    }
    return roots;
}

// ---- main ----
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    string line;
    if (!(cin >> T)) return 0;
    getline(cin, line);

    for (int tc = 0; tc < T; ++tc) {
        while (getline(cin, line)) if (!line.empty()) break;
        int n = stoi(line);

        vector<vector<ld>> A(n, vector<ld>(n));
        for (int i = 0; i < n; ++i) {
            getline(cin, line);
            stringstream ss(line);
            for (int j = 0; j < n; ++j) {
                long long val;
                ss >> val;
                A[i][j] = (ld)val;
            }
        }

        if (n == 0) continue;

        vector<ld> poly = characteristic_polynomial(A);
        vector<cld> roots = durand_kerner(poly);

        sort(roots.begin(), roots.end(),
             [](const cld& a, const cld& b) {
                 if (fabsl(a.real() - b.real()) > 1e-9L) return a.real() < b.real();
                 return a.imag() < b.imag();
             });

        for (const cld& z : roots) {
            ld re = z.real();
            ld im = z.imag();
            if (fabsl(im) < 5e-10L) im = 0;
            printf("%.9Lf %.9Lf\n", re, im);
        }
    }
    return 0;
}
