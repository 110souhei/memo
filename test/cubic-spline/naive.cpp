// test/cubic-spline/naive.cpp
// ブルートフォースで自然余弦スプラインを解く
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int N, Q;
        cin >> N >> Q;
        vector<int> xs(N), ys(N);
        for (int i = 0; i < N; ++i) cin >> xs[i];
        for (int i = 0; i < N; ++i) cin >> ys[i];
        vector<double> qs(Q);
        for (int i = 0; i < Q; ++i) cin >> qs[i];

        int M = 4 * (N - 1);          // number of unknowns
        vector<vector<double>> a(M, vector<double>(M + 1, 0.0));
        int r = 0;
        // 1. a_k = y_k
        for (int k = 0; k < N - 1; ++k) {
            int ia = k * 4;
            a[r][ia] = 1.0;
            a[r][M] = ys[k];
            ++r;
        }
        // 2. a_k + b_k h + c_k h^2 + d_k h^3 = y_{k+1}
        for (int k = 0; k < N - 1; ++k) {
            int ia = k * 4;
            double h = double(xs[k + 1] - xs[k]);
            a[r][ia] = 1.0;
            a[r][ia + 1] = h;
            a[r][ia + 2] = h * h;
            a[r][ia + 3] = h * h * h;
            a[r][M] = ys[k + 1];
            ++r;
        }
        // 3. c0 = 0
        a[r][0 * 4 + 2] = 1.0;
        a[r][M] = 0.0;
        ++r;
        // 4. 内部節点での導関数連続: b_k + 2c_k h + 3d_k h^2 = b_{k+1}
        for (int k = 0; k < N - 2; ++k) {
            int ia = k * 4;
            int ib = (k + 1) * 4;
            double h = double(xs[k + 1] - xs[k]);
            a[r][ia + 1] = 1.0;
            a[r][ia + 2] = 2.0 * h;
            a[r][ia + 3] = 3.0 * h * h;
            a[r][ib + 1] = -1.0;
            a[r][M] = 0.0;
            ++r;
        }
        // 5. 内部節点での二階導関数連続: 2c_k + 6d_k h = 2c_{k+1}
        for (int k = 0; k < N - 2; ++k) {   // corrected equation
            int ia = k * 4;
            int ib = (k + 1) * 4;
            double h = double(xs[k + 1] - xs[k]);
            a[r][ia + 2] = 2.0;
            a[r][ia + 3] = 6.0 * h;
            a[r][ib + 2] = -2.0;
            a[r][ib + 3] = 0.0;   // no d_{k+1} term
            a[r][M] = 0.0;
            ++r;
        }
        // 6. 最終点での自然境界: 2c_last + 6d_last h_last = 0
        int last = N - 2;
        double h_last = double(xs[N - 1] - xs[N - 2]);
        a[r][last * 4 + 2] = 2.0;
        a[r][last * 4 + 3] = 6.0 * h_last;
        a[r][M] = 0.0;
        ++r;

        // Gaussian elimination to reduced row‑echelon form
        for (int col = 0; col < M; ++col) {
            int piv = col;
            for (int i = col; i < M; ++i) {
                if (fabs(a[i][col]) > fabs(a[piv][col])) piv = i;
            }
            if (fabs(a[piv][col]) < 1e-12) continue; // system should be solvable
            if (piv != col) swap(a[piv], a[col]);
            double div = a[col][col];
            for (int j = col; j <= M; ++j) a[col][j] /= div;
            for (int i = 0; i < M; ++i) if (i != col) {
                double factor = a[i][col];
                if (fabs(factor) < 1e-18) continue;
                for (int j = col; j <= M; ++j) a[i][j] -= factor * a[col][j];
            }
        }
        vector<double> sol(M);
        for (int i = 0; i < M; ++i) sol[i] = a[i][M];

        vector<double> ca(N - 1), cb(N - 1), cc(N - 1), cd(N - 1);
        for (int k = 0; k < N - 1; ++k) {
            int ia = k * 4;
            ca[k] = sol[ia];
            cb[k] = sol[ia + 1];
            cc[k] = sol[ia + 2];
            cd[k] = sol[ia + 3];
        }

        // answer queries
        for (double t : qs) {
            int idx;
            if (t <= xs[0]) idx = 0;
            else if (t >= xs[N - 1]) idx = N - 2;
            else {
                auto it = upper_bound(xs.begin(), xs.end(), t);
                idx = int(it - xs.begin()) - 1;
            }
            double dt = t - xs[idx];
            double val = ca[idx] + cb[idx] * dt + cc[idx] * dt * dt + cd[idx] * dt * dt * dt;
            double der = cb[idx] + 2.0 * cc[idx] * dt + 3.0 * cd[idx] * dt * dt;
            printf("%.9f %.9f\n", val, der);
        }
    }
    return 0;
}
