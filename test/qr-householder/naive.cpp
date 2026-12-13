// 直感的に、正常方程式を解いてQR分解の対角成分の絶対値を求める
#include <bits/stdc++.h>
using namespace std;

double det(vector<vector<double>> M) {
    int n = M.size();
    double det = 1.0;
    int sign = 1;
    for (int i = 0; i < n; ++i) {
        int pivrow = i;
        for (int r = i; r < n; ++r)
            if (fabs(M[r][i]) > fabs(M[pivrow][i]))
                pivrow = r;
        if (fabs(M[pivrow][i]) < 1e-12) return 0.0;   // 近似でゼロ
        if (pivrow != i) {
            swap(M[i], M[pivrow]);
            sign = -sign;
        }
        double pivot = M[i][i];
        det *= pivot;
        for (int r = i + 1; r < n; ++r) {
            double factor = M[r][i] / pivot;
            for (int c = i; c < n; ++c)
                M[r][c] -= factor * M[i][c];
        }
    }
    return det * sign;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int m, n;
        cin >> m >> n;
        vector<vector<double>> A(m, vector<double>(n));
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j)
                cin >> A[i][j];
        vector<double> b(m);
        for (int i = 0; i < m; ++i) cin >> b[i];

        // Compute A^T A and A^T b
        vector<vector<double>> ATA(n, vector<double>(n, 0.0));
        vector<double> ATb(n, 0.0);
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                ATb[j] += A[i][j] * b[i];
                for (int k = 0; k < n; ++k)
                    ATA[j][k] += A[i][j] * A[i][k];
            }
        }

        // Solve ATA x = ATb via Cramer's rule
        double detATA = det(ATA);
        vector<double> x(n, 0.0);
        for (int col = 0; col < n; ++col) {
            vector<vector<double>> B = ATA;
            for (int row = 0; row < n; ++row)
                B[row][col] = ATb[row];
            double detB = det(B);
            x[col] = detB / detATA;
        }

        // Compute |R[i][i]| = sqrt(D_i / D_{i-1}) with D_i determinant of
        // leading i×i block of ATA
        vector<double> Rdiag(n);
        double Dprev = 1.0;
        for (int i = 1; i <= n; ++i) {
            vector<vector<double>> sub(i, vector<double>(i));
            for (int r = 0; r < i; ++r)
                for (int c = 0; c < i; ++c)
                    sub[r][c] = ATA[r][c];
            double Di = det(sub);
            double val = Di / Dprev;
            if (val < 0 && val > -1e-12) val = 0; // numerical safety
            Rdiag[i - 1] = sqrt(max(val, 0.0));
            Dprev = Di;
        }

        // Output
        cout.setf(ios::fixed); cout.precision(9);
        for (int i = 0; i < n; ++i) {
            if (i) cout << ' ';
            cout << x[i];
        }
        cout << '\n';
        for (int i = 0; i < n; ++i) {
            if (i) cout << ' ';
            cout << Rdiag[i];
        }
        cout << '\n';
    }
    return 0;
}
