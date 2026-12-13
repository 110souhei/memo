#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/sor-solver.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int n;
        cin >> n;
        vector<vector<double>> A(n, vector<double>(n));
        vector<double> b(n);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                long long val;
                cin >> val;
                A[i][j] = (double)val;
            }
        }
        for (int i = 0; i < n; ++i) {
            long long val;
            cin >> val;
            b[i] = (double)val;
        }
        // 1. SOR with omega = 1.0
        vector<double> x1 = sor(A, b, 1.0);
        // 2. SOR with omega = 0.8
        vector<double> x2 = sor(A, b, 0.8);
        // 3. Jacobi iteration
        vector<double> x3 = jacobi_iteration(A, b);
        // Output results
        for (int i = 0; i < n; ++i) {
            if (i) printf(" ");
            printf("%.9f", x1[i]);
        }
        printf("\n");
        for (int i = 0; i < n; ++i) {
            if (i) printf(" ");
            printf("%.9f", x2[i]);
        }
        printf("\n");
        for (int i = 0; i < n; ++i) {
            if (i) printf(" ");
            printf("%.9f", x3[i]);
        }
        printf("\n");
    }
    return 0;
}
