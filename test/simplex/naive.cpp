// 直感的にすべての制約組み合わせを列挙し，最適解が存在するか判定する。
// 大きい M を使って判定を行い，値が変われば無界とみなし，変わらなければ最適値を出力する。
#include <bits/stdc++.h>
using namespace std;

const long double EPS = 1e-9L;
const long double INF = 1e100L;

// Gaussian elimination (no pivoting, but works for small systems).
bool solveLin(const vector<vector<long double>>& A, const vector<long double>& b, vector<long double>& x) {
    int n = A.size();
    vector<vector<long double>> m(A);
    vector<long double> rhs = b;
    for (int i = 0; i < n; ++i) {
        // find pivot
        int piv = i;
        for (int j = i; j < n; ++j) if (fabsl(m[j][i]) > fabsl(m[piv][i])) piv = j;
        if (fabsl(m[piv][i]) < EPS) return false; // singular
        if (piv != i) {
            swap(m[piv], m[i]);
            swap(rhs[piv], rhs[i]);
        }
        long double diag = m[i][i];
        for (int j = i; j < n; ++j) m[i][j] /= diag;
        rhs[i] /= diag;
        for (int k = 0; k < n; ++k) if (k != i) {
            long double factor = m[k][i];
            for (int j = i; j < n; ++j) m[k][j] -= factor * m[i][j];
            rhs[k] -= factor * rhs[i];
        }
    }
    x = rhs;
    return true;
}

long double brute(const vector<vector<int>>& A, const vector<int>& b,
                  const vector<int>& c, long double M) {
    int n = A[0].size();
    int m = A.size();
    int Ncons = m + 2 * n;
    vector<vector<long double>> coeff(Ncons, vector<long double>(n));
    vector<long double> rhs(Ncons);
    // original inequalities
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) coeff[i][j] = (long double)A[i][j];
        rhs[i] = (long double)b[i];
    }
    // lower bounds x_j >= 0 -> -x_j <= 0
    for (int j = 0; j < n; ++j) {
        coeff[m + j][j] = -1.0L;
        rhs[m + j] = 0.0L;
    }
    // upper bounds x_j <= M
    for (int j = 0; j < n; ++j) {
        coeff[m + n + j][j] = 1.0L;
        rhs[m + n + j] = M;
    }

    long double best = -INF;
    // enumerate all subsets of size n
    vector<int> idx(n);
    function<void(int,int)> dfs = [&](int start, int depth) {
        if (depth == n) {
            // build system
            vector<vector<long double>> sys(n, vector<long double>(n));
            vector<long double> beq(n);
            for (int i = 0; i < n; ++i) {
                sys[i] = coeff[idx[i]];
                beq[i] = rhs[idx[i]];
            }
            vector<long double> sol;
            if (!solveLin(sys, beq, sol)) return;
            // check all constraints
            for (int k = 0; k < Ncons; ++k) {
                long double dot = 0;
                for (int j = 0; j < n; ++j) dot += coeff[k][j] * sol[j];
                if (dot > rhs[k] + EPS) return;
            }
            // compute objective
            long double val = 0;
            for (int j = 0; j < n; ++j) val += (long double)c[j] * sol[j];
            if (val > best) best = val;
            return;
        }
        for (int i = start; i <= Ncons - (n - depth); ++i) {
            idx[depth] = i;
            dfs(i + 1, depth + 1);
        }
    };
    dfs(0, 0);
    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int n, m;
        cin >> n >> m;
        vector<vector<int>> A(m, vector<int>(n));
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j)
                cin >> A[i][j];
        vector<int> b(m);
        for (int i = 0; i < m; ++i) cin >> b[i];
        vector<int> c(n);
        for (int j = 0; j < n; ++j) cin >> c[j];

        // Use a larger bound to avoid false infeasibility
        long double M1 = 1e9L, M2 = 2e9L;
        long double best1 = brute(A, b, c, M1);
        long double best2 = brute(A, b, c, M2);

        bool feas1 = best1 > -INF/2;
        bool feas2 = best2 > -INF/2;

        if (!feas1) {
            cout << 1 << '\n';
            continue;
        }
        // Both should be feasible
        if (fabsl(best2 - best1) > 1e-6L) {
            cout << 2 << '\n';
            continue;
        }
        cout.setf(ios::fixed); cout << setprecision(6);
        cout << 0 << ' ' << (double)best1 << '\n';
    }
    return 0;
}
