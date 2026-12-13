// ブラウザ力で行列を作り、単純にガウス消去で解く
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int type, n;
        cin >> type >> n;
        vector<long long> a(n), b(n), c(n), d(n);
        auto readArray = [&](vector<long long>& v) {
            if (n == 0) return;
            for (int i = 0; i < n; ++i) cin >> v[i];
        };
        readArray(a);
        readArray(b);
        readArray(c);
        readArray(d);
        vector<double> sol(n);
        if (type == 0) { // tridiagonal
            vector<double> ca = vector<double>(a.begin(), a.end());
            vector<double> cb = vector<double>(b.begin(), b.end());
            vector<double> cc = vector<double>(c.begin(), c.end());
            vector<double> dd = vector<double>(d.begin(), d.end());
            // forward sweep
            for (int i = 1; i < n; ++i) {
                if (cb[i-1] == 0) continue; // should not happen
                double w = ca[i] / cb[i-1];
                cb[i] -= w * cc[i-1];
                dd[i] -= w * dd[i-1];
            }
            // backward substitution
            if (n > 0) {
                sol[n-1] = dd[n-1] / cb[n-1];
                for (int i = n-2; i >= 0; --i) {
                    sol[i] = (dd[i] - cc[i] * sol[i+1]) / cb[i];
                }
            }
        } else { // cyclic tridiagonal, n <= 7
            vector<vector<double>> A(n, vector<double>(n+1, 0.0));
            for (int i = 0; i < n; ++i) {
                A[i][i] = d[i] * 1.0; // placeholder
            }
            for (int i = 0; i < n; ++i) {
                A[i][i] = 0; // will override
            }
            for (int i = 0; i < n; ++i) {
                A[i][i] = (double)b[i];
                if (i > 0) A[i][i-1] = (double)a[i];
                if (i+1 < n) A[i][i+1] = (double)c[i];
            }
            // cyclic links
            A[0][n-1] = (double)a[0];
            A[n-1][0] = (double)c[n-1];
            // RHS
            for (int i = 0; i < n; ++i) A[i][n] = (double)d[i];
            // Gaussian elimination (no pivot, as system is diagonally dominant)
            for (int i = 0; i < n; ++i) {
                double pivot = A[i][i];
                for (int j = i+1; j < n; ++j) {
                    double factor = A[j][i] / pivot;
                    for (int k = i; k <= n; ++k) {
                        A[j][k] -= factor * A[i][k];
                    }
                }
            }
            for (int i = n-1; i >= 0; --i) {
                double sum = A[i][n];
                for (int j = i+1; j < n; ++j) sum -= A[i][j] * sol[j];
                sol[i] = sum / A[i][i];
            }
        }
        // Output
        cout << fixed << setprecision(9);
        for (int i = 0; i < n; ++i) {
            if (i) cout << ' ';
            cout << sol[i];
        }
        cout << '\n';
    }
    return 0;
}
