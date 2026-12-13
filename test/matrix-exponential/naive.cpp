// ブルートフォースで行列指数を計算します

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int n;
        cin >> n;
        vector<vector<long double>> A(n, vector<long double>(n));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) {
                double x;
                cin >> x;
                A[i][j] = (long double)x;
            }

        vector<vector<long double>> res(n, vector<long double>(n, 0.0));
        vector<vector<long double>> term(n, vector<long double>(n, 0.0));
        vector<vector<long double>> tmp(n, vector<long double>(n, 0.0));

        // term = I
        for (int i = 0; i < n; ++i) term[i][i] = 1.0;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                res[i][j] += term[i][j];        // add I

        long double fact = 1.0;
        for (int k = 1; k <= 80; ++k) {
            // tmp = term * A
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j) {
                    long double s = 0;
                    for (int l = 0; l < n; ++l) s += term[i][l] * A[l][j];
                    tmp[i][j] = s;
                }
            // divide by k! and add to res
            fact *= (long double)k;          // factorial
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    res[i][j] += tmp[i][j] / fact;

            // swap term and tmp for next power
            term.swap(tmp);
        }

        // output
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                printf("%.9Lf", res[i][j]);
                if (j + 1 < n) printf(" ");
            }
            printf("\n");
        }
    }
    return 0;
}
