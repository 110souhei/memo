#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/qr-householder.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int m, n;
        cin >> m >> n;
        vector<vector<double>> A(m, vector<double>(n));
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                long long val;
                cin >> val;
                A[i][j] = static_cast<double>(val);
            }
        }
        vector<double> b(m);
        for (int i = 0; i < m; ++i) {
            long long val;
            cin >> val;
            b[i] = static_cast<double>(val);
        }
        HouseholderQR qr(A);
        vector<double> x = qr.least_squares(b);
        vector<double> diag_abs = qr.r_diag_abs();
        for (int i = 0; i < n; ++i) {
            printf("%.9f", x[i]);
            if (i + 1 < n) putchar(' ');
        }
        putchar('\n');
        for (int i = 0; i < n; ++i) {
            printf("%.9f", diag_abs[i]);
            if (i + 1 < n) putchar(' ');
        }
        putchar('\n');
    }
    return 0;
}
